module choir;

import std::core::mem;
import std::core::mem::allocators;
import std::math;

struct ScopedAllocatorPage @local {
	void* memory;
	ScopedAllocatorPage* next;
	sz capacity;
	sz allocated;
}

struct ScopedAllocatorHeader @local {
	sz size;
}

struct ScopedAllocator (Allocator) {
	Allocator backing_allocator;
	ScopedAllocatorPage* page;
	sz page_size;
}

fn void
ScopedAllocator.init (&self, Allocator allocator, sz page_size)
{
	self.page = null;
	self.backing_allocator = allocator;
	self.page_size = page_size;
}

fn void
ScopedAllocator.free (&self)
{
	for (ScopedAllocatorPage* page = self.page; page != null; ) {
		ScopedAllocatorPage* next_page = page.next;
		alloc::free(self.backing_allocator, page.memory);
		alloc::free(self.backing_allocator, page);
		page = next_page;
	}
	self.page = null;
}

fn void
ScopedAllocator.reset (&self)
{
	for (ScopedAllocatorPage* page = self.page; page != null; page = page.next) {
		page.allocated = 0;
	}
}

<*
 @require size > 0 : `acquire expects size > 0`
 @require !alignment || math::is_power_of_2(alignment)
 @return? mem::INVALID_ALLOC_SIZE, mem::OUT_OF_MEMORY
*>
fn void*?
ScopedAllocator.acquire (&self, sz size, AllocInitType init_type, sz alignment = 0)
	@dynamic
{
	alignment = std::core::mem::allocators::alignment_for_allocation(alignment);
	size = mem::aligned_offset(size + ScopedAllocatorHeader::size, alignment);
	ScopedAllocatorPage* page = self.page;

	while (page != null && (self.page_size - mem::aligned_offset(size, page.allocated)) < size) {
		page = page.next;
	}

	if (page == null) {
		sz page_size = self.page_size;
		if (page_size < size) page_size = size;

		void* page_memory = alloc::malloc_try(self.backing_allocator, page_size)!;
		ScopedAllocatorPage*? new_page = alloc::new_try(self.backing_allocator, ScopedAllocatorPage);
		if (catch err = new_page) {
			alloc::free(self.backing_allocator, page_memory);
			return err~;
		}

		new_page.memory = page_memory;
		new_page.capacity = page_size;
		page = new_page;

		page.next = self.page;
		self.page = page.next;
	}

	assert(page != null);
	assert(page.memory != null);

	void* ptr = page.memory + mem::aligned_offset(page.allocated, alignment);
	page.allocated = mem::aligned_offset(page.allocated, alignment) + size;

	if (init_type == ZERO) mem::clear(ptr, size, mem::DEFAULT_MEM_ALIGNMENT);

	ScopedAllocatorHeader* header = ptr;
	header.size = size - ScopedAllocatorHeader::size;
	ptr = header + 1;

	return ptr;
}

<*
 @require new_size > 0 : `Resize doesn't support zeroing`
 @require ptr != null : `Resize doesn't handle null pointers`
 @require self.page != null  : `tried to realloc pointer on invalid allocator`
 @return? mem::INVALID_ALLOC_SIZE, mem::OUT_OF_MEMORY
*>
fn void*?
ScopedAllocator.resize (&self, void* ptr, sz new_size, sz alignment = 0)
	@dynamic
{
	alignment = std::core::mem::allocators::alignment_for_allocation(alignment);
	ScopedAllocatorHeader* header = (ScopedAllocatorHeader*) ptr - 1;
	void* new_ptr = self.acquire(new_size, NO_ZERO, alignment)!;
	mem::copy(new_ptr, ptr, header.size, mem::DEFAULT_MEM_ALIGNMENT);
	return new_ptr;
}

<*
 @require ptr != null
 @require self.page != null  : `tried to free pointer on invalid allocator`
*>
fn void
ScopedAllocator.release (&self, void* ptr, bool aligned)
	@dynamic
{
}

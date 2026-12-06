module choir;

import std::io;

struct MemoryBuffer {
	LibcAllocator heap_allocator;
	char[] data;
}

fn void
MemoryBuffer.init (&self, char[] data)
{
	*self = {
		.data = alloc::clone_slice(&self.heap_allocator, data),
	};
}

fn void
MemoryBuffer.deinit (&self)
{
	alloc::free(&self.heap_allocator, self.data.ptr);
	*self = {};
}

fn void?
MemoryBuffer.init_from_file (&self, String file_path)
{
	self.data = file::load(&self.heap_allocator, file_path)!;
}

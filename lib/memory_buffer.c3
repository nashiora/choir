module choir;

import std::io;

struct MemoryBuffer {
	LibcAllocator heap_allocator;
	bool is_data_owned;
	char[] data;
}

fn void
MemoryBuffer.init (&self, char[] data)
{
	*self = {
		.is_data_owned = false,
		.data = data,
	};
}

fn void
MemoryBuffer.deinit (&self)
{
	if (self.is_data_owned) {
		alloc::free(&self.heap_allocator, self.data.ptr);
	}
	*self = {};
}

fn void?
MemoryBuffer.init_from_file (&self, String file_path)
{
	File f = file::open(file_path, "rb")!;
	defer f.close();
	self.data = io::read_fully(&self.heap_allocator, &f)!;
	self.is_data_owned = true;
}

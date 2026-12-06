module choir;

import libc;
import std::io;

struct Source {
	String name;
	String text; // assumed to be null terminated for parsing purposes.
}

fn char[]?
load_file_with_null (Allocator allocator, String file_path)
	@private
{
	File file = file::open(file_path, "rb")!;
	defer (void)file.close();
	long len = file.size()! + 1;
	if (len > sz::max) return io::OUT_OF_SPACE~;
	char* data = alloc::malloc_try(allocator, (sz)len)!;
	defer catch alloc::free(allocator, data);
	char[] result = io::read_buffer_to_end(file, data[:len])!;
	assert(result.len < len);
	libc::memset(result.ptr + result.len, 0, (usz)len - result.len);
	return result;
}

fn void?
Source.init (&self, Allocator allocator, String name, String text)
{
	char[] text_copy = alloc::new_array(allocator, char, text.len + 1);
	libc::memcpy(text_copy.ptr, text.ptr, text.len);
	text_copy[text.len] = 0;

	*self = {
		.name = name,
		.text = (String)text_copy[:text.len],
	};
}

fn void?
Source.init_from_file (&self, Allocator allocator, String file_path)
{
	*self = {
		.name = file_path,
		.text = (String) load_file_with_null(allocator, file_path)!,
	};
}

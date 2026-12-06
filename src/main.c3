module choir;

import std::io;

fn int
main (String[] args)
{
	Context context;
	context.init();
	defer context.deinit();

	Builder* builder = context.create_builder();
	defer builder.deinit();

	Module* mod = context.create_module("hello");
	Type* main_type = context.get_function_type(context.get_void_type(), {});
	Function* main = mod.get_function("main", main_type);
	Block* entry = main.append_block("entry");

	builder.position_at_end(entry);
	builder.build_return_void();

	MemoryBuffer archive_buffer;
	archive_buffer.init_from_file("build/libchoir.lib")!!;
	defer archive_buffer.deinit();
	// io::printfn("%d", archive_buffer.data.len);

	Binary archive_binary;
	archive_binary.init_with_buffer(&archive_buffer)!!;
	defer archive_binary.deinit();

	foreach (ArchiveEntry archive_entry : archive_binary.archive.entries) {
		io::printn(archive_entry.name);
	}

	return 0;
}

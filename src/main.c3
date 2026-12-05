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

	return 0;
}

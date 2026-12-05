module choir;

import std::collections;

struct Module {
	Context* context;
	String name;
	HashMap{String, Function*} functions;
}

<*
 @require context != null
*>
macro Module*
@create_module (Context* context, String name)
	@private
{
	Module* mod = context.handle_arena.acquire(Module::size, ZERO, Module::alignment)!!;
	mod.context = context;
	mod.name = name;
	return mod;
}

<*
 @require context != null
*>
fn void
Module.init (&self, Context* context, String name)
{
	*self = {
		.context = context,
		.name = name,
	};
	self.functions.init(&context.heap_allocator);
}

fn void
Module.deinit (&self)
{
	self.functions.@each(; key, value) {
		value.deinit();
	};
	self.functions.free();
}

<*
 @require type != null, type.kind == FUNCTION
*>
fn Function*
Module.get_function (&self, String name, Type* type)
{
	Function** function = self.functions.get_or_create_ref(name);
	if (*function == null) {
		*function = @create_function(self, name, type);
	}
	return *function;
}

module choir;

import std::collections;

struct Function {
	Context* context;
	Module* mod;
	Value* self_value;
	String name;
	Type* type;
	Block* head, tail;
}

<*
 @require mod != null, type != null, type.kind == FUNCTION
*>
macro Function*
@create_function(Module* mod, String name, Type* type)
	@private
{
	Context* context = mod.context;
	assert(context != null);
	Function* function = alloc::new(&context.handle_arena, Function);
	function.init(mod, name, type);
	return function;
}

<*
 @require mod != null, type != null, type.kind == FUNCTION
*>
fn void
Function.init (&self, Module* mod, String name, Type* type)
{
	*self = {
		.context = mod.context,
		.mod = mod,
		.name = name,
		.type = type,
	};
}

fn void
Function.deinit (&self)
{
}

fn Value*
Function.as_value(&self) {
	if (self.self_value == null) {
		self.self_value = alloc::new(&self.context.handle_arena, Value, {
			.kind = FUNCTION,
			.function = self,
		});
	}
	return self.self_value;
}

<*
 @require name.len > 0
*>
fn Block*
Function.append_block (&self, String name, Type*[] parameter_types = {})
{
	Block* block = @create_block(self.context, name, parameter_types);
	if (self.tail == null) {
		self.head = self.tail = block;
	} else {
		self.tail.next = block;
		self.tail = block;
	}
	return block;
}

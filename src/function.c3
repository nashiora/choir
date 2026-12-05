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
	Function* function = context.handle_arena.acquire(Function::size, ZERO, Function::alignment)!!;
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
		Value* value = self.context.handle_arena.acquire(Value::size, NO_ZERO, Value::alignment)!!;
		*value = {
			.kind = FUNCTION,
			.function = self,
		};
		self.self_value = value;
	}
	return self.self_value;
}

<*
 @require name.len > 0
*>
fn Block*
Function.append_block (&self, String name)
{
	Block* block = @create_block(self.context, name, {});
	if (self.tail == null) {
		self.head = self.tail = block;
	} else {
		self.tail.next = block;
		self.tail = block;
	}
	return block;
}

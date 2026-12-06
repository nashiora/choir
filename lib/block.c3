module choir;

import std::core::mem;

struct Block {
	Context* context;
	Value* self_value;
	Block* next; // for linked-list purposes only
	String name;
	Type*[] parameter_types;
	Value*[] parameter_values;
	Instruction* head, tail;
}

<*
 @require context != null, name.len > 0
*>
macro Block*
@create_block(Context* context, String name, Type*[] parameter_types)
	@private
{
	Block* block = alloc::new(&context.handle_arena, Block);
	block.init(context, name, parameter_types);
	return block;
}

<*
 @require context != null, name.len > 0
*>
fn void
Block.init (&self, Context* context, String name, Type*[] parameter_types)
{
	Type*[] parameter_types_copy = alloc::clone_slice(&context.generic_arena, parameter_types);
	Value*[] parameter_values = alloc::new_array(&context.generic_arena, Value*, parameter_types.len);

	for (int i = 0; i < parameter_types.len; i++) {
		parameter_values[i] = alloc::new(&context.handle_arena, Value, {
			.kind = BLOCK_PARAM,
			.block_param.block = self,
			.block_param.type = parameter_types[i],
			.block_param.index = i,
		});
	}

	*self = {
		.context = context,
		.name = name,
		.parameter_types = parameter_types_copy,
		.parameter_values = parameter_values,
	};
}

fn Value*
Block.as_value(&self) {
	if (self.self_value == null) {
		self.self_value = alloc::new(&self.context.handle_arena, Value, {
			.kind = BLOCK,
			.block = self,
		});
	}
	return self.self_value;
}

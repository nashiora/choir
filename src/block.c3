module choir;

struct Block {
	Context* context;
	Value* self_value;
	Block* next; // for linked-list purposes only
	String name;
	Type*[] parameter_types;
	Value*[] parameter_values;
}

<*
 @require context != null, name.len > 0
*>
macro Block*
@create_block(Context* context, String name, Type*[] parameter_types)
	@private
{
	Block* block = context.handle_arena.acquire(Block::size, ZERO, Block::alignment)!!;
	block.init(context, name, parameter_types);
	return block;
}

<*
 @require context != null, name.len > 0
*>
fn void
Block.init (&self, Context* context, String name, Type*[] parameter_types)
{
	Type** parameter_types_data;
	Value** parameter_values_data;
	if (parameter_types.len > 0) {
		parameter_types_data = context.generic_arena.acquire(Type*::size * parameter_types.len, NO_ZERO)!!;
		mem::copy(parameter_types_data, parameter_types.ptr, Type*::size * parameter_types.len);

		parameter_values_data = context.generic_arena.acquire(Value*::size * parameter_types.len, NO_ZERO)!!;
		for (ulong i = 0; i < parameter_types.len; i++) {
			parameter_values_data[i] = @create_value(context, BLOCK_PARAM, {
				.block_param.block = self,
				.block_param.type = parameter_types[i],
				.block_param.index = i,
			});
		}
	}
	*self = {
		.context = context,
		.name = name,
		.parameter_types = parameter_types_data[..parameter_types.len],
		.parameter_values = parameter_values_data[..parameter_types.len],
	};
}

fn Value*
Block.as_value(&self) {
	if (self.self_value == null) {
		Value* value = self.context.handle_arena.acquire(Value::size, NO_ZERO, Value::alignment)!!;
		*value = {
			.kind = BLOCK,
			.block = self,
		};
		self.self_value = value;
	}
	return self.self_value;
}

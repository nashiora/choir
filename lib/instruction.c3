module choir;

import std::math;

enum InstructionKind {
	INVALID,
	RETURN_VOID,
}

struct Instruction {
	Context* context;
	Block* block;
	InstructionKind kind;
	Value*[] result_values;
	Instruction* prev, next; // for linked-list purposes only
}

<*
 @require block != null, kind != INVALID
*>
macro Instruction*
@create_instruction (Block* block, InstructionKind kind, int result_count, #init = ...)
	@private
{
	Context* context = block.context;
	assert(context != null);

	$if $defined(#init):
	Instruction* instruction = alloc::new(&context.handle_arena, Instruction, #init);
	instruction.kind = kind;
	instruction.block = block;
	$else
	Instruction* instruction = alloc::new(&context.handle_arena, Instruction, {
		.kind = kind,
		.block = block,
	});
	$endif

	instruction.result_values = alloc::new_array(&context.generic_arena, Value*, result_count);
	for (int i = 0; i < result_count; i++) {
		instruction.result_values[i] = alloc::new(&context.handle_arena, Value, {
			.kind = RESULT,
			.result.instruction = instruction,
			.result.index = i,
		});
	}
	return instruction;
}

fn Value*
Instruction.as_value(&self, int result_index = 0) {
	result_index = math::max(result_index, (int) self.result_values.len - 1);
	return self.result_values[result_index];
}

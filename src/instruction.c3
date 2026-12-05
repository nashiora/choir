module choir;

import std::math;

enum InstructionKind {
	CHOIR_INST_INVALID,
}

struct Instruction {
	Context* context;
	Block* block;
	InstructionKind kind;
	Value*[] result_values;
	Instruction* next;
}

<*
 @require block != null, kind != INVALID
*>
macro Instruction*
@create_instruction (Block* block, InstructionKind kind, ulong result_count, #init = ...)
	@private
{
	Context* context = block.context;
	assert(context != null);
	$if $defined(#init):
	Instruction* instruction = context.handle_arena.acquire(Instruction::size, NO_ZERO, Instruction::alignment)!!;
	*instruction = #init;
	$else
	Instruction* instruction = context.handle_arena.acquire(Instruction::size, ZERO, Instruction::alignment)!!;
	$endif
	// instruction kind and values are always set after the fact; initializers should not rely on them.
	instruction.kind = kind;
	instruction.block = block;
	if (result_count != 0) {
		instruction.result_values = @create_slice(Value*, context, result_count);
		for (ulong i = 0; i < result_count; i++) {
			instruction.result_values[i] = @create_value(context, RESULT, {
				.result.instruction = instruction,
				.result.index = i,
			});
		}
	}
	return instruction;
}

fn Value*
Instruction.as_value(&self, ulong result_index = 0) {
	result_index = math::max(result_index, (ulong) self.result_values.len - 1);
	return self.result_values[result_index];
}

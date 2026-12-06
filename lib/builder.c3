module choir;

import std::core::mem;

struct Builder {
	Context* context;
	Block* block;
	Instruction* insert_after;
}

<*
 @require builder != null, builder.block != null, instruction != null
*>
fn Instruction*
insert_instruction (Builder* builder, Instruction* instruction)
	@private
{
	if (builder.insert_after == null) {
		instruction.next = builder.block.head;
		builder.block.head = instruction;
	} else {
		Instruction* next = builder.insert_after.next;
		builder.insert_after.next = instruction;
		instruction.next = next;
	}
	return instruction;
}

fn void
Builder.init (&self, Context* context)
{
	self.context = context;
}

fn void
Builder.deinit (&self)
{
	self.context = null;
}

<*
 @require block != null
*>
fn void
Builder.position_at_start (&self, Block* block)
{
	self.block = block;
	self.insert_after = null;
}

<*
 @require block != null
*>
fn void
Builder.position_at_end (&self, Block* block)
{
	self.block = block;
	self.insert_after = block.tail;
}

<*
 @require instruction != null, instruction.block != null
*>
fn void
Builder.position_before (&self, Instruction* instruction)
{
	self.block = instruction.block;
	self.insert_after = instruction.prev;
}

<*
 @require instruction != null, instruction.block != null
*>
fn void
Builder.position_after (&self, Instruction* instruction)
{
	self.block = instruction.block;
	self.insert_after = instruction;
}

<*
 @require self.block != null
*>
fn Instruction*
Builder.build_return_void (&self)
{
	Instruction* instruction = @create_instruction(self.block, RETURN_VOID, 0);
	return insert_instruction(self, instruction);;
}

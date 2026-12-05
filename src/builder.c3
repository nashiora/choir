module choir;

import std::core::mem;

struct Builder {
	Context* context;
	Block* block;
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
Builder.position_at_end (&self, Block* block)
{
	self.block = block;
}

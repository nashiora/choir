module choir;

struct Global {
	Context* context;
	Value* self_value;
}

fn Value*
Global.as_value(&self) {
	if (self.self_value == null) {
		Value* value = self.context.handle_arena.acquire(Value::size, NO_ZERO, Value::alignment)!!;
		*value = {
			.kind = GLOBAL,
			.global = self,
		};
		self.self_value = value;
	}
	return self.self_value;
}

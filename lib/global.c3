module choir;

struct Global {
	Context* context;
	Value* self_value;
}

fn Value*
Global.as_value(&self) {
	if (self.self_value == null) {
		self.self_value = alloc::new(&self.context.handle_arena, Value, {
			.kind = GLOBAL,
			.global = self,
		});
	}
	return self.self_value;
}

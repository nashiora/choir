module choir;

enum ValueKind {
	INVALID,
	GLOBAL,
	FUNCTION,
	FUNCTION_PARAM,
	BLOCK,
	BLOCK_PARAM,
	RESULT,
}

struct Value {
	ValueKind kind;
	union {
		Global* global;
		Function* function;
		struct function_param {
			Function* function;
			Type* type;
			int index;
		}
		Block* block;
		struct block_param {
			Block* block;
			Type* type;
			int index;
		}
		struct result {
			Instruction* instruction;
			int index;
		}
	}
}

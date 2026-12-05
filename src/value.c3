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
			ulong index;
		}
		Block* block;
		struct block_param {
			Block* block;
			Type* type;
			ulong index;
		}
		struct result {
			Instruction* instruction;
			ulong index;
		}
	}
}

<*
 @require context != null, kind != INVALID
*>
macro Value*
@create_value (Context* context, ValueKind kind, #init = ...)
	@private
{
	$if $defined(#init):
	Value* value = context.handle_arena.acquire(Value::size, NO_ZERO, Value::alignment)!!;
	*value = #init;
	$else
	Value* value = context.handle_arena.acquire(Value::size, ZERO, Value::alignment)!!;
	$endif
	value.kind = kind; // always set the type kind last, after initializers.
	return value;
}

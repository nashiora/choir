module choir;

enum TypeKind {
	INVALID,
	VOID,
	POINTER,
	INTEGER,
	SINGLE,
	DOUBLE,
	FUNCTION,
	STRUCT,
	ARRAY,
}

struct Type {
	TypeKind kind;
	union {
		struct integer {
			ulong bit_width;
		}

		struct function {
			Type* return_type;
			Type*[] parameter_types;
		}

		struct _struct {
			Type*[] field_types;
		}

		struct array {
			Type* element_type;
			ulong element_count;
		}
	}
}

<*
 @require context != null, kind != INVALID
*>
macro Type*
@create_type (Context* context, TypeKind kind, #init = ...)
	@private
{
	$if $defined(#init):
	Type* type = context.handle_arena.acquire(Type::size, NO_ZERO, Type::alignment)!!;
	*type = #init;
	$else
	Type* type = context.handle_arena.acquire(Type::size, ZERO, Type::alignment)!!;
	$endif
	type.kind = kind; // always set the type kind last, after initializers.
	return type;
}

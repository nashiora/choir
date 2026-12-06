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
	Type* type = alloc::new(&context.handle_arena, Type, #init);
	type.kind = kind;
	$else
	Type* type = alloc::new(&context.handle_arena, Type, { .kind = kind, });
	$endif
	return type;
}

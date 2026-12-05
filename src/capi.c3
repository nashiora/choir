module choir;

attrmacro @ChoirApi(name) = @export(name);

// ===== Builder.h =====

fn Builder*
choirBuilder_Create (Context* context)
	@local @ChoirApi("choirBuilder_Create")
{
	Builder* builder = mem::new(Builder);
	builder.init(context);
	return builder;
}

fn void
choirBuilder_Destroy (Builder* builder)
	@local @ChoirApi("choirBuilder_Destroy")
{
	builder.deinit();
}

// ===== Context.h =====

fn Context*
choirContext_Create ()
	@local @ChoirApi("choirContext_Create")
{
	Context* context = mem::new(Context);
	context.init();
	return context;
}

fn void
choirContext_Destroy (Context* context)
	@local @ChoirApi("choirContext_Destroy")
{
	context.deinit();
}

// ===== Instruction.h =====

fn InstructionKind
choirInstruction_GetKind (Instruction* instruction)
	@local @ChoirApi("choirInstruction_GetKind")
{
	return instruction.kind;
}

// ===== Type.h =====

fn TypeKind
choirType_GetKind (Type* type)
	@local @ChoirApi("choirType_GetKind")
{
	return type.kind;
}

fn Type*
choirTypeVoid (Context* context)
	@local @ChoirApi("choirTypeVoid")
{
	return context.get_void_type();
}

fn Type*
choirTypePointer (Context* context)
	@local @ChoirApi("choirTypePointer")
{
	return context.get_pointer_type();
}

fn Type*
choirTypeInteger (Context* context, ushort bit_width)
	@local @ChoirApi("choirTypeInteger")
{
	return context.get_integer_type(bit_width);
}

fn Type*
choirTypeSingle (Context* context)
	@local @ChoirApi("choirTypeSingle")
{
	return context.get_single_type();
}

fn Type*
choirTypeDouble (Context* context)
	@local @ChoirApi("choirTypeDouble")
{
	return context.get_double_type();
}

fn Type*
choirTypeFunction (Context* context, Type* return_type, Type** parameter_types, ulong parameter_count)
	@local @ChoirApi("choirTypeFunction")
{
	return context.get_function_type(return_type, parameter_types[..parameter_count]);
}

fn Type*
choirTypeStruct (Context* context, Type** field_types, ulong field_count)
	@local @ChoirApi("choirTypeStruct")
{
	return context.get_struct_type(field_types[..field_count]);
}

fn Type*
choirTypeArray (Context* context, Type* element_type, ulong element_count)
	@local @ChoirApi("choirTypeArray")
{
	return context.get_array_type(element_type, element_count);
}

// ===== Value.h =====

fn ValueKind
choirValue_GetKind (Value* value)
	@local @ChoirApi("choirValue_GetKind")
{
	return value.kind;
}

fn Value*
choirValue_FromGlobal (Global* global)
	@local @ChoirApi("choirValue_FromGlobal")
{
	return global.as_value();
}

module choir;

attrmacro @ChoirApi(name) = @export(name);

// ===== Binary.h =====

fn Binary*
choirBinary_Create (MemoryBuffer* buffer)
	@local @ChoirApi("choirBinary_Create")
{
	if (buffer == null) return null;
	Binary* binary = mem::new(Binary);
	if (catch binary.init_with_buffer(buffer)) {
		mem::free(binary);
		return null;
	}
	return binary;
}

fn void
choirBinary_Destroy (Binary* binary)
	@local @ChoirApi("choirBinary_Destroy")
{
	if (binary == null) return;
	binary.deinit();
}

// ===== Builder.h =====

fn Builder*
choirBuilder_Create (Context* context)
	@local @ChoirApi("choirBuilder_Create")
{
	if (context == null) return null;
	Builder* builder = mem::new(Builder);
	builder.init(context);
	return builder;
}

fn void
choirBuilder_Destroy (Builder* builder)
	@local @ChoirApi("choirBuilder_Destroy")
{
	if (builder == null) return;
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
	if (context == null) return;
	context.deinit();
}

// ===== Instruction.h =====

fn InstructionKind
choirInstruction_GetKind (Instruction* instruction)
	@local @ChoirApi("choirInstruction_GetKind")
{
	if (instruction == null) return INVALID;
	return instruction.kind;
}

// ===== MemoryBuffer.h =====

fn MemoryBuffer*
choirMemoryBuffer_Create (void* data, usz count)
	@local @ChoirApi("choirMemoryBuffer_Create")
{
	MemoryBuffer* buffer = mem::new(MemoryBuffer);
	buffer.init(((char*) data)[:count]);
	return buffer;
}

fn MemoryBuffer*
choirMemoryBuffer_CreateFromFileContents (ZString file_path)
	@local @ChoirApi("choirMemoryBuffer_CreateFromFileContents")
{
	MemoryBuffer* buffer = mem::new(MemoryBuffer);
	if (catch buffer.init_from_file(file_path.str_view())) {
		return null;
	}
	return buffer;
}

fn void
choirMemoryBuffer_Destroy (MemoryBuffer* buffer)
	@local @ChoirApi("choirMemoryBuffer_Destroy")
{
	if (buffer == null) return;
	buffer.deinit();
}

// ===== Type.h =====

fn TypeKind
choirType_GetKind (Type* type)
	@local @ChoirApi("choirType_GetKind")
{
	if (type == null) return INVALID;
	return type.kind;
}

fn Type*
choirTypeVoid (Context* context)
	@local @ChoirApi("choirTypeVoid")
{
	if (context == null) return null;
	return context.get_void_type();
}

fn Type*
choirTypePointer (Context* context)
	@local @ChoirApi("choirTypePointer")
{
	if (context == null) return null;
	return context.get_pointer_type();
}

fn Type*
choirTypeInteger (Context* context, ushort bit_width)
	@local @ChoirApi("choirTypeInteger")
{
	if (context == null) return null;
	return context.get_integer_type(bit_width);
}

fn Type*
choirTypeSingle (Context* context)
	@local @ChoirApi("choirTypeSingle")
{
	if (context == null) return null;
	return context.get_single_type();
}

fn Type*
choirTypeDouble (Context* context)
	@local @ChoirApi("choirTypeDouble")
{
	if (context == null) return null;
	return context.get_double_type();
}

fn Type*
choirTypeFunction (Context* context, Type* return_type, Type** parameter_types, ulong parameter_count)
	@local @ChoirApi("choirTypeFunction")
{
	if (context == null) return null;
	return context.get_function_type(return_type, parameter_types[..parameter_count]);
}

fn Type*
choirTypeStruct (Context* context, Type** field_types, ulong field_count)
	@local @ChoirApi("choirTypeStruct")
{
	if (context == null) return null;
	return context.get_struct_type(field_types[..field_count]);
}

fn Type*
choirTypeArray (Context* context, Type* element_type, ulong element_count)
	@local @ChoirApi("choirTypeArray")
{
	if (context == null) return null;
	return context.get_array_type(element_type, element_count);
}

// ===== Value.h =====

fn ValueKind
choirValue_GetKind (Value* value)
	@local @ChoirApi("choirValue_GetKind")
{
	if (value == null) return INVALID;
	return value.kind;
}

fn Value*
choirValue_FromGlobal (Global* global)
	@local @ChoirApi("choirValue_FromGlobal")
{
	if (global == null) return null;
	return global.as_value();
}

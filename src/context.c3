module choir;

import std::core::mem;
import std::collections;

struct Context {
	LibcAllocator heap_allocator;
	DynamicArenaAllocator handle_arena;
	ScopedAllocator generic_arena;

	EnumMap{TypeKind, Type*} trivial_types;
	HashMap{ushort, Type*} integer_types;
}

<*
 @require context != null
*>
macro
@create_slice ($Type, Context* context, sz len)
	@nodiscard
{
	$Type* slice_data;
	if (len > 0) {
		slice_data = context.generic_arena.acquire($Type::size * len, ZERO)!!;
	}
	return slice_data[..len];
}

<*
 @require context != null
*>
macro
@intern_slice ($Type, Context* context, slice)
{
	$Type[] new_slice = @create_slice($Type, context, slice.len);
	mem::copy(new_slice.ptr, slice.ptr, $Type::size * slice.len);
	return new_slice;
}

fn void
Context.init (&self)
{
	self.handle_arena.init(&self.heap_allocator, 4 * 4 * 1024);
	self.generic_arena.init(&self.heap_allocator, 4 * 1024);
	self.trivial_types.init(null);
	self.integer_types.init(&self.heap_allocator);
}

fn void
Context.deinit (&self)
{
	self.handle_arena.free();
	self.generic_arena.free();
	self.integer_types.free();
}

fn Module*
Context.create_module (&self, String name)
{
	return @create_module(self, name);
}

fn Builder*
Context.create_builder (&self)
{
	Builder* builder = mem::new(Builder, {
		.context = self,
	});
	return builder;
}

fn Type*
Context.get_void_type (&self)
{
	Type* type = self.trivial_types.get(VOID);
	if (type == null) {
		type = @create_type(self, VOID);
		self.trivial_types.set(VOID, type);
	}
	return type;
}

fn Type*
Context.get_pointer_type (&self)
{
	Type* type = self.trivial_types.get(POINTER);
	if (type == null) {
		type = @create_type(self, POINTER);
		self.trivial_types.set(POINTER, type);
	}
	return type;
}

fn Type*
Context.get_integer_type (&self, ushort bit_width)
{
	Type** type = self.integer_types.get_or_create_ref(bit_width);
	if (*type == null) {
		*type = @create_type(self, INTEGER, { .integer.bit_width = bit_width });
	}
	return *type;
}

fn Type*
Context.get_single_type (&self)
{
	Type* type = self.trivial_types.get(SINGLE);
	if (type == null) {
		type = @create_type(self, SINGLE);
		self.trivial_types.set(SINGLE, type);
	}
	return type;
}

fn Type*
Context.get_double_type (&self)
{
	Type* type = self.trivial_types.get(DOUBLE);
	if (type == null) {
		type = @create_type(self, DOUBLE);
		self.trivial_types.set(DOUBLE, type);
	}
	return type;
}

fn Type*
Context.get_function_type (&self, Type* return_type, Type*[] parameter_types)
{
	Type* type = @create_type(self, FUNCTION, {
		.function.return_type = return_type,
		.function.parameter_types = @intern_slice(Type*, self, parameter_types),
	});
	return type;
}

fn Type*
Context.get_struct_type (&self, Type*[] field_types)
{
	Type* type = @create_type(self, STRUCT, {
		._struct.field_types = @intern_slice(Type*, self, field_types),
	});
	return type;
}

fn Type*
Context.get_array_type (&self, Type* element_type, ulong element_count)
{
	Type* type = @create_type(self, ARRAY, {
		.array.element_type = element_type,
		.array.element_count = element_count,
	});
	return type;
}

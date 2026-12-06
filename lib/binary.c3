module choir;

import libc;

const char[4] ELF_ID           @local = { 0x7F, 'E', 'L', 'F' };
const char[2] COFF_I386_ID     @local = { 0x4C, 0x01 };
const char[2] COFF_AMD64_ID    @local = { 0x64, 0x86 };
const char[2] COFF_ITANIUM_ID  @local = { 0x00, 0x02 };

excuse {
	NOT_RECOGNIZED,
}

enum BinaryKind {
	ARCHIVE,
	IR,
	COFF,
	COFF_IMPORT_FILE,
	ELF32L,
	ELF32B,
	ELF64L,
	ELF64B,
}

struct Binary {
	BinaryKind kind;
	MemoryBuffer* buffer;
	union {
		Archive archive;
	}
}

struct ObjectSectionIterator @private {
	Binary* binary;
	ZString section_name;
}

struct ArchiveChildIterator @private {
	Binary* binary;
	ZString child_name;
}

fn void?
Binary.init (&self, char[] data)
{
	MemoryBuffer* buffer = mem::new(MemoryBuffer);
	buffer.init(data);
	self.init_with_buffer(buffer)!;
}

fn void
Binary.deinit (&self)
{
	*self = {};
}

fn BinaryKind?
identify_binary_kind (char[] buffer)
	@local
{
	if (buffer.len >= (ELF_ID.len + 2) && 0 == libc::memcmp(&ELF_ID[0], buffer.ptr, ELF_ID.len)) {
		if (buffer[ELF_ID.len] == 1 && buffer[ELF_ID.len + 1] == 1) return ELF32L;
		if (buffer[ELF_ID.len] == 1 && buffer[ELF_ID.len + 1] == 2) return ELF32B;
		if (buffer[ELF_ID.len] == 2 && buffer[ELF_ID.len + 1] == 1) return ELF64L;
		if (buffer[ELF_ID.len] == 2 && buffer[ELF_ID.len + 1] == 2) return ELF64B;
	}

	if (buffer.len >= ARCHIVE_ID.len && 0 == libc::memcmp(&ARCHIVE_ID[0], buffer.ptr, ARCHIVE_ID.len)) {
		return ARCHIVE;
	}

	if (buffer.len >= COFF_I386_ID.len && 0 == libc::memcmp(&COFF_I386_ID[0], buffer.ptr, COFF_I386_ID.len)) {
		return COFF;
	}

	if (buffer.len >= COFF_AMD64_ID.len && 0 == libc::memcmp(&COFF_AMD64_ID[0], buffer.ptr, COFF_AMD64_ID.len)) {
		return COFF;
	}

	if (buffer.len >= COFF_ITANIUM_ID.len && 0 == libc::memcmp(&COFF_ITANIUM_ID[0], buffer.ptr, COFF_ITANIUM_ID.len)) {
		return COFF;
	}

	return NOT_RECOGNIZED~;
}

<*
 @require buffer != null
*>
fn void?
Binary.init_with_buffer (&self, MemoryBuffer* buffer)
{
	*self = {
		.buffer = buffer,
	};

	BinaryKind? kind = identify_binary_kind(buffer.data);
	if (catch kind) return NOT_RECOGNIZED~;
	self.kind = kind;

	switch (self.kind) {
		default: break;
		case ARCHIVE: self.archive.parse(buffer)!; break;
	}
}

module choir;

import libc;
import std::collections;
import std::io;

const char[8] ARCHIVE_ID @private = { '!', '<', 'a', 'r', 'c', 'h', '>', 0x0A };

excuse {
	NOT_AN_ARCHIVE,
}

struct ArchiveHeader @private {
	char[16] name;
	char[12] date;
	char[6] uid;
	char[6] gid;
	char[8] mode;
	char[10] size;
	char[2] fmag;
}

struct ArchiveEntry @private {
	String name;
	ulong date;
	long uid;
	long gid;
	long mode;
	sz size;
	char[] data;
}

struct Archive {
	LibcAllocator heap_allocator;
	List{ArchiveEntry} entries;
	String symbol_table;
}

<*
 @require buffer != null
*>
fn void?
Archive.parse (&self, MemoryBuffer* buffer)
{
	*self = {};
	self.entries.init(&self.heap_allocator);

	char[] data = buffer.data;
	if (data.len < ARCHIVE_ID.len || 0 != libc::memcmp(&ARCHIVE_ID[0], data.ptr, ARCHIVE_ID.len)) {
		return NOT_AN_ARCHIVE~;
	}

	sz offset = ARCHIVE_ID.len;
	while (offset < data.len) {
		ArchiveHeader header;
		libc::memcpy(&header, data.ptr + offset, ArchiveHeader::size);

		ArchiveEntry entry = {
			.name = ((String) data[offset : 16]).trim_right(),
			.date = ((String) header.date[..]).to_ulong() ?? 0,
			.uid = ((String) header.uid[..]).to_long() ?? 0,
			.gid = ((String) header.gid[..]).to_long() ?? 0,
			.mode = ((String) header.mode[..]).to_long(8) ?? 0,
			.size = ((String) header.size[..]).to_long()!,
		};

		offset += ArchiveHeader::size;
		assert(offset % 2 == 0);
		entry.data = data[offset : entry.size];

		offset += entry.size;
		if (offset % 2 != 0) offset++;

		if (entry.name == "//") {
			self.symbol_table = (String) entry.data;
		} else if (entry.name.starts_with("/") && entry.name != "/" && self.symbol_table.len > 0) {
			if (try sz name_offset = ((String) entry.name[1..]).to_long()) {
				sz end_offset = ((String) self.symbol_table[name_offset..]).index_of("/\n") ?? self.symbol_table.len;
				entry.name = (String) self.symbol_table[name_offset .. end_offset - 1];
			}
		}

		self.entries.push(entry);
	}
}

fn void
Archive.deinit (&self)
{
	self.entries.free();
	*self = {};
}

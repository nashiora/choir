#include <ctype.h>
#include <stdcountof.h>
#include <stdlib.h>
#include <string.h>

#include <choir/Binary.h>

#include "Internal.h"

typedef struct ChoirArchiveHeader {
	char name[16];
	char date[12];
	char uid[6];
	char gid[6];
	char mode[8];
	char size[10];
	char fmag[2];
} ChoirArchiveHeader;

struct ChoirOpaqueArchiveChildIterator {
    ChoirArchive* archive;
    ChoirArchiveEntry* entry;
};

static uint64_t
_choirParseUint64 (const char* string, size_t size, uint64_t base)
{
    choirAssert(string != nullptr);
    choirAssert(base <= 10); // we don't parse hex for now

    const char* end = string + size;
    uint64_t result = 0;
    while (string < end) {
        int64_t digit = *string++ - '0';
        if (digit < 0 || digit >= base) break;
        result = result * base + (uint64_t) digit;
    }

    return result;
}

static void*
_memstr (void* mem, const char* str, size_t len)
{
    size_t str_len = strlen(str);
    if (str_len > len) return nullptr;
    for (size_t i = 0; i < len - str_len; i++) {
        if (0 == strncmp(mem + i, str, len)) {
            return mem + i;
        }
    }
    return nullptr;
}

void
_choirBinary_InitArchive (ChoirBinaryRef binary)
{
    ChoirArchive* archive = (ChoirArchive*) binary;
    ChoirAllocatorRef allocator = archive->allocator;

    char* data = archive->buffer->data;
    size_t size = archive->buffer->size;

    ChoirArchiveEntry head = {0};
    ChoirArchiveEntry* cur = &head;

    for (size_t offset = countof(CHOIR_BINARY_MAGIC_ARCHIVE); offset < size; ) {
        ChoirArchiveHeader* header = (ChoirArchiveHeader*) (data + offset);
        ChoirArchiveEntry* entry = choirAlloc(allocator, sizeof(*entry));
        if (entry == nullptr) break;
        cur = cur->next = entry;
        entry->data = data + offset + sizeof(ChoirArchiveHeader);

        offset += sizeof(ChoirArchiveHeader);
        choirAssert(offset % 2 == 0);

        ChoirString name = entry->name = choirString_TrimRight(choirString_FromData(header->name, countof(header->name)));
        entry->date = _choirParseUint64(header->date, countof(header->date), 10);
        entry->uid = _choirParseUint64(header->uid, countof(header->uid), 10);
        entry->gid = _choirParseUint64(header->gid, countof(header->gid), 10);
        entry->mode = _choirParseUint64(header->mode, countof(header->mode), 8);
        entry->size = _choirParseUint64(header->size, countof(header->size), 10);

        offset += entry->size;
        if (offset % 2 != 0) offset++;

        if (choirString_EqualsCString(name, "//")) {
            archive->symbol_table = entry->data;
            archive->symbol_table_size = entry->size;
        } else if (name.count > 1 && name.data[0] == '/' && archive->symbol_table != nullptr) {
            uint64_t name_offset = _choirParseUint64(name.data + 1, name.count - 1, 10);
            char* name_begin = archive->symbol_table + name_offset;
            //char* name_end = _memstr(name_begin, "/\x0A", archive->symbol_table_size - name_offset);
            char* name_end = memchr(name_begin, '/', archive->symbol_table_size - name_offset);
            if (name_end == nullptr) name_end = archive->symbol_table + archive->symbol_table_size;
            size_t name_count = name_end - name_begin;
            entry->name = choirString_FromData(name_begin, name_count);
        } else if (name.count > 1 && name.data[name.count - 1] == '/') {
            entry->name.count--;
        }
    }

    archive->entries = head.next;
}

void
_choirBinary_DeinitArchive (ChoirBinaryRef binary)
{
    ChoirArchive* archive = (ChoirArchive*) binary;
    ChoirAllocatorRef allocator = archive->allocator;

    for (ChoirArchiveEntry* entry = archive->entries; entry != nullptr; ) {
        ChoirArchiveEntry* next = entry->next;
        *entry = (ChoirArchiveEntry) {};
        choirDealloc(allocator, entry);
        entry = next;
    }
}

CHOIR_API ChoirArchiveChildIteratorRef
choirBinary_GetArchiveChildIterator (ChoirBinaryRef binary)
{
    if (binary == nullptr || binary->kind != CHOIR_BINARY_ARCHIVE) return nullptr;
    ChoirArchive* archive = (ChoirArchive*) binary;
    ChoirArchiveChildIteratorRef iterator = choirAlloc(binary->allocator, sizeof(*iterator));
    *iterator = (struct ChoirOpaqueArchiveChildIterator) {
        .archive = archive,
        .entry = archive->entries,
    };
    return iterator;
}

CHOIR_API ChoirBool
choirBinary_IsArchiveChildIteratorAtEnd (ChoirBinaryRef binary, ChoirArchiveChildIteratorRef iterator)
{
    if (binary == nullptr || iterator == nullptr) return true;
    return iterator->entry == nullptr;
}

CHOIR_API void
choirArchiveChildIterator_Destroy (ChoirArchiveChildIteratorRef iterator)
{
    if (iterator == nullptr) return;
    ChoirArchive* archive = iterator->archive;
    *iterator = (struct ChoirOpaqueArchiveChildIterator) {};
    choirDealloc(archive->allocator, iterator);
}

CHOIR_API void
choirArchiveChildIterator_MoveToNext (ChoirArchiveChildIteratorRef iterator)
{
    if (iterator == nullptr || iterator->entry == nullptr) return;
    iterator->entry = iterator->entry->next;
}

CHOIR_API ChoirString
choirArchiveChildIterator_GetChildName (ChoirArchiveChildIteratorRef iterator)
{
    if (iterator == nullptr || iterator->entry == nullptr) return CHOIR_STR_EMPTY;
    return iterator->entry->name;
}

CHOIR_API size_t
choirArchiveChildIterator_GetChildSize (ChoirArchiveChildIteratorRef iterator)
{
    if (iterator == nullptr || iterator->entry == nullptr) return 0;
    return iterator->entry->size;
}

CHOIR_API void*
choirArchiveChildIterator_GetChildData (ChoirArchiveChildIteratorRef iterator)
{
    if (iterator == nullptr || iterator->entry == nullptr) return 0;
    return iterator->entry->data;
}

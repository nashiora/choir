#include "LLVM.h"

#include <llvm/Support/Casting.h>
#include <llvm/Object/Archive.h>
#include <llvm/Object/Binary.h>


struct LLVMOpaqueArchiveChildIterator {
    llvm::object::Archive* archive;
    llvm::object::Archive::child_iterator iterator;
    std::string child_name;
};


static LLVMOpaqueArchiveChildIterator*
_impl_LLVMArchiveFileCopyChildIterator (llvm::object::Binary* binary)
{
    if (!binary->isArchive()) return nullptr;
    llvm::object::Archive* archive = llvm::cast<llvm::object::Archive>(binary);

    llvm::Error err = llvm::Error::success();
    llvm::object::Archive::child_iterator iterator = archive->child_begin(err);

    return new LLVMOpaqueArchiveChildIterator { archive, iterator };
}


extern "C" LLVMArchiveChildIteratorRef
LLVMArchiveFileCopyChildIterator (LLVMBinaryRef ref)
{
    return _impl_LLVMArchiveFileCopyChildIterator(llvm::object::unwrap(ref));
}


extern "C" void
LLVMDisposeArchiveChildIterator (LLVMArchiveChildIteratorRef iterator)
{
    delete iterator;
}


static LLVMBool
_impl_LLVMArchiveFileIsChildIteratorAtEnd (llvm::object::Binary* binary, LLVMArchiveChildIteratorRef iterator)
{
    if (!binary->isArchive()) return true;
    llvm::object::Archive* archive = llvm::cast<llvm::object::Archive>(binary);
    return iterator->iterator == archive->child_end();
}


extern "C" LLVMBool
LLVMArchiveFileIsChildIteratorAtEnd (LLVMBinaryRef ref, LLVMArchiveChildIteratorRef iterator)
{
    return _impl_LLVMArchiveFileIsChildIteratorAtEnd(llvm::object::unwrap(ref), iterator);
}


extern "C" void
LLVMMoveToNextArchiveChild(LLVMArchiveChildIteratorRef iterator)
{
    ++iterator->iterator;
}


extern "C" const char*
LLVMGetArchiveChildName (LLVMArchiveChildIteratorRef iterator)
{
    llvm::object::Archive::Child child = *iterator->iterator;
    auto name = child.getName();
    if (!name) return nullptr;
    iterator->child_name = name->str();
    return iterator->child_name.c_str();
}

#ifndef CINDER__LLVM_H_
#define CINDER__LLVM_H_


#include <llvm-c/Object.h>


typedef struct LLVMOpaqueArchiveChildIterator* LLVMArchiveChildIteratorRef;


#if defined(__cplusplus)
extern "C" {
#endif


LLVMArchiveChildIteratorRef  LLVMArchiveFileCopyChildIterator    (LLVMBinaryRef archive);
void                         LLVMDisposeArchiveChildIterator     (LLVMArchiveChildIteratorRef iterator);
LLVMBool                     LLVMArchiveFileIsChildIteratorAtEnd (LLVMBinaryRef archive, LLVMArchiveChildIteratorRef iterator);
void                         LLVMMoveToNextArchiveChild          (LLVMArchiveChildIteratorRef iterator);
const char*                  LLVMGetArchiveChildName             (LLVMArchiveChildIteratorRef iterator);


#if defined(__cplusplus)
}
#endif


#endif /* CINDER__LLVM_H_ */

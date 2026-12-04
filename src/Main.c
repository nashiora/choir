#include <inttypes.h>
#include <stddefer.h>
#include <stdio.h>
#include <stdlib.h>

#include "Cinder.h"

#include <llvm-c/Core.h>
#include <llvm-c/ExecutionEngine.h>
#include <llvm-c/Object.h>
#include <llvm-c/Target.h>


static bool
cinderDriver_ModuleCompiler_Main (int argc, char** argv)
{
    CinderDriverModuleCompilerArgs args = {0};
    bool result = cinderDriver_ParseModuleCompilerArgs(&args, argc, argv);
    if (!result) return false;
    return cinderDriver_ModuleCompiler(&args);
}


extern int
main (int argc, char** argv)
{
    //bool result = cinderDriver_ModuleCompiler_Main(argc, argv);
    //return (int) !result;

    const char* module_file = "testmod.cndm";
    const char* library_file = "testmod.cndl";

    char* llvm_message = nullptr;

    LLVMLinkInMCJIT();
    LLVMInitializeX86TargetMC();
    LLVMInitializeX86Target();
    LLVMInitializeX86TargetInfo();
    LLVMInitializeX86AsmParser();
    LLVMInitializeX86AsmPrinter();

    const char* triple = LLVMGetDefaultTargetTriple();
    // fprintf(stderr, "triple = %s\n", triple);

    LLVMTargetRef target = nullptr;
    if (0 != LLVMGetTargetFromTriple(triple, &target, &llvm_message)) {
        cinderAssertF(false, "LLVM Error: %s\n", llvm_message);
        return 1;
    }

    LLVMTargetMachineRef machine = LLVMCreateTargetMachine(target, triple, "generic", "", LLVMCodeGenLevelNone, LLVMRelocDefault, LLVMCodeModelDefault);
    defer LLVMDisposeTargetMachine(machine);

    LLVMContextRef context = LLVMContextCreate();
    defer LLVMContextDispose(context);

    LLVMModuleRef module = LLVMModuleCreateWithNameInContext("testmod", context);
    // LLVMDumpModule(module);

    if (0 != LLVMTargetMachineEmitToFile(machine, module, module_file, LLVMObjectFile, &llvm_message)) {
        cinderAssertF(false, "LLVM Error: %s\n", llvm_message);
        return 1;
    }

    system("lib /out:testmod.cndl testmod.cndm");

    LLVMMemoryBufferRef objectMemoryBuffer;
    if (0 != LLVMCreateMemoryBufferWithContentsOfFile(module_file, &objectMemoryBuffer, &llvm_message)) {
        cinderAssertF(false, "LLVM Error: %s\n", llvm_message);
        return 1;
    }
    defer LLVMDisposeMemoryBuffer(objectMemoryBuffer);

    LLVMMemoryBufferRef libraryMemoryBuffer;
    if (0 != LLVMCreateMemoryBufferWithContentsOfFile(library_file, &libraryMemoryBuffer, &llvm_message)) {
        cinderAssertF(false, "LLVM Error: %s\n", llvm_message);
        return 1;
    }
    defer LLVMDisposeMemoryBuffer(libraryMemoryBuffer);

    LLVMBinaryRef objectFile = LLVMCreateBinary(objectMemoryBuffer, context, &llvm_message);
    if (objectFile == nullptr) {
        cinderAssertF(false, "LLVM Error: %s\n", llvm_message);
        return 1;
    }
    defer LLVMDisposeBinary(objectFile);

    fprintf(stderr, "module file contents:\n");
    LLVMSectionIteratorRef sectionIterator = LLVMObjectFileCopySectionIterator(objectFile);
    defer LLVMDisposeSectionIterator(sectionIterator);
    while (1 != LLVMObjectFileIsSectionIteratorAtEnd(objectFile, sectionIterator)) {
        const char* sectionName = LLVMGetSectionName(sectionIterator);
        uint64_t sectionSize = LLVMGetSectionSize(sectionIterator);
        fprintf(stderr, "  section name = %s [%" PRIu64 "]\n", sectionName, sectionSize);
        LLVMMoveToNextSection(sectionIterator);
    }

    LLVMBinaryRef libraryFile = LLVMCreateBinary(libraryMemoryBuffer, context, &llvm_message);
    if (libraryFile == nullptr) {
        cinderAssertF(false, "LLVM Error: %s\n", llvm_message);
        return 1;
    }
    defer LLVMDisposeBinary(libraryFile);

    fprintf(stderr, "library file kind = %d\n", LLVMBinaryGetType(libraryFile));
    fprintf(stderr, "library file contents:\n");
    LLVMArchiveChildIteratorRef archiveIterator = LLVMArchiveFileCopyChildIterator(libraryFile);
    defer LLVMDisposeArchiveChildIterator(archiveIterator);
    while (1 != LLVMArchiveFileIsChildIteratorAtEnd(libraryFile, archiveIterator)) {
        const char* childName = LLVMGetArchiveChildName(archiveIterator);
        fprintf(stderr, "  child name = %s\n", childName);
        LLVMMoveToNextArchiveChild(archiveIterator);
    }
}

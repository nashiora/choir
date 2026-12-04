#include "Cinder.h"

#include <llvm-c/Core.h>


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

    LLVMContextRef context = LLVMContextCreate();
    LLVMModuleRef module = LLVMModuleCreateWithNameInContext("testmod", context);
    LLVMDumpModule(module);
}

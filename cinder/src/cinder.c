#include <cinder/Driver.h>


extern int
main (int argc, char** argv)
{
    CinderResult result = cinderDriver_ModuleCompiler(argc, argv);
    return (int) result;
}

#include <choir/Driver.h>


extern int
main (int argc, char** argv)
{
    ChoirResult result = choirDriver_SourceCompiler(argc, argv);
    return (int) result;
}

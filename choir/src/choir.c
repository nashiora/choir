#include <choir/Driver.h>


extern int
main (int argc, char** argv)
{
    ChoirResult result = choirMain(argc, argv);
    return (int) result;
}

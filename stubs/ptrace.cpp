#include "pthread.h"
#include <string.h>
#include <iostream>

int jmp_ptrace(int request, ...)
{
    printf("ptrace called\n");
    return -1;
}


Stubs GetPtraceStubs()
{
    return {
        DEF_STUB(ptrace)
    };
}
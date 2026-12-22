#include "jmp.h"
#include <pthread.h>
#include "../config.h"

#ifdef USE_MSYS_JMPBUF
#include <setjmp.h>

#define MSYS_SAVE_COUNT 14

#pragma pack(push, 1)
struct wrap_jmp_buf {
    int msys[MSYS_SAVE_COUNT]; 
    int save_mask;
    sigset_t saved_mask;
};
static_assert(sizeof(wrap_jmp_buf) <= 156, "size of wrap_jmp_buf needs to be <= 156");
#pragma pack(pop)

int jmp_setjmp(wrap_jmp_buf* env) {
    jmp_buf wrap_buf;
    int r = setjmp(wrap_buf);
    if (r == 0)
        for (int i = 0; i < MSYS_SAVE_COUNT; i++)
            env->msys[i] = wrap_buf[i];
    return r;
}

void jmp_longjmp(wrap_jmp_buf* env, int val) {
    jmp_buf wrap_buf;
    for (int i = 0; i < MSYS_SAVE_COUNT; i++)
        wrap_buf[i] = env->msys[i];
    longjmp(wrap_buf, val); 
}

// TODO: FIX
// Sometimes it uses __pthread_unwind_buf_t for env which is only 44 bytes in size (due to no sig mask)
// which leads to stack corruption

int jmp_sigsetjmp(wrap_jmp_buf* env, int savemask)
{
    /*env->save_mask = savemask;
    if (savemask)
        pthread_sigmask(SIG_SETMASK, 0, &env->saved_mask);
    return jmp__setjmp(env);*/
    return 0;
}

void jmp_siglongjmp(wrap_jmp_buf* env, int val)
{
    /*if (env->save_mask)
        pthread_sigmask(SIG_SETMASK, &env->saved_mask, 0);
    jmp__longjmp(env, val);*/
}

#else

#pragma pack(push, 1)
struct musl_jmp_buf {
    int r[6];
};
static_assert(sizeof(musl_jmp_buf) == 24, "size of musl_jmp_buf needs to be 24");

struct wrap_jmp_buf {
    int r[6];
    int save_mask;
    sigset_t saved_mask;
};

// 44 due to __pthread_unwind_buf_t
static_assert(sizeof(wrap_jmp_buf) <= 44, "size of wrap_jmp_buf needs to be <= 44");

#pragma pack(pop)

extern "C" int musl_setjmp(musl_jmp_buf*);
extern "C" void musl_longjmp(musl_jmp_buf*, int);

int jmp_setjmp(wrap_jmp_buf* env) {
    return musl_setjmp((musl_jmp_buf*)env);
}

void jmp_longjmp(wrap_jmp_buf* env, int val) {
    musl_longjmp((musl_jmp_buf*)env, val); 
}

int jmp_sigsetjmp(wrap_jmp_buf* env, int savemask)
{
    env->save_mask = savemask;
    if (savemask)
        pthread_sigmask(SIG_SETMASK, 0, &env->saved_mask);
    return jmp_setjmp(env);
}

void jmp_siglongjmp(wrap_jmp_buf* env, int val)
{
    if (env->save_mask)
        pthread_sigmask(SIG_SETMASK, &env->saved_mask, 0);
    jmp_longjmp(env, val);
}

#endif

Stubs GetJmpStubs() {
    return {
        DEF_STUB(setjmp),
        { "_setjmp", (void*)jmp_setjmp },
        DEF_STUB(longjmp),
        { "_longjmp", (void*)jmp_longjmp },
        { "__longjmp_chk", (void*)jmp_longjmp },
        DEF_STUB(sigsetjmp),
        { "__sigsetjmp", (void*)jmp_sigsetjmp },
        DEF_STUB(siglongjmp),
        { "__siglongjmp", (void*)jmp_siglongjmp }
    };
}
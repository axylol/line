#include "signal.h"
#include <signal.h>

#include "linux.h"
#include <sys/time.h>

void copy_mask_to_msys(const linux_sigset_t* src, sigset_t* res) {
    for (uint32_t i = 0; i < 32; i++)
        if (src->data[i])
            *res |= (1u << i);
}
void copy_mask_to_linux(const sigset_t* src, linux_sigset_t* res) {
    for (uint32_t i = 0; i < 32; i++)
        res->data[i] = (*src & (1u << i)) != 0 ? 1 : 0;
}

int jmp_sigaction(int sig, struct linux_sigaction* act, struct linux_sigaction* oldact) {
    struct sigaction tempAct;
    if (act) {
        tempAct.sa_handler = act->sa_handler;
        tempAct.sa_mask = 0;
        copy_mask_to_msys(&act->sa_mask, &tempAct.sa_mask);
        tempAct.sa_flags = linux_sigaction_flags_to_msys_sigaction_flags(act->sa_flags);    
    }
    struct sigaction tempOldAct;
    int ret = sigaction(sig, act ? &tempAct : NULL, oldact ? &tempOldAct : NULL);
    if (ret != 0)
        return ret;
    if (oldact) {
        oldact->sa_handler = tempOldAct.sa_handler;
        copy_mask_to_linux(&tempOldAct.sa_mask, &oldact->sa_mask);
        oldact->sa_flags = msys_sigaction_flags_to_linux_sigaction_flags(tempOldAct.sa_flags);
        oldact->sa_restorer = NULL;
    }
    return 0;
}

int jmp_sigemptyset(linux_sigset_t* set) {
    sigset_t tempSet;
    if (set)
        copy_mask_to_msys(set, &tempSet);
    int ret = sigemptyset(set ? &tempSet : NULL);
    if (ret != 0)
        return ret;
    if (set)
        copy_mask_to_linux(&tempSet, set);
    return 0;
}

int jmp_sigaddset(linux_sigset_t* set, int signo) {
    sigset_t tempSet;
    if (set)
        copy_mask_to_msys(set, &tempSet);
    int ret = sigaddset(set ? &tempSet : NULL, signo);
    if (ret != 0)
        return ret;
    if (set)
        copy_mask_to_linux(&tempSet, set);
    return 0;
}

int jmp_sigfillset(linux_sigset_t* set) {
    sigset_t tempSet;
    if (set)
        copy_mask_to_msys(set, &tempSet);
    int ret = sigfillset(set ? &tempSet : NULL);
    if (ret != 0)
        return ret;
    if (set)
        copy_mask_to_linux(&tempSet, set);
    return 0;
}

int jmp_sigprocmask(int how, const linux_sigset_t* set, linux_sigset_t* oldset) {    
    sigset_t tempSet;
    if (set)
        copy_mask_to_msys(set, &tempSet);
    sigset_t tempOldSet;
    int ret = sigprocmask(linux_sighow_to_msys_sighow(how), set ? &tempSet : NULL, oldset ? &tempOldSet : NULL);
    if (ret != 0)
        return ret;
    if (oldset)
        copy_mask_to_linux(&tempOldSet, oldset);
    return 0;
}

int jmp_sigwait(const linux_sigset_t* set, int* sig) {
    sigset_t tempSet;
    if (set)
        copy_mask_to_msys(set, &tempSet);
    return sigwait(set ? &tempSet : NULL, sig);
}

Stubs GetSignalStubs()
{
    return {
        DEF_STUB(sigaction),
        DEF_STUB(sigemptyset),
        DEF_STUB(sigaddset),
        DEF_STUB(sigfillset),
        DEF_STUB(sigprocmask),
        DEF_STUB(sigwait)};
}
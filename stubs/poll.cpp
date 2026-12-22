#include "poll.h"
#include <sys/poll.h>
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include "../config.h"

#include "linux.h"

int jmp_poll(struct linux_pollfd *fds, nfds_t nfds, int timeout)
{
    struct pollfd *fdsm = (struct pollfd *)malloc(sizeof(struct pollfd) * nfds);
    for (nfds_t i = 0; i < nfds; i++)
    {
        fdsm[i].fd = fds[i].fd;
        fdsm[i].events = linux_poll_events_to_msys_poll_events(fds[i].events);
        fdsm[i].revents = 0;
    }

    int ret = poll(fdsm, nfds, timeout);
    if (ret < 0)
    {
        free(fdsm);

        printf("poll error nfds=%d errno=%d", nfds, errno);
        return ret;
    }

    for (int i = 0; i < ret; i++)
    {
        fds[i].fd = fdsm[i].fd;
        fds[i].events = msys_poll_events_to_linux_poll_events(fdsm[i].events);
        fds[i].revents = msys_poll_events_to_linux_poll_events(fdsm[i].revents);
    }

    free(fdsm);

    return ret;
}

Stubs GetPollStubs()
{
    return {
        DEF_STUB(poll),
    };
}
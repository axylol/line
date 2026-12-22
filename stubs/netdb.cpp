#include "netdb.h"
#include <cstring>
#include <netdb.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <unordered_set>
#include "../config.h"

#include "linux.h"

#define LINUX_EAI_BADFLAGS   -1
#define LINUX_EAI_NONAME     -2
#define LINUX_EAI_AGAIN      -3
#define LINUX_EAI_FAIL       -4
#define LINUX_EAI_FAMILY     -6
#define LINUX_EAI_SOCKTYPE   -7
#define LINUX_EAI_SERVICE    -8
#define LINUX_EAI_MEMORY     -10
#define LINUX_EAI_SYSTEM     -11
#define LINUX_EAI_OVERFLOW   -12

int jmp_getaddrinfo(const char *node, const char *service, const struct linux_addrinfo *hints, struct linux_addrinfo **res)
{
    /*std::unordered_map<struct linux_addrinfo*, struct addrinfo> convertedHints = {};

    struct linux_addrinfo *currentHint = (struct linux_addrinfo*)hints;
    while (currentHint) {
        struct addrinfo convertedHint;
        // maybe convert flags family socktype protocol etc?
        convertedHint.ai_flags = currentHint->ai_flags;
        convertedHint.ai_family = currentHint->ai_family;
        convertedHint.ai_socktype = currentHint->ai_socktype;
        convertedHint.ai_protocol = currentHint->ai_protocol;
        convertedHint.ai_addrlen = currentHint->ai_addrlen;
        convertedHint.ai_addr = currentHint->ai_addr;
        convertedHint.ai_canonname = currentHint->ai_canonname;
        convertedHints.insert_or_assign(currentHint, convertedHint);

        currentHint = currentHint->ai_next;
    }*/
#ifdef SOCKET_DEBUG
    printf("getaddrinfo node=%s service=%s\n", node ? node : "null", service ? service : "null");
#endif

    struct addrinfo *temp = NULL;

    int ret = getaddrinfo(node, service, NULL /*(struct addrinfo*)hints*/, &temp);
    if (ret != 0)
    {
        switch (ret) {
            case EAI_BADFLAGS:
                return LINUX_EAI_BADFLAGS;
            case EAI_NONAME:
                return LINUX_EAI_NONAME;
            case EAI_AGAIN:
                return LINUX_EAI_AGAIN;
            case EAI_FAIL:
                return LINUX_EAI_FAIL;
            case EAI_FAMILY:
                return LINUX_EAI_FAMILY;
            case EAI_SOCKTYPE:
                return LINUX_EAI_SOCKTYPE;
            case EAI_SERVICE:
                return LINUX_EAI_SERVICE;
            case EAI_MEMORY:
                return LINUX_EAI_MEMORY;
            case EAI_SYSTEM:
                return LINUX_EAI_SYSTEM;
            case EAI_OVERFLOW:
                return LINUX_EAI_OVERFLOW;
            default: {
                printf("getaddrinfo error node=%s service=%s ret=%d errno=%d\n", node ? node : "null", service ? service : "null", ret, errno);
                return LINUX_EAI_SYSTEM;
            }
        }
    }

    if (temp)
    {
        struct linux_addrinfo* previous = NULL;

        struct addrinfo *current = temp;
        while (current) {
            struct linux_addrinfo* converted = (struct linux_addrinfo*)malloc(sizeof(struct linux_addrinfo));


            // maybe convert flags family socktype protocol etc?
            converted->ai_flags = current->ai_flags;
            converted->ai_family = current->ai_family;
            converted->ai_socktype = current->ai_socktype;
            converted->ai_protocol = current->ai_protocol;
            converted->ai_addrlen = current->ai_addrlen;
            if (current->ai_addr) {
                converted->ai_addr = (sockaddr*)malloc(current->ai_addrlen);
                memcpy(converted->ai_addr, current->ai_addr, current->ai_addrlen);
            } else {
                converted->ai_addr = NULL;
            }
            converted->ai_canonname = current->ai_canonname ? strdup(current->ai_canonname) : NULL;
            converted->ai_next = NULL;

            if (previous)
                previous->ai_next = converted;
            else if (res)
                *res = converted;
            previous = converted;
        
            current = current->ai_next;
        }

        freeaddrinfo(temp);
    }
    else
    { // sometimes cygwin seems to return null addrinfo when theres no host?, hacky
        printf("getaddrinfo has no value?\n");
        return LINUX_EAI_NONAME;
    }

    return 0;
}

void jmp_freeaddrinfo(struct linux_addrinfo *ai)
{
    struct linux_addrinfo *current = ai;
    while (current) {
        linux_addrinfo* next = current->ai_next;

        if (current->ai_addr)
            free(current->ai_addr);
        if (current->ai_canonname)
            free(current->ai_canonname);
        free(current);

        current = next;
    }
}

struct linux_hostent *jmp_gethostbyname(const char *name)
{
#ifdef SOCKET_DEBUG
    printf("gethostbyname(%s)\n", name);
#endif
    struct hostent *temp = gethostbyname(name);
    if (!temp)
    {
        printf("gethostbyname error name=%s errno=%d\n", name, errno);
        return NULL;
    }

    // WARNING: MEM LEAK
    struct linux_hostent *host = (struct linux_hostent *)malloc(sizeof(linux_hostent));
    host->h_name = (char *)temp->h_name;
    host->h_aliases = temp->h_aliases;
    host->h_addrtype = temp->h_addrtype;
    host->h_length = temp->h_length;
    host->h_addr_list = temp->h_addr_list;
    return host;
}

struct linux_servent *jmp_getservbyname(const char *name, const char *proto)
{
#ifdef SOCKET_DEBUG
    printf("getservbyname(%s)\n", name);
#endif
    struct servent *temp = getservbyname(name, proto);
    if (!temp)
    {
        printf("getservbyname error name=%s errno=%d\n", name, errno);
        return NULL;
    }

    // WARNING: MEM LEAK
    struct linux_servent *serv = (struct linux_servent *)malloc(sizeof(linux_servent));
    serv->s_name = temp->s_name;
    serv->s_aliases = temp->s_aliases;
    serv->s_port = temp->s_port;
    serv->s_proto = temp->s_proto;
    return serv;
}

Stubs GetNetdbStubs()
{
    return {
        DEF_STUB(getaddrinfo),
        DEF_STUB(freeaddrinfo),

        DEF_STUB(gethostbyname),
        DEF_STUB(getservbyname),
    };
}
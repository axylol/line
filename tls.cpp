#include "tls.h"
#include <unordered_map>
#include <iostream>
#include "linker.h"

pthread_key_t TLS_INFO_KEY;

#pragma pack(push, 1)
struct LinuxTcb {
    char pad[64];
};
#pragma pack(pop)

struct TlsModuleInfo {
    void* ptr;
    void* data_start;
};
struct TlsInfo {
    void* ptr;
    void* data_start;
    void* tcb_start; // GS should point to this

    std::unordered_map<uint32_t, TlsModuleInfo*> moduleInfo = {};
};

TlsInfo* TlsGetInfo() {
    TlsInfo* info = (TlsInfo*)pthread_getspecific(TLS_INFO_KEY);
    if (!info) {
        info = new TlsInfo();

        std::vector<Module*> modules = g_linker->GetStartingTlsModules();

        size_t dataSize = 0;
        for (size_t i = 0; i < modules.size(); i++)
            dataSize += modules[i]->GetTlsSize();
            
        size_t ptrSize = dataSize + sizeof(LinuxTcb);
        void* ptr = memalign(16, ptrSize);
        memset(ptr, 0, ptrSize);

        info->ptr = ptr;
        info->data_start = ptr;
        info->tcb_start = (void*)((uintptr_t)ptr + dataSize);

        uintptr_t modulePtr = (uintptr_t)ptr;
        for (size_t i = 0; i < modules.size(); i++) {
            std::vector<uint8_t> moduleData = modules[i]->GetTlsData();
            if (moduleData.size() < 1)
                continue;
            
            memcpy((void*)modulePtr, moduleData.data(), moduleData.size());

            TlsModuleInfo* moduleInfo = new TlsModuleInfo();
            moduleInfo->ptr = NULL;
            moduleInfo->data_start = (void*)modulePtr;
            info->moduleInfo[modules[i]->GetId()] = moduleInfo;
            
            modulePtr += moduleData.size();
        }

        pthread_setspecific(TLS_INFO_KEY, info);
        
        printf("[TLS] Created TLS thread=%08X size=%d ptr=%08X\n", pthread_self(), dataSize, ptr);
    }
    return info;
}

TlsModuleInfo* TlsGetModuleInfo(uint32_t module) {
    TlsInfo* info = TlsGetInfo();
    if (info->moduleInfo.count(module) > 0)
        return info->moduleInfo[module];

    std::vector<Module*> modules = g_linker->GetModules();
    for (size_t i = 0; i < modules.size(); i++) {
        if (modules[i]->GetId() != module)
            continue;
        
        std::vector<uint8_t> data = modules[i]->GetTlsData();
        if (data.size() < 1) {  
            printf("[TLS] TlsGetAddr called with module without tls\n");
            return NULL;
        }

        void* ptr = memalign(16, data.size());
        memcpy((void*)ptr, data.data(), data.size());

        TlsModuleInfo* moduleInfo = new TlsModuleInfo();
        moduleInfo->ptr = ptr;
        moduleInfo->data_start = ptr;
        info->moduleInfo[modules[i]->GetId()] = moduleInfo;

        return moduleInfo;
    }
    
    printf("[TLS] TlsGetModuleInfo called with unknown module %d\n", module);
    return NULL;
}

void* TlsGetAddr(uint32_t module, uint32_t offset) {
    printf("[TLS] TlsGetAddr module=%d %d\n", module, offset);
    return (void*)((uintptr_t)TlsGetModuleInfo(module)->data_start + offset);
}

extern "C" __declspec(dllexport) void* TlsGetTcbStart() {
    return TlsGetInfo()->tcb_start;
}

void tls_destructor_callback(void* pinfo) {
    TlsInfo* info = (TlsInfo*)pinfo;
    if (!info)
        return;

    printf("[TLS] Destroyed TLS thread=%08X\n", pthread_self());

    free(info->ptr);
    
    auto it = info->moduleInfo.begin();
    while (it != info->moduleInfo.end()) {
        if (it->second->ptr)
            free(it->second->ptr);
        delete it->second;
        it++;
    }

    delete info;
}

void TlsInit() {
    int ret = pthread_key_create(&TLS_INFO_KEY, tls_destructor_callback);
    if (ret != 0)
        printf("[TLS] Error allocating Thread Local Storage ERR: %d\n", ret);
}
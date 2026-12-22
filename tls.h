#pragma once
#include <cstdint>

void* TlsGetAddr(uint32_t module, uint32_t offset);
void TlsInit();
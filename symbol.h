#pragma once
#include <cstdint>
#include <elfio/elfio.hpp>

class Module;

struct Symbol
{
    char name[1024];
    ELFIO::Elf64_Addr value;
    ELFIO::Elf_Xword size;
    uint8_t bind;
    uint8_t type;
    ELFIO::Elf_Half section_index;
    uint8_t other;

    bool junk;
    
    uintptr_t address;
    
    Module* module;
};

struct SymbolResolver
{
    bool found;
    uintptr_t address;
    uint8_t bind;
    size_t size;
    uint8_t type;
    Module* module;

    SymbolResolver()
    {
        this->found = false;
    }

    SymbolResolver(uintptr_t address, uint8_t bind, Module* module)
    {
        this->found = true;
        this->address = address;
        this->bind = bind;
        this->size = 0;
        this->type = 0;
        this->module = module;
    }

    SymbolResolver(uintptr_t address, uint8_t bind, size_t size, Module* module)
    {
        this->found = true;
        this->address = address;
        this->bind = bind;
        this->size = size;
        this->type = 0;
        this->module = module;
    }

    SymbolResolver(Symbol symbol) {
        this->found = true;
        this->address = symbol.address;
        this->bind = symbol.bind;
        this->size = symbol.size;
        this->type = symbol.type;
        this->module = symbol.module;
    }


};
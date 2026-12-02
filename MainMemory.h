#pragma once
#include <vector>
#include <cstdint>

const int MEMORY_SIZE = 4 * 1024 * 1024;

class MainMemory
{
private:
    std::vector<uint64_t> memory;

public:
    // เอา address ตัด byte offset ออก
    MainMemory() : memory(MEMORY_SIZE / (1 << 6), 0) {}

    uint64_t readFromMemory(uint32_t address)
    {
        uint32_t blockIdx = address >> 6;
        return memory[blockIdx];
    }
    void writeToMemory(uint32_t address, uint64_t data)
    {
        uint32_t blockIdx = address >> 6;
        memory[blockIdx] = data;
    }
};
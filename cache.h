#pragma once
#include <iostream>
#include <cstdint>
#include <vector>
// memory address size 32
const int MEMORY_ADDRESS_SIZE = 32;
// cache line size 64
// cache sets 64
// cache ways 4

// cache line byte offset size 6
// cache line set index size 6
// cache line byte offset tag 6

class CacheLine
{
private:
    uint8_t tag = 0;
    uint64_t data = 0;

public:
    CacheLine() = default;
    CacheLine(uint8_t t, uint64_t d) : tag(t), data(d) {}

    uint8_t getTag() const { return tag; }
    uint8_t getData() const { return data; }
};

class Cache
{
private:
    std::vector<CacheLine> lines;

public:
    explicit Cache(std::size_t numLines = 256) : lines(numLines) {};
    void read() const // mark const for read-only operation
    {
        for (std::size_t i = 0; i < lines.size(); ++i)
        {
            std::cout << i << ": " << static_cast<int>(lines[i].getTag()) << "\n";
        }
    }
    void write()
    {
        std::cout << "write" << "\n";
    }
};
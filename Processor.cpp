#include <iostream>
#include "MainMemory.h"
#include "Cache.h"

int main()
{
    MainMemory ram;
    Cache cache(ram);

    uint32_t address[6] = {0 << 12, 1 << 12, 2 << 12, 3 << 12, 4 << 12, 5 << 12}; // เลื่อนขึ้นให้ขั้นต่ำอยู่ bit ที่ 12 เพื่อให้ตำแหน่งตรง
    uint64_t vals[6] = {100, 200, 300, 400, 500, 600};

    for (int i = 0; i < 4; i++)
    {
        cache.write(address[i], vals[i]);
    }
    // เลขที่ show คือตัวที่ถูกแทนใน cache ไปแล้วเลยต้องเอามาใส่ใน ram 
    for (int i = 0; i < 4; i++)
    {
        // std::cout << ram.readFromMemory(address[i]);
        std::cout << "addr[" << i << "]: " << ram.readFromMemory(address[i]) << "\n";
    }

    cache.write(address[4], vals[4]);
    cache.write(address[5], vals[5]);
    std::cout << "addr[" << 4 << "]: " << ram.readFromMemory(address[4]) << "\n";
    std::cout << "addr[" << 5 << "]: " << ram.readFromMemory(address[5]) << "\n";
    return 0;
}
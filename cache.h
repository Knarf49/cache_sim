#pragma once
#include <cstdint>
#include <vector>
#include "ReplacementAlgorithms.h"
#include "MainMemory.h"

const int NUM_WAYS = 4;
const int NUM_SETS = 64;
class CacheLine
{
private:
    uint32_t tag = 0;
    uint64_t data = 0;
    bool valid = false; // check if this data exist
    bool dirty = false; // ข้อมูลช่องนี้ถูกแก้ไขไปแล้ว แต่ยังไม่ได้เอาลง ram

public:
    CacheLine() = default;
    CacheLine(uint32_t t, uint64_t d) : tag(t), data(d) {}

    uint32_t getTag() const { return tag; }
    void setTag(uint32_t newTag)
    {
        tag = newTag;
    }
    uint64_t getData() const { return data; }
    void setData(uint64_t newData)
    {
        data = newData;
    }

    bool isValid() const { return valid; }
    void setValid(bool newValid)
    {
        valid = newValid;
    }
    void setDirty(bool newDirty)
    {
        dirty = newDirty;
    }
    bool isDirty() const { return dirty; }
};
class CacheSet
{
private:
    std::vector<CacheLine> lines;

public:
    explicit CacheSet(std::size_t numWays = NUM_WAYS) : lines(numWays) {}

    CacheLine *find(uint32_t tag) // search line from tag
    {
        for (auto &line : lines)
        {
            if (line.getTag() == tag && line.isValid())
            {
                return &line;
            }
        }
        return nullptr;
    }

    // access line via index
    CacheLine &getLine(int idx)
    {
        return lines[idx];
    }
};

class Cache
{
private:
    std::vector<CacheSet> Sets;
    RandomReplacement rd;
    MainMemory &ram;

public:
    explicit Cache(MainMemory &memory, std::size_t numsSet = NUM_SETS, std::size_t numWays = NUM_WAYS) : ram(memory), Sets(numsSet, CacheSet(numWays)) {};
    uint64_t read(uint32_t address)
    {
        uint32_t tag = address >> 12;
        uint8_t setIdx = (address >> 6) & 0x3F; // shift right 6 แล้วเอาแค่ 6 ตัวหลัง
        // uint8_t byteOffset = address & 0x3F;

        CacheLine *line = Sets[setIdx].find(tag); // หา line จาก setIdx

        if (line) // cache hit
        {
            return line->getData();
        }
        // cache miss
        int victimIdx = -1;
        for (int i = 0; i < NUM_WAYS; i++)
        {
            if (!Sets[setIdx].getLine(i).isValid())
            {
                victimIdx = i;
                break;
            }
        }
        if (victimIdx == -1)
        {
            victimIdx = rd.getRandom(NUM_WAYS); // random victim idx if there's no empty cache
        }
        CacheLine &victim_line = Sets[setIdx].getLine(victimIdx);
        victim_line.setDirty(false);
        victim_line.setTag(tag);
        uint64_t fetchedData = ram.readFromMemory(address);
        victim_line.setData(fetchedData);
        victim_line.setValid(true);
        return fetchedData;
    }
    // write back + write allocation
    void write(uint32_t address, uint64_t data)
    {
        // address contain tag, setIndex, byteOffset
        uint32_t tag = address >> 12;
        uint8_t setIdx = (address >> 6) & 0x3F; // shift right 6 แล้วเอาแค่ 6 ตัวหลัง

        // isValid เป็นตัวบอกว่าใน cache มี data อยู่มั้ย
        // อย่าลืมเลือกเฉพาะตัวใน cache ที่ว่างมา random (isValid = False) !!!
        int victimIdx = -1;
        for (int i = 0; i < NUM_WAYS; i++)
        {
            if (!Sets[setIdx].getLine(i).isValid())
            {
                victimIdx = i;
                break;
            }
        }
        if (victimIdx == -1)
        {
            victimIdx = rd.getRandom(NUM_WAYS); // random victim idx if there's no empty cache
        }
        CacheLine *line = Sets[setIdx].find(tag);
        if (line)
        {
            line->setDirty(true);
            line->setData(data);
            return;
        }
        CacheLine &victim_line = Sets[setIdx].getLine(victimIdx);
        if (victim_line.isValid() && victim_line.isDirty())
        {
            //  oldAddress = victim_tag + setIdx + byteOffset
            // revert setIdx back from 1digit decimal to 11-6 (6 bit binary)
            uint32_t oldAddress = (victim_line.getTag() << 12) | (setIdx << 6);
            ram.writeToMemory(oldAddress, victim_line.getData());
        }
        victim_line.setDirty(true);
        victim_line.setTag(tag);
        victim_line.setData(data);
        victim_line.setValid(true);
    }
};
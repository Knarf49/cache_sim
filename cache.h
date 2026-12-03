#pragma once
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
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

struct CacheStatistics
{
    uint32_t cacheAccesses = 0;
    uint32_t cacheHits = 0;

    float GetHitRate() const { return cacheAccesses == 0 ? 0.0f : static_cast<float>(cacheHits) / cacheAccesses; }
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

    const CacheLine &getLine(std::size_t idx) const
    {
        return lines[idx];
    }

    std::size_t getNumWays() const
    {
        return lines.size();
    }
};

class Cache
{
private:
    std::vector<CacheSet> Sets;
    RandomReplacement rd;
    MainMemory &ram;
    CacheStatistics statistics;

    static std::string fitToWidth(const std::string &text, std::size_t width)
    {
        if (text.size() > width)
        {
            if (width <= 2)
            {
                return text.substr(0, width);
            }
            return text.substr(0, width - 2) + "..";
        }
        return text + std::string(width - text.size(), ' ');
    }

    static std::string makeBorder(std::size_t width)
    {
        return '+' + std::string(width - 2, '-') + '+';
    }

    static std::string wrapSetLine(const std::string &inner, std::size_t setBoxWidth)
    {
        return "| " + fitToWidth(inner, setBoxWidth - 4) + " |";
    }

    std::vector<std::string> buildSetBoxLines(std::size_t setIdx, std::size_t setBoxWidth) const
    {
        const std::size_t wayBoxWidth = setBoxWidth - 4;
        const std::size_t wayInnerWidth = wayBoxWidth - 4;
        const std::string setBorder = makeBorder(setBoxWidth);
        const std::string wayBorder = wrapSetLine(makeBorder(wayBoxWidth), setBoxWidth);

        std::vector<std::string> lines;
        lines.push_back(setBorder);

        const std::size_t numWays = Sets[setIdx].getNumWays();
        for (std::size_t w = 0; w < numWays; ++w)
        {
            const CacheLine &line = Sets[setIdx].getLine(w);

            std::ostringstream oss;
            oss << "V:" << (line.isValid() ? 1 : 0)
                << " D:" << (line.isDirty() ? 1 : 0)
                << " T:0x" << std::hex << line.getTag()
                << " Val:" << std::dec << line.getData();

            lines.push_back(wrapSetLine("way" + std::to_string(w), setBoxWidth));
            lines.push_back(wayBorder);
            lines.push_back(wrapSetLine("| " + fitToWidth(oss.str(), wayInnerWidth) + " |", setBoxWidth));
            lines.push_back(wayBorder);
        }

        lines.push_back(setBorder);
        return lines;
    }

public:
    explicit Cache(MainMemory &memory, std::size_t numsSet = NUM_SETS, std::size_t numWays = NUM_WAYS) : ram(memory), Sets(numsSet, CacheSet(numWays)) {};
    uint64_t read(uint32_t address)
    {
        uint32_t tag = address >> 12;
        uint8_t setIdx = (address >> 6) & 0x3F; // shift right 6 แล้วเอาแค่ 6 ตัวหลัง
        // uint8_t byteOffset = address & 0x3F;

        CacheLine *line = Sets[setIdx].find(tag); // หา line จาก setIdx

        //update statistics
        statistics.cacheAccesses++;

        if (line) // cache hit
        {
            statistics.cacheHits++;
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

        statistics.cacheAccesses++;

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
            statistics.cacheHits++;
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

    CacheStatistics GetStatistics() const
    {
        return statistics;
    }

    void ResetStatistics()
    {
        statistics.cacheAccesses = 0;
        statistics.cacheHits = 0;
    }

    void displayCache() const
    {
        std::ios_base::fmtflags flags(std::cout.flags());
        char prevFill = std::cout.fill();

        const std::size_t SETS_PER_ROW = 4;
        const std::size_t SET_BOX_WIDTH = 30;
        const std::size_t SET_GAP = 2;
        const std::size_t ROW_CONTENT_WIDTH = SETS_PER_ROW * SET_BOX_WIDTH + (SETS_PER_ROW - 1) * SET_GAP;

        const std::string outerBorder = makeBorder(ROW_CONTENT_WIDTH + 4);
        const std::string blankRow = "| " + std::string(ROW_CONTENT_WIDTH, ' ') + " |";
        const std::string blankCell(SET_BOX_WIDTH, ' ');
        const std::string gap(SET_GAP, ' ');

        std::cout << "cache\n";
        std::cout << outerBorder << '\n';

        for (std::size_t rowStart = 0; rowStart < Sets.size(); rowStart += SETS_PER_ROW)
        {
            if (rowStart > 0)
            {
                std::cout << blankRow << '\n';
            }

            std::vector<std::vector<std::string>> rowBoxes;
            std::size_t maxLines = 0;
            std::string labelRow;

            for (std::size_t col = 0; col < SETS_PER_ROW; ++col)
            {
                if (col > 0)
                {
                    labelRow += gap;
                }

                const std::size_t setIdx = rowStart + col;
                if (setIdx < Sets.size())
                {
                    labelRow += fitToWidth("set" + std::to_string(setIdx), SET_BOX_WIDTH);
                    rowBoxes.push_back(buildSetBoxLines(setIdx, SET_BOX_WIDTH));
                    if (rowBoxes.back().size() > maxLines)
                    {
                        maxLines = rowBoxes.back().size();
                    }
                }
                else
                {
                    labelRow += blankCell;
                }
            }

            std::cout << "| " << labelRow << " |\n";

            for (std::size_t lineIdx = 0; lineIdx < maxLines; ++lineIdx)
            {
                std::string rowLine;
                for (std::size_t col = 0; col < SETS_PER_ROW; ++col)
                {
                    if (col > 0)
                    {
                        rowLine += gap;
                    }

                    if (col < rowBoxes.size() && lineIdx < rowBoxes[col].size())
                    {
                        rowLine += rowBoxes[col][lineIdx];
                    }
                    else
                    {
                        rowLine += blankCell;
                    }
                }
                std::cout << "| " << rowLine << " |\n";
            }
        }

        std::cout << outerBorder << '\n';

        std::cout.flags(flags);
        std::cout.fill(prevFill);
    }
};
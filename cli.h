#pragma once
#include <cstdint>
#include <string>
#include "Cache.h"
#include "MainMemory.h"

inline bool parseAddress(const std::string &input, uint32_t &out)
{
    if (input.empty() || input[0] == '-' || input[0] == '+')
    {
        return false;
    }

    try
    {
        size_t pos = 0;
        unsigned long long val = 0;

        if (input.size() > 2 && input[0] == '0' && (input[1] == 'x' || input[1] == 'X'))
        {
            if (input.find_first_not_of("0123456789abcdefABCDEF", 2) != std::string::npos)
            {
                return false;
            }
            val = std::stoull(input.substr(2), &pos, 16);
            if (pos != input.size() - 2)
            {
                return false;
            }
        }
        else if (input.size() > 2 && input[0] == '0' && (input[1] == 'b' || input[1] == 'B'))
        {
            if (input.find_first_not_of("01", 2) != std::string::npos)
            {
                return false;
            }
            val = std::stoull(input.substr(2), &pos, 2);
            if (pos != input.size() - 2)
            {
                return false;
            }
        }
        else if (input.size() == 32 && input.find_first_not_of("01") == std::string::npos)
        {
            val = std::stoull(input, &pos, 2);
            if (pos != input.size())
            {
                return false;
            }
        }
        else
        {
            val = std::stoull(input, &pos, 10);
            if (pos != input.size())
            {
                return false;
            }
        }

        if (val > 0xFFFFFFFFULL)
        {
            return false;
        }

        out = static_cast<uint32_t>(val);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

int choice = 0;
int runCli(int argc, char **argv, Cache &cache, MainMemory &ram)
{
    int choice;
    while(true){
        std::cout << "Welcome to RAM simulator" << "\n";
        std::cout << "1. read <address>" << "\n";
        std::cout << "2. write <address> <value>" << "\n";
        std::cout << "3. stats: Hit,miss,Hit Rate(%)" << "\n";
        std::cout << "4. print: display cache status" << "\n";
        std::cout << "5. Exit" << "\n";
        std::cout << "------------------------------" << "\n";
        std::cout << "Enter option: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
        {
            // read <address>
            uint32_t address;
            std::string addrStr;
            std::cout << "Enter address: ";
            std::cin >> addrStr;
            if (!parseAddress(addrStr, address))
            {
                std::cout << "Invalid address format. Use decimal, hex (0x...), or binary (0b... / 32-bit).\n";
                break;
            }
            std::cout << "Address Output: " << "\n";
            std::cout << cache.read(address) << '\n';
            break;
        }
        case 2:
        {
            // write <address> <value>
            uint32_t address;
            uint64_t data;
            std::string addrStr;

            std::cout << "Enter address: ";
            std::cin >> addrStr;
            if (!parseAddress(addrStr, address))
            {
                std::cout << "Invalid address format. Use decimal, hex (0x...), or binary (0b... / 32-bit).\n";
                break;
            }
            std::cout << "Enter data: ";
            std::cin >> data;
            cache.write(address, data);

            std::cout << "write successfully!\n";
            break;
        }
        case 3:
        {
            // stats: Hit,miss,Hit Rate(%)
            CacheStatistics stats = cache.GetStatistics();
            uint32_t hits = stats.cacheHits;
            uint32_t misses = stats.cacheAccesses - stats.cacheHits;
            float hitRate = stats.cacheAccesses == 0
                                ? 0.0f
                                : (static_cast<float>(stats.cacheHits) / stats.cacheAccesses) * 100.0f;
            std::cout << "Hits: " << hits << "\n";
            std::cout << "Misses: " << misses << "\n";
            std::cout << "Hit Rate: " << hitRate << "%\n";
            break;
        }
        case 4:
        {
            cache.displayCache();
            break;
        }
        case 5:
        {
            // exit
            std::cout << "Exiting...\n";
            return 1;
        }
        default:
        {
            std::cout << "Invalid choice. Try 1-6.\n";
            break;
        }
        }
        std::cout << "------------------------------" << '\n';
    }
    return 0;
}
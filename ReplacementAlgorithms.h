#pragma once
#include <random>
#include <iostream>

// random replacement
class RandomReplacement
{
private:
    static int generateRandomNum(int line_size)
    {
        static std::random_device rd;
        static std::mt19937 generator(rd());
        std::uniform_int_distribution<int> distribution(0, line_size - 1);
        return static_cast<uint8_t>(distribution(generator));
    }

public:
    int getRandom(int line_size)
    {
        return generateRandomNum(line_size);
    }
};
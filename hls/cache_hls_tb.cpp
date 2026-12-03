#include <cassert>
#include <cstdint>
#include <cstdio>
#include "cache_hls.h"

static uint64_t main_mem[MEM_DEPTH];

static uint32_t make_addr(uint32_t tag, uint32_t set_idx, uint32_t byte_off = 0)
{
    return (tag << 12) | ((set_idx & 0x3Fu) << 6) | (byte_off & 0x3Fu);
}

int main()
{
    for (uint32_t i = 0; i < MEM_DEPTH; ++i)
    {
        main_mem[i] = 0;
    }

    uint64_t read_data = 0;
    uint32_t accesses = 0;
    uint32_t hits = 0;

    // 0. Reset stats
    cache_top(false, true, 0, 0, read_data, accesses, hits, main_mem);
    assert(accesses == 0 && hits == 0);

    // 1. Read miss: seed main_mem for set 3, tag 1
    const uint32_t addr_t1_s3 = make_addr(1, 3);
    main_mem[(addr_t1_s3 >> 6) & MEM_ADDR_MASK] = 0x1122334455667788ULL;

    cache_top(false, false, addr_t1_s3, 0, read_data, accesses, hits, main_mem);
    assert(read_data == 0x1122334455667788ULL);
    assert(accesses == 1 && hits == 0);

    // 2. Read hit on same address
    cache_top(false, false, addr_t1_s3, 0, read_data, accesses, hits, main_mem);
    assert(read_data == 0x1122334455667788ULL);
    assert(accesses == 2 && hits == 1);

    // 3. Write hit: update value in cache (write-back: main_mem not updated yet)
    cache_top(true, false, addr_t1_s3, 0xAABBCCDDEEFF0011ULL, read_data, accesses, hits, main_mem);
    assert(accesses == 3 && hits == 2);
    assert(main_mem[(addr_t1_s3 >> 6) & MEM_ADDR_MASK] == 0x1122334455667788ULL);

    // Read back updated value from cache (hit)
    cache_top(false, false, addr_t1_s3, 0, read_data, accesses, hits, main_mem);
    assert(read_data == 0xAABBCCDDEEFF0011ULL);
    assert(accesses == 4 && hits == 3);

    // 4. Fill remaining 3 ways of set 3 with dirty writes (tags 2, 3, 4) -> 3 write misses
    for (uint32_t t = 2; t <= 4; ++t)
    {
        const uint32_t a = make_addr(t, 3);
        cache_top(true, false, a, 0xDEAD000000000000ULL | t, read_data, accesses, hits, main_mem);
    }
    assert(accesses == 7 && hits == 3);

    // 5. Eviction & write-back test:
    // All 4 ways in set 3 are valid and dirty (tags 1..4).
    // Accessing more tags in set 3 must evict dirty lines and write them back to main_mem.
    for (uint32_t t = 5; t <= 12; ++t)
    {
        const uint32_t a = make_addr(t, 3);
        main_mem[(a >> 6) & MEM_ADDR_MASK] = 0xCAFE000000000000ULL | t;
        cache_top(true, false, a, 0xBEEF000000000000ULL | t, read_data, accesses, hits, main_mem);
    }
    assert(accesses == 15 && hits == 3);

    // Verify at least one of the original dirty lines (tags 1..4) was evicted and written back
    // and that every line from tags 1..12 is consistent (either in cache or written back to main_mem).
    int written_back_count = 0;
    if (main_mem[(make_addr(1, 3) >> 6) & MEM_ADDR_MASK] == 0xAABBCCDDEEFF0011ULL)
    {
        written_back_count++;
    }
    for (uint32_t t = 2; t <= 4; ++t)
    {
        if (main_mem[(make_addr(t, 3) >> 6) & MEM_ADDR_MASK] == (0xDEAD000000000000ULL | t))
        {
            written_back_count++;
        }
    }
    assert(written_back_count >= 1);

    // Read all tags 1..12; since dirty evictions write back to main_mem, every tag must return its latest value!
    for (uint32_t t = 1; t <= 12; ++t)
    {
        const uint32_t a = make_addr(t, 3);
        const uint64_t expected = (t == 1) ? 0xAABBCCDDEEFF0011ULL
                                           : ((t <= 4) ? (0xDEAD000000000000ULL | t)
                                                       : (0xBEEF000000000000ULL | t));
        cache_top(false, false, a, 0, read_data, accesses, hits, main_mem);
        assert(read_data == expected);
    }

    // 6. Reset statistics test
    cache_top(false, true, 0, 0, read_data, accesses, hits, main_mem);
    assert(accesses == 0 && hits == 0);

    std::printf("ALL CACHE HLS TESTS PASSED (written_back_count=%d)\n", written_back_count);
    return 0;
}

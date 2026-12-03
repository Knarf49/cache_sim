#ifndef CACHE_HLS_H
#define CACHE_HLS_H

#include <cstdint>

static constexpr int NUM_WAYS = 4;
static constexpr int NUM_SETS = 64;
static constexpr uint32_t MEMORY_SIZE_BYTES = 4u * 1024u * 1024u;
static constexpr uint32_t MEM_DEPTH = MEMORY_SIZE_BYTES >> 6; // 65536 blocks (64-bit word per block)
static constexpr uint32_t MEM_ADDR_MASK = MEM_DEPTH - 1u;

// Synthesizable 4-way set-associative write-back, write-allocate cache top-level.
// When reset_stats is true, resets hit/access counters to 0 without accessing memory.
void cache_top(
    bool is_write,
    bool reset_stats,
    uint32_t address,
    uint64_t write_data,
    uint64_t &read_data,
    uint32_t &access_count,
    uint32_t &hit_count,
    uint64_t main_mem[MEM_DEPTH]);

#endif // CACHE_HLS_H

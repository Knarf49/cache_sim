#include "cache_hls.h"

// 32-bit maximal-length Galois LFSR (x^32 + x^22 + x^2 + x + 1)
// Produces a 2-bit way index in [0, NUM_WAYS - 1].
static uint8_t next_random_way(uint32_t &state)
{
#pragma HLS INLINE
    bool lsb = (state & 1u) != 0u;
    state >>= 1;
    if (lsb)
    {
        state ^= 0x80200003u;
    }
    return static_cast<uint8_t>(state & 0x3u);
}

void cache_top(
    bool is_write,
    bool reset_stats,
    uint32_t address,
    uint64_t write_data,
    uint64_t &read_data,
    uint32_t &access_count,
    uint32_t &hit_count,
    uint64_t main_mem[MEM_DEPTH])
{
#pragma HLS INTERFACE ap_ctrl_hs port=return
#pragma HLS INTERFACE ap_none port=is_write
#pragma HLS INTERFACE ap_none port=reset_stats
#pragma HLS INTERFACE ap_none port=address
#pragma HLS INTERFACE ap_none port=write_data
#pragma HLS INTERFACE ap_vld port=read_data
#pragma HLS INTERFACE ap_vld port=access_count
#pragma HLS INTERFACE ap_vld port=hit_count
#pragma HLS INTERFACE ap_memory port=main_mem

    // Persistent cache storage (64 sets x 4 ways)
    static uint32_t cache_tag[NUM_SETS][NUM_WAYS];
    static uint64_t cache_data[NUM_SETS][NUM_WAYS];
    static bool cache_valid[NUM_SETS][NUM_WAYS];
    static bool cache_dirty[NUM_SETS][NUM_WAYS];
#pragma HLS ARRAY_PARTITION variable=cache_tag complete dim=2
#pragma HLS ARRAY_PARTITION variable=cache_data complete dim=2
#pragma HLS ARRAY_PARTITION variable=cache_valid complete dim=2
#pragma HLS ARRAY_PARTITION variable=cache_dirty complete dim=2

    // Persistent statistics & LFSR PRNG seed (non-zero)
    static uint32_t stats_accesses = 0;
    static uint32_t stats_hits = 0;
    static uint32_t lfsr_state = 0xACE1u;

    if (reset_stats)
    {
        stats_accesses = 0;
        stats_hits = 0;
        read_data = 0;
        access_count = 0;
        hit_count = 0;
        return;
    }

    const uint32_t tag = address >> 12;
    const uint8_t set_idx = static_cast<uint8_t>((address >> 6) & 0x3Fu);
    const uint32_t mem_idx = (address >> 6) & MEM_ADDR_MASK;

    stats_accesses++;

    int hit_way = -1;
    int empty_way = -1;

WAY_SCAN:
    for (int w = 0; w < NUM_WAYS; ++w)
    {
#pragma HLS UNROLL
        const bool v = cache_valid[set_idx][w];
        if (v && (cache_tag[set_idx][w] == tag))
        {
            hit_way = w;
        }
        if (!v && (empty_way == -1))
        {
            empty_way = w;
        }
    }

    if (hit_way != -1)
    {
        stats_hits++;
        if (is_write)
        {
            cache_data[set_idx][hit_way] = write_data;
            cache_dirty[set_idx][hit_way] = true;
            read_data = 0;
        }
        else
        {
            read_data = cache_data[set_idx][hit_way];
        }
    }
    else
    {
        const int victim_way = (empty_way != -1)
                                   ? empty_way
                                   : static_cast<int>(next_random_way(lfsr_state));

        // Write back dirty victim line before replacement
        if (cache_valid[set_idx][victim_way] && cache_dirty[set_idx][victim_way])
        {
            const uint32_t old_mem_idx =
                ((cache_tag[set_idx][victim_way] << 6) | static_cast<uint32_t>(set_idx)) & MEM_ADDR_MASK;
            main_mem[old_mem_idx] = cache_data[set_idx][victim_way];
        }

        if (is_write)
        {
            cache_dirty[set_idx][victim_way] = true;
            cache_tag[set_idx][victim_way] = tag;
            cache_data[set_idx][victim_way] = write_data;
            cache_valid[set_idx][victim_way] = true;
            read_data = 0;
        }
        else
        {
            const uint64_t fetched = main_mem[mem_idx];
            cache_dirty[set_idx][victim_way] = false;
            cache_tag[set_idx][victim_way] = tag;
            cache_data[set_idx][victim_way] = fetched;
            cache_valid[set_idx][victim_way] = true;
            read_data = fetched;
        }
    }

    access_count = stats_accesses;
    hit_count = stats_hits;
}

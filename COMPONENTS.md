# Cache Circuit Hardware Components Inventory

This document lists the digital-logic and hardware components required to construct the synthesized 4-way set-associative cache circuit defined in [`cache_hls.h`](file:///C:/cache_sim/hls/cache_hls.h) and [`cache_hls.cpp`](file:///C:/cache_sim/hls/cache_hls.cpp), alongside the FPGA resource bill of materials from [`cache_top_csynth.rpt`](file:///C:/cache_sim/hls/cache_hls_proj/solution1/syn/report/cache_top_csynth.rpt).

---

## 1. Cache Specifications Overview

| Parameter | Value | Notes |
| :--- | :--- | :--- |
| **Associativity** | 4 ways | Fully partitioned across ways for parallel lookup |
| **Number of Sets** | 64 sets | Indexed by 6-bit set index |
| **Total Cache Lines** | 256 lines | `64 sets × 4 ways` |
| **Address Bus Width** | 32 bits | `20-bit Tag \| 6-bit Set Index \| 6-bit Block Offset` |
| **Data Word Width** | 64 bits | 64-bit data payload per cache line |
| **Total Cache Data Capacity** | 2,048 bytes (16,384 bits) | `256 lines × 64-bit word` |
| **Total Tag & Metadata Storage** | 5,632 bits | `256 × 20-bit tag` + `256 × 1-bit valid` + `256 × 1-bit dirty` |
| **Main Memory Space** | 4 MB byte-addressable space | Implemented as `65,536 × 64-bit` blocks (16-bit block address) |
| **Write Policy** | Write-back + Write-allocate | Tracks modified lines with per-line dirty bits |
| **Replacement Policy** | Empty-first, then Random | 32-bit maximal-length Galois LFSR PRNG on full-set miss |
| **Statistics** | Access & Hit Counters | Two 32-bit counters with synchronous reset |

---

## 2. Memory & Storage Components

| Component | Qty | Dimensions / Bit-Width | Total Capacity | Purpose |
| :--- | :---: | :--- | :--- | :--- |
| **Tag SRAM Banks** | 4 | `64 words × 20 bits` (single-port) | 5,120 bits (4 × BRAM_18K) | Stores the 20-bit upper address tag for each way (`way 0`–`3`) |
| **Data SRAM Banks** | 4 | `64 words × 64 bits` (single-port) | 16,384 bits (8 × BRAM_18K) | Stores the 64-bit data block for each way (`way 0`–`3`) |
| **Valid Bit Arrays** | 4 | `64 words × 1 bit` (single-port) | 256 bits | Indicates whether each line in `way 0`–`3` holds valid data |
| **Dirty Bit Arrays** | 4 | `64 words × 1 bit` (single-port) | 256 bits | Indicates whether each line in `way 0`–`3` has been modified |
| **External Main Memory** | 1 | `65,536 words × 64 bits` (`ap_memory`) | 4,194,304 bits (512 KB) | Backing store covering the 4 MB address space at 64-byte block stride |

---

## 3. Combinational Logic Components

### 3.1 Bit Slicers & Address Concatenators

| Component | Qty | Bit-Width | Purpose |
| :--- | :---: | :--- | :--- |
| **Tag Field Slicer** | 1 | `32-bit → 20-bit` (`[31:12]`) | Extracts the 20-bit tag from the 32-bit input address |
| **Set Index Slicer** | 1 | `32-bit → 6-bit` (`[11:6]`) | Extracts the 6-bit set index used to address all cache SRAM banks |
| **Main Memory Index Slicer** | 1 | `32-bit → 16-bit` (`[21:6]`) | Extracts the 16-bit block index for main memory reads on cache miss |
| **Write-Back Address Concatenator** | 1 | `10-bit + 6-bit → 16-bit` | Forms the 16-bit eviction block index from the victim tag's lower 10 bits and the 6-bit set index |
| **LFSR Way Slicer** | 1 | `32-bit → 2-bit` (`[1:0]`) | Extracts the 2-bit pseudo-random victim way index (`0`–`3`) |

### 3.2 Comparators, Gates & Priority Logic

| Component | Qty | Bit-Width | Purpose |
| :--- | :---: | :--- | :--- |
| **Tag Equality Comparators** | 4 | 20-bit | Compares the incoming 20-bit tag against all 4 ways in parallel |
| **Hit/Status Equality Comparators** | 3 | 2-bit / 3-bit | Checks whether a valid hit way or an empty way was found (`!= -1` / `== -1`) |
| **AND Gates** | 7 | 1-bit (2-input) | Evaluates per-way valid-tag hits (4), empty-way masks (2), and dirty write-back eligibility (`valid && dirty`, 1) |
| **Inverters / 1-bit XOR Gates** | 3 | 1-bit | Inverts valid bits during empty-way detection (`not_v`, `xor_ln80*`) |
| **OR Gate** | 1 | 1-bit | Combines per-way hit signals into an overall hit/miss indicator |
| **Empty-Way Priority Selector** | 1 | 4-way → 2-bit/3-bit | Selects the lowest-numbered invalid way (`0`–`3`) when a set has at least one empty slot |
| **32-bit XOR Gate Array** | 1 | 32-bit | Applies Galois LFSR feedback polynomial `0x80200003` (`x^32 + x^22 + x^2 + x + 1`) |

### 3.3 Multiplexers

| Component | Qty | Width / Type | Purpose |
| :--- | :---: | :--- | :--- |
| **Sparse Way-Select Muxes (`sparsemux`)** | 5 | 4-to-1 (2× 64-bit, 1× 10-bit, 2× 1-bit) | Selects data, lower tag bits, valid bit, and dirty bit from the chosen hit or victim way |
| **LFSR Feedback Mux** | 1 | 2-to-1, 32-bit | Chooses between shifted LFSR state and XOR-folded state based on LSB |
| **Victim Way Selection Mux** | 1 | 2-to-1, 2-bit | Selects empty way index if available, otherwise the LFSR random way index |
| **SRAM Address & Data Input Muxes** | 24 | 3-to-1 to 5-to-1 (6-bit, 64-bit, 1-bit) | Arbitrates read/write addresses (16 muxes) and write-data (8 muxes) across lookup, eviction, fill, and hit-write cycles |
| **Main Memory Address Mux** | 1 | 3-to-1, 16-bit | Selects between eviction block address and miss-fetch block address |
| **Output & Counter Muxes** | 5 | 2-to-1 to 4-to-1 (32-bit, 64-bit) | Selects reset values or updated values for `read_data`, `access_count`, `hit_count`, and counters |
| **FSM Next-State Multiplexer** | 1 | 11-input, 10-bit one-hot | Determines the next controller state based on reset, hit/miss, dirty-victim, and read/write flags |

---

## 4. Sequential & Control Components

| Component | Qty | Bit-Width | Purpose |
| :--- | :---: | :--- | :--- |
| **FSM Control Unit (`ap_CS_fsm`)** | 1 | 10-bit (one-hot, 10 states) | Sequences `ap_ctrl_hs` handshaking, tag lookup, hit/miss handling, dirty write-back, and memory fill (`1`–`7` cycles) |
| **Galois LFSR PRNG Register (`lfsr_state`)** | 1 | 32-bit (seed `0xACE1`) | Holds pseudo-random state; shifts right and updates on full-set cache misses |
| **Access Counter (`stats_accesses`)** | 1 | 32-bit register + 32-bit `+1` adder | Counts total cache accesses; clears synchronously when `reset_stats` is asserted |
| **Hit Counter (`stats_hits`)** | 1 | 32-bit register + 32-bit `+1` adder | Counts cache hits; clears synchronously when `reset_stats` is asserted |
| **Input & Pipeline Registers** | 48 | 1-bit to 64-bit | Latches `address`, `write_data`, `is_write`, `reset_stats`, set indices, comparison results, and intermediate values |
| **Output Holding Registers** | 3 | 64-bit (`read_data`), 2× 32-bit (`access_count`, `hit_count`) | Holds valid output values alongside `ap_vld` valid strobes |
| **Clock & Reset Inputs** | 2 | 1-bit each (`ap_clk`, `ap_rst`) | Global synchronous clock (`10.00 ns` target period) and reset signal |

---

## 5. FPGA Implementation Bill of Materials

Synthesized from [`cache_top_csynth.rpt`](file:///C:/cache_sim/hls/cache_hls_proj/solution1/syn/report/cache_top_csynth.rpt) (Vitis HLS `2025.2`):

| Attribute / Resource | Specification / Used | Available (Device) | Utilization | Breakdown |
| :--- | :---: | :---: | :---: | :--- |
| **Target FPGA Device** | `xc7s100-fgga676-1` | — | — | AMD/Xilinx Spartan-7 family |
| **Clock Period** | `10.00 ns` target (`7.219 ns` est.) | — | — | `2.70 ns` clock uncertainty |
| **Execution Latency** | `1` – `7` cycles (`10` – `70 ns`) | — | — | Reset: 1 cycle; Miss with write-back: up to 7 cycles |
| **BRAM_18K** | **12** | 240 | 5% | 8 for Data SRAMs (4 × 2) + 4 for Tag SRAMs (4 × 1) |
| **DSP** | **0** | 160 | 0% | None required |
| **Flip-Flops (FF)** | **652** | 128,000 | ~0% | 644 Registers (FSM, LFSR, counters, pipeline) + 8 Memory (Valid/Dirty arrays) |
| **LUTs** | **1,066** | 64,000 | 1% | 620 Multiplexer + 333 Expression + 105 Instance (`sparsemux`) + 8 Memory |
| **URAM** | **0** | 0 | 0% | Not present on target device |

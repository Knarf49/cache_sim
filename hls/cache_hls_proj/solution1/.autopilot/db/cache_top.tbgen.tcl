set moduleName cache_top
set isTopModule 1
set isCombinational 0
set isDatapathOnly 0
set isPipelined 0
set isPipelined_legacy 0
set pipeline_type none
set FunctionProtocol ap_ctrl_hs
set restart_counter_num 0
set isOneStateSeq 0
set ProfileFlag 0
set StallSigGenFlag 0
set isEnableWaveformDebug 1
set hasInterrupt 0
set DLRegFirstOffset 0
set DLRegItemOffset 0
set svuvm_can_support 1
set cdfgNum 2
set C_modelName {cache_top}
set C_modelType { void 0 }
set ap_memory_interface_dict [dict create]
dict set ap_memory_interface_dict main_mem { MEM_WIDTH 64 MEM_SIZE 524288 MASTER_TYPE BRAM_CTRL MEM_ADDRESS_MODE WORD_ADDRESS PACKAGE_IO port READ_LATENCY 1 }
set C_modelArgList {
	{ is_write uint 1 regular  }
	{ reset_stats uint 1 regular  }
	{ address int 32 regular  }
	{ write_data int 64 regular  }
	{ read_data int 64 regular {pointer 1}  }
	{ access_count int 32 regular {pointer 1}  }
	{ hit_count int 32 regular {pointer 1}  }
	{ main_mem int 64 regular {array 65536 { 2 3 } 1 1 }  }
}
set hasAXIMCache 0
set l_AXIML2Cache [list]
set AXIMCacheInstDict [dict create]
set C_modelArgMapList {[ 
	{ "Name" : "is_write", "interface" : "wire", "bitwidth" : 1, "direction" : "READONLY"} , 
 	{ "Name" : "reset_stats", "interface" : "wire", "bitwidth" : 1, "direction" : "READONLY"} , 
 	{ "Name" : "address", "interface" : "wire", "bitwidth" : 32, "direction" : "READONLY"} , 
 	{ "Name" : "write_data", "interface" : "wire", "bitwidth" : 64, "direction" : "READONLY"} , 
 	{ "Name" : "read_data", "interface" : "wire", "bitwidth" : 64, "direction" : "WRITEONLY"} , 
 	{ "Name" : "access_count", "interface" : "wire", "bitwidth" : 32, "direction" : "WRITEONLY"} , 
 	{ "Name" : "hit_count", "interface" : "wire", "bitwidth" : 32, "direction" : "WRITEONLY"} , 
 	{ "Name" : "main_mem", "interface" : "memory", "bitwidth" : 64, "direction" : "READWRITE"} ]}
# RTL Port declarations: 
set portNum 21
set portList { 
	{ ap_clk sc_in sc_logic 1 clock -1 } 
	{ ap_rst sc_in sc_logic 1 reset -1 active_high_sync } 
	{ ap_start sc_in sc_logic 1 start -1 } 
	{ ap_done sc_out sc_logic 1 predone -1 } 
	{ ap_idle sc_out sc_logic 1 done -1 } 
	{ ap_ready sc_out sc_logic 1 ready -1 } 
	{ is_write sc_in sc_lv 1 signal 0 } 
	{ reset_stats sc_in sc_lv 1 signal 1 } 
	{ address sc_in sc_lv 32 signal 2 } 
	{ write_data sc_in sc_lv 64 signal 3 } 
	{ read_data sc_out sc_lv 64 signal 4 } 
	{ read_data_ap_vld sc_out sc_logic 1 outvld 4 } 
	{ access_count sc_out sc_lv 32 signal 5 } 
	{ access_count_ap_vld sc_out sc_logic 1 outvld 5 } 
	{ hit_count sc_out sc_lv 32 signal 6 } 
	{ hit_count_ap_vld sc_out sc_logic 1 outvld 6 } 
	{ main_mem_address0 sc_out sc_lv 16 signal 7 } 
	{ main_mem_ce0 sc_out sc_logic 1 signal 7 } 
	{ main_mem_we0 sc_out sc_logic 1 signal 7 } 
	{ main_mem_d0 sc_out sc_lv 64 signal 7 } 
	{ main_mem_q0 sc_in sc_lv 64 signal 7 } 
}
set NewPortList {[ 
	{ "name": "ap_clk", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "clock", "bundle":{"name": "ap_clk", "role": "default" }} , 
 	{ "name": "ap_rst", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "reset", "bundle":{"name": "ap_rst", "role": "default" }} , 
 	{ "name": "ap_start", "direction": "in", "datatype": "sc_logic", "bitwidth":1, "type": "start", "bundle":{"name": "ap_start", "role": "default" }} , 
 	{ "name": "ap_done", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "predone", "bundle":{"name": "ap_done", "role": "default" }} , 
 	{ "name": "ap_idle", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "done", "bundle":{"name": "ap_idle", "role": "default" }} , 
 	{ "name": "ap_ready", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "ready", "bundle":{"name": "ap_ready", "role": "default" }} , 
 	{ "name": "is_write", "direction": "in", "datatype": "sc_lv", "bitwidth":1, "type": "signal", "bundle":{"name": "is_write", "role": "default" }} , 
 	{ "name": "reset_stats", "direction": "in", "datatype": "sc_lv", "bitwidth":1, "type": "signal", "bundle":{"name": "reset_stats", "role": "default" }} , 
 	{ "name": "address", "direction": "in", "datatype": "sc_lv", "bitwidth":32, "type": "signal", "bundle":{"name": "address", "role": "default" }} , 
 	{ "name": "write_data", "direction": "in", "datatype": "sc_lv", "bitwidth":64, "type": "signal", "bundle":{"name": "write_data", "role": "default" }} , 
 	{ "name": "read_data", "direction": "out", "datatype": "sc_lv", "bitwidth":64, "type": "signal", "bundle":{"name": "read_data", "role": "default" }} , 
 	{ "name": "read_data_ap_vld", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "outvld", "bundle":{"name": "read_data", "role": "ap_vld" }} , 
 	{ "name": "access_count", "direction": "out", "datatype": "sc_lv", "bitwidth":32, "type": "signal", "bundle":{"name": "access_count", "role": "default" }} , 
 	{ "name": "access_count_ap_vld", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "outvld", "bundle":{"name": "access_count", "role": "ap_vld" }} , 
 	{ "name": "hit_count", "direction": "out", "datatype": "sc_lv", "bitwidth":32, "type": "signal", "bundle":{"name": "hit_count", "role": "default" }} , 
 	{ "name": "hit_count_ap_vld", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "outvld", "bundle":{"name": "hit_count", "role": "ap_vld" }} , 
 	{ "name": "main_mem_address0", "direction": "out", "datatype": "sc_lv", "bitwidth":16, "type": "signal", "bundle":{"name": "main_mem", "role": "address0" }} , 
 	{ "name": "main_mem_ce0", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "signal", "bundle":{"name": "main_mem", "role": "ce0" }} , 
 	{ "name": "main_mem_we0", "direction": "out", "datatype": "sc_logic", "bitwidth":1, "type": "signal", "bundle":{"name": "main_mem", "role": "we0" }} , 
 	{ "name": "main_mem_d0", "direction": "out", "datatype": "sc_lv", "bitwidth":64, "type": "signal", "bundle":{"name": "main_mem", "role": "d0" }} , 
 	{ "name": "main_mem_q0", "direction": "in", "datatype": "sc_lv", "bitwidth":64, "type": "signal", "bundle":{"name": "main_mem", "role": "q0" }}  ]}

set ArgLastReadFirstWriteLatency {
	cache_top {
		is_write {Type I LastRead 0 FirstWrite -1}
		reset_stats {Type I LastRead 0 FirstWrite -1}
		address {Type I LastRead 0 FirstWrite -1}
		write_data {Type I LastRead 0 FirstWrite -1}
		read_data {Type O LastRead -1 FirstWrite 7}
		access_count {Type O LastRead -1 FirstWrite 7}
		hit_count {Type O LastRead -1 FirstWrite 7}
		main_mem {Type IO LastRead 6 FirstWrite 5}
		stats_hits {Type IO LastRead -1 FirstWrite -1}
		stats_accesses {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_3 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_7 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_2 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_6 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_1 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_5 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_4 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_15 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_11 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_14 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_10 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_13 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_9 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_12 {Type IO LastRead -1 FirstWrite -1}
		cache_top_bool_bool_unsigned_int_unsigned_long_long_unsigned_long_long_uns_8 {Type IO LastRead -1 FirstWrite -1}
		lfsr_state {Type IO LastRead -1 FirstWrite -1}}}

set hasDtUnsupportedChannel 0

set PerformanceInfo {[
	{"Name" : "Latency", "Min" : "1", "Max" : "7"}
	, {"Name" : "Interval", "Min" : "2", "Max" : "8"}
]}

set PipelineEnableSignalInfo {[
]}

set Spec2ImplPortList { 
	is_write { ap_none {  { is_write in_data 0 1 } } }
	reset_stats { ap_none {  { reset_stats in_data 0 1 } } }
	address { ap_none {  { address in_data 0 32 } } }
	write_data { ap_none {  { write_data in_data 0 64 } } }
	read_data { ap_vld {  { read_data out_data 1 64 }  { read_data_ap_vld out_vld 1 1 } } }
	access_count { ap_vld {  { access_count out_data 1 32 }  { access_count_ap_vld out_vld 1 1 } } }
	hit_count { ap_vld {  { hit_count out_data 1 32 }  { hit_count_ap_vld out_vld 1 1 } } }
	main_mem { ap_memory {  { main_mem_address0 mem_address 1 16 }  { main_mem_ce0 mem_ce 1 1 }  { main_mem_we0 mem_we 1 1 }  { main_mem_d0 mem_din 1 64 }  { main_mem_q0 in_data 0 64 } } }
}

set maxi_interface_dict [dict create]

# RTL port scheduling information:
set fifoSchedulingInfoList { 
}

# RTL bus port read request latency information:
set busReadReqLatencyList { 
}

# RTL bus port write response latency information:
set busWriteResLatencyList { 
}

# RTL array port load latency information:
set memoryLoadLatencyList { 
}

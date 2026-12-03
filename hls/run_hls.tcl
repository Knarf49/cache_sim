open_project -reset cache_hls_proj
set_top cache_top
add_files cache_hls.cpp
add_files -tb cache_hls_tb.cpp
open_solution -reset "solution1" -flow_target vivado
set_part {xc7s100fgga676-1}
create_clock -period 10 -name default
csim_design
csynth_design
exit

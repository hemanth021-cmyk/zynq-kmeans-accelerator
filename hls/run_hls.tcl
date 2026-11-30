cd C:/KMeans_Project/hls
open_project kmeans_hls_build -reset
set_top kmeans_accel
add_files dist_sq_hls.cpp
add_files -tb tb_dist_sq_hls.cpp

open_solution "solution1" -reset
set_part {xc7z010clg400-1}
create_clock -period 10 -name default

# Synthesize C++ to Verilog & Export IP for Vivado Block Design
csynth_design
export_design -format ip_catalog

exit

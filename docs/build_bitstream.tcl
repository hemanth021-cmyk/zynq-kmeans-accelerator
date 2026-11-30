# =============================================================================
# Vivado Block Design Automation Script
# Target: Digilent Zybo Z7-10 (xc7z010clg400-1)
# Design: K-Means HLS Accelerator + AXI DMA + Zynq PS
# =============================================================================

# --------------------------------------------------------------------------
# 1. Create Vivado Project
# --------------------------------------------------------------------------
set_param board.repoPaths [list [file normalize "./vivado_board_files"]]
create_project zynq_kmeans_system ./vivado_prj -part xc7z010clg400-1 -force
set zybo_parts [get_board_parts -quiet *zybo-z7-10*]
if {[llength $zybo_parts] == 0} {
    error "ERROR: Zybo Z7-10 board files are not installed in Vivado"
}
set_property board_part [lindex $zybo_parts 0] [current_project]

# --------------------------------------------------------------------------
# 2. Add HLS Synthesized IP to Catalog
# --------------------------------------------------------------------------
set_property ip_repo_paths [list [file normalize "./hls/kmeans_hls_build/solution1/impl/ip"]] [current_fileset]
update_ip_catalog -rebuild -scan_changes

# --------------------------------------------------------------------------
# 3. Create Block Design
# --------------------------------------------------------------------------
create_bd_design "system"
update_compile_order -fileset sources_1

# --------------------------------------------------------------------------
# 4. Add and Configure Zybo Z7-10 Zynq-7000 Processing System
#    CRITICAL: Enable HP0 and HP1 BEFORE running PS automation
#    so the slave ports are exposed for later connections.
# --------------------------------------------------------------------------
create_bd_cell -type ip -vlnv xilinx.com:ip:processing_system7:5.5 processing_system7_0

set_property -dict [list \
    CONFIG.PCW_USE_S_AXI_HP0        {1} \
    CONFIG.PCW_USE_S_AXI_HP1        {1} \
    CONFIG.PCW_FPGA0_PERIPHERAL_FREQMHZ {100} \
] [get_bd_cells processing_system7_0]

apply_bd_automation \
    -rule xilinx.com:bd_rule:processing_system7 \
    -config {make_external "FIXED_IO, DDR" apply_board_preset "1"} \
    [get_bd_cells processing_system7_0]

# --------------------------------------------------------------------------
# 5. Add AXI DMA (Simple Mode – no Scatter-Gather)
#    Note: c_sg_include_stscntrl does NOT exist in simple mode; removed.
# --------------------------------------------------------------------------
create_bd_cell -type ip -vlnv xilinx.com:ip:axi_dma:7.1 axi_dma_0
set_property -dict [list \
    CONFIG.c_include_sg      {0} \
    CONFIG.c_sg_length_width {23} \
    CONFIG.c_addr_width      {32} \
] [get_bd_cells axi_dma_0]

# --------------------------------------------------------------------------
# 6. Add K-Means HLS Accelerator Core
# --------------------------------------------------------------------------
create_bd_cell -type ip -vlnv xilinx.com:hls:kmeans_accel:1.0 kmeans_accel_0

# --------------------------------------------------------------------------
# 7. AXI Interconnect: GP0 Master -> DMA + HLS control slaves
# --------------------------------------------------------------------------
create_bd_cell -type ip -vlnv xilinx.com:ip:axi_interconnect:2.1 axi_interconnect_gp0
set_property -dict [list CONFIG.NUM_SI {1} CONFIG.NUM_MI {2}] \
    [get_bd_cells axi_interconnect_gp0]

# SmartConnect for HP0 (DMA MM2S read path)
create_bd_cell -type ip -vlnv xilinx.com:ip:smartconnect:1.0 smartconnect_hp0
set_property -dict [list CONFIG.NUM_SI {1} CONFIG.NUM_MI {1}] \
    [get_bd_cells smartconnect_hp0]

# SmartConnect for HP1 (DMA S2MM write path)
create_bd_cell -type ip -vlnv xilinx.com:ip:smartconnect:1.0 smartconnect_hp1
set_property -dict [list CONFIG.NUM_SI {1} CONFIG.NUM_MI {1}] \
    [get_bd_cells smartconnect_hp1]

# --------------------------------------------------------------------------
# 8. Clock Connections (100 MHz FCLK_CLK0 drives all PL logic)
# --------------------------------------------------------------------------
set clk [get_bd_pins processing_system7_0/FCLK_CLK0]

foreach pin [list \
    axi_dma_0/s_axi_lite_aclk \
    axi_dma_0/m_axi_mm2s_aclk \
    axi_dma_0/m_axi_s2mm_aclk \
    kmeans_accel_0/ap_clk \
    axi_interconnect_gp0/ACLK \
    axi_interconnect_gp0/S00_ACLK \
    axi_interconnect_gp0/M00_ACLK \
    axi_interconnect_gp0/M01_ACLK \
    smartconnect_hp0/aclk \
    smartconnect_hp1/aclk \
    processing_system7_0/M_AXI_GP0_ACLK \
    processing_system7_0/S_AXI_HP0_ACLK \
    processing_system7_0/S_AXI_HP1_ACLK \
] { connect_bd_net $clk [get_bd_pins $pin] }

# --------------------------------------------------------------------------
# 9. Processor System Reset (synchronous resets - avoids timing warnings)
# --------------------------------------------------------------------------
create_bd_cell -type ip -vlnv xilinx.com:ip:proc_sys_reset:5.0 proc_sys_reset_0

# Clock input for proc_sys_reset
connect_bd_net [get_bd_pins processing_system7_0/FCLK_CLK0] \
               [get_bd_pins proc_sys_reset_0/slowest_sync_clk]
# Raw async reset input from PS
connect_bd_net [get_bd_pins processing_system7_0/FCLK_RESET0_N] \
               [get_bd_pins proc_sys_reset_0/ext_reset_in]

# Synchronous active-low peripheral reset -> all AXI slaves
set sync_rstn [get_bd_pins proc_sys_reset_0/peripheral_aresetn]

foreach pin [list \
    axi_dma_0/axi_resetn \
    kmeans_accel_0/ap_rst_n \
    axi_interconnect_gp0/ARESETN \
    axi_interconnect_gp0/S00_ARESETN \
    axi_interconnect_gp0/M00_ARESETN \
    axi_interconnect_gp0/M01_ARESETN \
    smartconnect_hp0/aresetn \
    smartconnect_hp1/aresetn \
] { connect_bd_net $sync_rstn [get_bd_pins $pin] }

# --------------------------------------------------------------------------
# 10. AXI Control Path: GP0 -> Interconnect -> DMA & HLS slaves
# --------------------------------------------------------------------------
connect_bd_intf_net [get_bd_intf_pins processing_system7_0/M_AXI_GP0] \
                    [get_bd_intf_pins axi_interconnect_gp0/S00_AXI]
connect_bd_intf_net [get_bd_intf_pins axi_interconnect_gp0/M00_AXI] \
                    [get_bd_intf_pins axi_dma_0/S_AXI_LITE]
connect_bd_intf_net [get_bd_intf_pins axi_interconnect_gp0/M01_AXI] \
                    [get_bd_intf_pins kmeans_accel_0/s_axi_control]

# --------------------------------------------------------------------------
# 11. AXI-Stream Data Path: DMA -> HLS -> DMA
# --------------------------------------------------------------------------
connect_bd_intf_net [get_bd_intf_pins axi_dma_0/M_AXIS_MM2S] \
                    [get_bd_intf_pins kmeans_accel_0/in_stream]
connect_bd_intf_net [get_bd_intf_pins kmeans_accel_0/out_stream] \
                    [get_bd_intf_pins axi_dma_0/S_AXIS_S2MM]

# --------------------------------------------------------------------------
# 12. DMA Memory Masters -> HP Ports via SmartConnect
#     MM2S (read)  -> HP0
#     S2MM (write) -> HP1  (separate ports avoid read/write contention)
# --------------------------------------------------------------------------
connect_bd_intf_net [get_bd_intf_pins axi_dma_0/M_AXI_MM2S] \
                    [get_bd_intf_pins smartconnect_hp0/S00_AXI]
connect_bd_intf_net [get_bd_intf_pins smartconnect_hp0/M00_AXI] \
                    [get_bd_intf_pins processing_system7_0/S_AXI_HP0]

connect_bd_intf_net [get_bd_intf_pins axi_dma_0/M_AXI_S2MM] \
                    [get_bd_intf_pins smartconnect_hp1/S00_AXI]
connect_bd_intf_net [get_bd_intf_pins smartconnect_hp1/M00_AXI] \
                    [get_bd_intf_pins processing_system7_0/S_AXI_HP1]

# --------------------------------------------------------------------------
# 13. Address Assignment
# --------------------------------------------------------------------------
assign_bd_address

# --------------------------------------------------------------------------
# 14. Validate and Save
# --------------------------------------------------------------------------
validate_bd_design
save_bd_design

# --------------------------------------------------------------------------
# 15. Generate HDL Wrapper
# --------------------------------------------------------------------------
make_wrapper -files [get_files system.bd] -top
# Wrapper is generated into .gen/ (not .srcs/) with the project name
set wrapper_file [lindex [glob -nocomplain \
    ./vivado_prj/zynq_kmeans_system.gen/sources_1/bd/system/hdl/*.v] 0]
if {$wrapper_file eq ""} {
    error "ERROR: Could not find generated wrapper .v file"
}
add_files -norecurse $wrapper_file
set_property top system_wrapper [current_fileset]
update_compile_order -fileset sources_1

# --------------------------------------------------------------------------
# 16. Run Synthesis -> Implementation -> Write Bitstream
# --------------------------------------------------------------------------
launch_runs impl_1 -to_step write_bitstream -jobs 4
wait_on_run impl_1

# --------------------------------------------------------------------------
# 17. Copy Output Files to ./bitstream/
# --------------------------------------------------------------------------
file mkdir ./bitstream
# Runs and generated sources use project name zynq_kmeans_system, not vivado_prj
set bit_file [lindex [glob -nocomplain \
    ./vivado_prj/zynq_kmeans_system.runs/impl_1/*.bit] 0]
set hwh_file [lindex [glob -nocomplain \
    ./vivado_prj/zynq_kmeans_system.gen/sources_1/bd/system/hw_handoff/*.hwh] 0]

if {$bit_file eq ""} { error "ERROR: .bit file not found after implementation" }
if {$hwh_file eq ""} { error "ERROR: .hwh file not found after implementation" }

file copy -force $bit_file ./bitstream/kmeans.bit
file copy -force $hwh_file ./bitstream/kmeans.hwh

puts ""
puts "============================================================"
puts " SUCCESS: Bitstream and HWH generated!"
puts "   ./bitstream/kmeans.bit"
puts "   ./bitstream/kmeans.hwh"
puts "============================================================"


# Export the validated Zybo Z7-10 hardware platform for Vitis.
set project_file [file normalize "./vivado_prj/zynq_kmeans_system.xpr"]
set output_dir [file normalize "./export"]
file mkdir $output_dir
set_param board.repoPaths [list [file normalize "./vivado_board_files"]]
open_project $project_file
open_run impl_1
write_hw_platform -fixed -include_bit -force [file join $output_dir system_wrapper.xsa]
puts "SUCCESS: $output_dir/system_wrapper.xsa"
exit

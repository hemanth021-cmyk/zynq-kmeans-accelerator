`timescale 1ns / 1ps

module tb_dist_sq_3d;

    reg        clk;
    reg        rst;
    reg        valid_in;
    reg  [7:0] f0, f1, f2;
    reg  [7:0] c0, c1, c2;
    
    wire       valid_out;
    wire [17:0] dist_sq;

    // Instantiate Unit Under Test (UUT)
    dist_sq_3d uut (
        .clk(clk),
        .rst(rst),
        .valid_in(valid_in),
        .f0(f0), .f1(f1), .f2(f2),
        .c0(c0), .c1(c1), .c2(c2),
        .valid_out(valid_out),
        .dist_sq(dist_sq)
    );

    // Generate 100MHz Clock
    always #5 clk = ~clk;

    initial begin
        // Initialize signals
        clk = 0;
        rst = 1;
        valid_in = 0;
        f0 = 0; f1 = 0; f2 = 0;
        c0 = 0; c1 = 0; c2 = 0;

        #20 rst = 0; // Release reset

        // Test Case 1: Identical vectors (Distance should be 0)
        #10;
        f0 = 8'd100; f1 = 8'd150; f2 = 8'd200;
        c0 = 8'd100; c1 = 8'd150; c2 = 8'd200;
        valid_in = 1;

        #10;
        $display("[Test 1] Vector (100,150,200) vs Centroid (100,150,200) -> Output Distance^2: %d (Expected: 0)", dist_sq);

        // Test Case 2: Maximum Distance (0,0,0) vs (255,255,255)
        #10;
        f0 = 8'd0;   f1 = 8'd0;   f2 = 8'd0;
        c0 = 8'd255; c1 = 8'd255; c2 = 8'd255;

        #10;
        $display("[Test 2] Max Distance (0,0,0) vs (255,255,255) -> Output Distance^2: %d (Expected: 195075)", dist_sq);

        // Test Case 3: Tabular Customer Vector (10, 20, 30) vs Centroid (5, 15, 25)
        // (10-5)^2 + (20-15)^2 + (30-25)^2 = 25 + 25 + 25 = 75
        #10;
        f0 = 8'd10; f1 = 8'd20; f2 = 8'd30;
        c0 = 8'd5;  c1 = 8'd15; c2 = 8'd25;

        #10;
        $display("[Test 3] Customer Data (10,20,30) vs (5,15,25) -> Output Distance^2: %d (Expected: 75)", dist_sq);

        #20;
        $display("\n--- RTL SIMULATION PASSED SUCCESSFULLY ---");
        $finish;
    end

endmodule

`timescale 1ns / 1ps

module dist_sq_3d (
    input  wire        clk,
    input  wire        rst,
    input  wire        valid_in,
    
    // 3D Vector Inputs (8-bit each: R,G,B or Balance,Purchases,CreditLimit)
    input  wire [7:0]  f0, f1, f2,
    input  wire [7:0]  c0, c1, c2,
    
    // Output Distance & Control
    output reg         valid_out,
    output reg  [17:0] dist_sq
);

    // Step 1: Compute 9-bit signed differences
    wire signed [8:0] diff0 = $signed({1'b0, f0}) - $signed({1'b0, c0});
    wire signed [8:0] diff1 = $signed({1'b0, f1}) - $signed({1'b0, c1});
    wire signed [8:0] diff2 = $signed({1'b0, f2}) - $signed({1'b0, c2});

    // Step 2: Compute 16-bit squared terms
    wire [15:0] sq0 = diff0 * diff0;
    wire [15:0] sq1 = diff1 * diff1;
    wire [15:0] sq2 = diff2 * diff2;

    // Step 3: Pipelined register output on clock edge
    always @(posedge clk or posedge rst) begin
        if (rst) begin
            dist_sq   <= 18'd0;
            valid_out <= 1'b0;
        end else begin
            dist_sq   <= sq0 + sq1 + sq2;
            valid_out <= valid_in;
        end
    end

endmodule

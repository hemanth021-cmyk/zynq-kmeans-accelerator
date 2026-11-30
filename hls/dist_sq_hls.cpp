#include <ap_int.h>
#include <hls_stream.h>
#include <ap_axi_sdata.h>

// Standard 32-bit AXI-Stream Data Type with TLAST signal
typedef ap_axiu<32,1,1,1> axis_t;

void kmeans_accel(
    hls::stream<axis_t> &in_stream,
    hls::stream<axis_t> &out_stream,
    int num_points,
    const unsigned char centroids_c0[16],
    const unsigned char centroids_c1[16],
    const unsigned char centroids_c2[16]
) {
    // AXI Interfaces for Vivado IP Packaging & PYNQ DMA
#pragma HLS INTERFACE axis port=in_stream
#pragma HLS INTERFACE axis port=out_stream
#pragma HLS INTERFACE s_axilite port=num_points bundle=control
#pragma HLS INTERFACE s_axilite port=centroids_c0 bundle=control
#pragma HLS INTERFACE s_axilite port=centroids_c1 bundle=control
#pragma HLS INTERFACE s_axilite port=centroids_c2 bundle=control
#pragma HLS INTERFACE s_axilite port=return bundle=control

    // Local copy of centroids for fast parallel evaluation
    unsigned char c0_local[16];
    unsigned char c1_local[16];
    unsigned char c2_local[16];
#pragma HLS ARRAY_PARTITION variable=c0_local complete
#pragma HLS ARRAY_PARTITION variable=c1_local complete
#pragma HLS ARRAY_PARTITION variable=c2_local complete

    for (int k = 0; k < 16; k++) {
#pragma HLS UNROLL
        c0_local[k] = centroids_c0[k];
        c1_local[k] = centroids_c1[k];
        c2_local[k] = centroids_c2[k];
    }

    // Stream processing loop: 1 point per clock cycle (II = 1)
    for (int i = 0; i < num_points; i++) {
#pragma HLS PIPELINE II=1
        axis_t val_in = in_stream.read();
        
        // Unpack 8-bit channels: [f0, f1, f2]
        ap_uint<32> raw_data = val_in.data;
        ap_uint<8> f0 = raw_data(7, 0);
        ap_uint<8> f1 = raw_data(15, 8);
        ap_uint<8> f2 = raw_data(23, 16);

        ap_uint<4> min_idx = 0;
        ap_uint<32> min_dist = 0xFFFFFFFF;

        // Parallel Distance Evaluator across all 16 Centroids
        for (int c = 0; c < 16; c++) {
#pragma HLS UNROLL
            int diff0 = (int)f0 - (int)c0_local[c];
            int diff1 = (int)f1 - (int)c1_local[c];
            int diff2 = (int)f2 - (int)c2_local[c];
            ap_uint<32> dist = (diff0 * diff0) + (diff1 * diff1) + (diff2 * diff2);

            if (dist < min_dist) {
                min_dist = dist;
                min_idx = c;
            }
        }

        // Pack result into AXI-Stream output
        axis_t val_out;
        val_out.data = min_idx;
        val_out.keep = val_in.keep;
        val_out.strb = val_in.strb;
        val_out.user = val_in.user;
        val_out.last = (i == num_points - 1) ? 1 : 0; // Assert TLAST on final point
        val_out.id   = val_in.id;
        val_out.dest = val_in.dest;
        
        out_stream.write(val_out);
    }
}


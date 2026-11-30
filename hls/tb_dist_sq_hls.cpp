#include <iostream>
#include <ap_int.h>
#include <hls_stream.h>
#include <ap_axi_sdata.h>

typedef ap_axiu<32,1,1,1> axis_t;

void kmeans_accel(
    hls::stream<axis_t> &in_stream,
    hls::stream<axis_t> &out_stream,
    int num_points,
    const unsigned char centroids_c0[16],
    const unsigned char centroids_c1[16],
    const unsigned char centroids_c2[16]
);

int main() {
    hls::stream<axis_t> in_stream;
    hls::stream<axis_t> out_stream;

    unsigned char c0[16] = {0,  100, 255};
    unsigned char c1[16] = {0,  100, 255};
    unsigned char c2[16] = {0,  100, 255};

    // Push 1 test data point: (10, 10, 10) -> Should match centroid 0 (0,0,0)
    axis_t in_word;
    in_word.data = (10) | (10 << 8) | (10 << 16);
    in_word.keep = -1;
    in_word.last = 1;
    in_stream.write(in_word);

    kmeans_accel(in_stream, out_stream, 1, c0, c1, c2);

    axis_t out_word = out_stream.read();
    std::cout << "Input Point (10,10,10) Assigned Cluster Index: " << out_word.data.to_uint() << " (Expected: 0)" << std::endl;

    if (out_word.data.to_uint() == 0) {
        std::cout << "\n--- HLS C++ TESTBENCH PASSED ---" << std::endl;
        return 0;
    } else {
        std::cout << "\n--- HLS C++ TESTBENCH FAILED ---" << std::endl;
        return 1;
    }
}

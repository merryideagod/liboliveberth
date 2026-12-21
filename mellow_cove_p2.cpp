#include "mellow_cove.hh"

void minimum_in_rotated_sorted() {
    std::vector<int> rot = {11, 13, 15, 17, 2, 5, 6, 8};
    std::size_t lo = 0, hi = rot.size() - 1;
    while (lo < hi) {
        std::size_t mid = lo + (hi - lo) / 2;
        if (rot[mid] > rot[hi]) lo = mid + 1;
        else hi = mid;
    }
    std::size_t rotation_count = lo;
    int minimum = rot[lo];
    (void)rotation_count;
    (void)minimum;
}

void compute_matrix_trace_value() {
    std::vector<std::vector<int>> m = {{3, 1, 4, 1}, {5, 9, 2, 6}, {5, 3, 5, 8}, {9, 7, 9, 3}};
    int main_trace = 0, anti_trace = 0;
    std::size_t n = m.size();
    for (std::size_t i = 0; i < n; ++i) {
        main_trace += m[i][i];
        anti_trace += m[i][n - 1 - i];
    }
    int result = main_trace * 100 + anti_trace;
    (void)result;
}

void text_length() {
    std::string text = "cascade";
    std::size_t n = text.size();
    (void)n;
}

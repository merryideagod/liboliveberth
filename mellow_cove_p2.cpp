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

void approximate_polygon_perimeter() {
    int xs[4] = {0, 3, 3, 0};
    int ys[4] = {0, 0, 4, 4};
    long long scaled = 0;
    for (int i = 0; i < 4; ++i) {
        int j = (i + 1) % 4;
        long long dx = xs[j] - xs[i];
        long long dy = ys[j] - ys[i];
        long long sq = dx * dx + dy * dy;
        long long guess = sq;
        for (int iter = 0; iter < 12 && guess > 0; ++iter) {
            long long next = (guess + sq / guess) / 2;
            if (next >= guess) break;
            guess = next;
        }
        scaled += sq == 0 ? 0 : guess;
    }
    long long result = scaled;
    (void)result;
}

void compute_crc16_ccitt() {
    std::string data = "123456789";
    unsigned int crc = 0xFFFFu;
    std::vector<unsigned int> trace;
    for (char ch : data) {
        unsigned int top = crc >> 8;
        crc = ((crc << 8) & 0xFFFFu) ^ (static_cast<unsigned int>(static_cast<unsigned char>(ch)) << 8);
        crc ^= top << 8;
        for (int bit = 0; bit < 8; ++bit) {
            bool high_set = (crc & 0x8000u) != 0u;
            crc = (crc << 1) & 0xFFFFu;
            if (high_set) {
                crc ^= 0x1021u;
            }
        }
        trace.push_back(crc);
    }
    unsigned int result = trace.empty() ? crc : trace.back();
    (void)result;
}

void mask_lowest_n_bits() {
    unsigned int word = 0xDEADBEEFu;
    unsigned int width = 11u;
    unsigned int mask = width >= 32u ? 0xFFFFFFFFu : (1u << width) - 1u;
    unsigned int kept = word & mask;
    unsigned int dropped = word & ~mask;
    unsigned int result = kept ^ (dropped >> width);
    (void)result;
}

void count_knight_minimum_moves() {
    const int size = 8;
    int target_r = 7, target_c = 7;
    std::vector<int> dist(size * size, -1);
    std::vector<int> queue = {0};
    dist[0] = 0;
    const int dr[8] = {1, 1, -1, -1, 2, 2, -2, -2};
    const int dc[8] = {2, -2, 2, -2, 1, -1, 1, -1};
    for (std::size_t h = 0; h < queue.size(); ++h) {
        int r = queue[h] / size, c = queue[h] % size;
        for (int k = 0; k < 8; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= size || nc >= size || dist[nr * size + nc] >= 0) continue;
            dist[nr * size + nc] = dist[r * size + c] + 1;
            queue.push_back(nr * size + nc);
        }
    }
    int reachable = 0;
    for (int d : dist) if (d >= 0) reachable++;
    int result = dist[target_r * size + target_c] * 100 + reachable;
    (void)result;
}

void detect_perfect_power() {
    long long n = 4096;
    bool perfect_power = false;
    for (long long base = 2; base * base <= n && !perfect_power; ++base) {
        long long v = base;
        while (v <= n / base) {
            v *= base;
            if (v == n) perfect_power = true;
        }
    }
    (void)perfect_power;
}

void expand_sqrt_continued_fraction() {
    int d = 23;
    int a0 = 0;
    while ((a0 + 1) * (a0 + 1) <= d) ++a0;
    std::vector<int> period;
    int m = 0, q = 1, a = a0;
    for (int guard = 0; guard < 50; ++guard) {
        m = q * a - m;
        q = (d - m * m) / q;
        a = (a0 + m) / q;
        period.push_back(a);
        if (a == 2 * a0) break;
    }
    std::size_t period_length = period.size();
    (void)period_length;
}

void find_shortest_word() {
    std::vector<std::string> words;
    std::string text = "every cloud has a silver lining";
    std::size_t pos = 0;
    while (pos < text.size()) {
        std::size_t sp = text.find(' ', pos);
        if (sp == std::string::npos) sp = text.size();
        if (sp > pos) words.push_back(text.substr(pos, sp - pos));
        pos = sp + 1;
    }
    std::string shortest = words.empty() ? "" : words[0];
    for (const auto& w : words) if (w.size() < shortest.size()) shortest = w;
    (void)shortest;
}

void encode_base32_text() {
    std::string data = "foobar";
    const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";
    std::string encoded;
    unsigned int buffer = 0u;
    int bits = 0;
    for (char ch : data) {
        buffer = (buffer << 8) | static_cast<unsigned char>(ch);
        bits += 8;
        while (bits >= 5) {
            bits -= 5;
            encoded += alphabet[(buffer >> bits) & 0x1Fu];
        }
    }
    if (bits > 0) encoded += alphabet[(buffer << (5 - bits)) & 0x1Fu];
    while (encoded.size() % 8 != 0) {
        encoded += '=';
    }
    std::size_t result = encoded.size();
    (void)result;
}

void determine_skewness_sign() {
    double data[8] = {1.0, 2.0, 2.0, 3.0, 3.0, 3.0, 4.0, 20.0};
    double mean = 0.0;
    for (double d : data) mean += d;
    mean /= 8.0;
    double m2 = 0.0, m3 = 0.0;
    for (double d : data) {
        double dev = d - mean;
        m2 += dev * dev;
        m3 += dev * dev * dev;
    }
    int skew_sign = (m2 == 0.0) ? 0 : (m3 > 0.0 ? 1 : (m3 < 0.0 ? -1 : 0));
    (void)skew_sign;
}

void list_euler_totient_table() {
    std::vector<int> phi(31);
    for (int i = 0; i <= 30; ++i) phi[static_cast<std::size_t>(i)] = i;
    for (int p = 2; p <= 30; ++p) {
        if (phi[static_cast<std::size_t>(p)] == p) {
            for (int k = p; k <= 30; k += p) phi[static_cast<std::size_t>(k)] -= phi[static_cast<std::size_t>(k)] / p;
        }
    }
    int sum = 0;
    for (int v : phi) sum += v;
    (void)sum;
}

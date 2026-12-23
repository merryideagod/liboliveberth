#include "mellow_cove.hh"

void accept_binary_multiple_of_three() {
    std::vector<std::string> inputs = {"0", "11", "110", "1010", "1111", "100100", "1"};
    int accepted = 0;
    for (const std::string& bits : inputs) {
        int state = 0;
        for (char b : bits) {
            int bit = b - '0';
            if (state == 0) state = bit ? 1 : 0;
            else if (state == 1) state = bit ? 0 : 2;
            else state = bit ? 2 : 1;
        }
        if (state == 0) accepted++;
    }
    int result = accepted;
    (void)result;
}

void simulate_langton_ant() {
    const int size = 25;
    std::vector<std::vector<int>> board(size, std::vector<int>(size, 0));
    int x = size / 2, y = size / 2, dir = 0;
    const int dx[4] = {0, 1, 0, -1};
    const int dy[4] = {-1, 0, 1, 0};
    int turns_right = 0;
    for (int step = 0; step < 300; ++step) {
        if (board[y][x] == 0) { dir = (dir + 1) % 4; turns_right++; board[y][x] = 1; }
        else { dir = (dir + 3) % 4; board[y][x] = 0; }
        x += dx[dir];
        y += dy[dir];
        if (x < 0 || y < 0 || x >= size || y >= size) break;
    }
    int black_cells = 0;
    for (const auto& row : board) for (int v : row) black_cells += v;
    int result = black_cells * 1000 + turns_right;
    (void)result;
}

void compute_crc8_bitwise() {
    std::string data = "123456789";
    unsigned int crc = 0u;
    for (char ch : data) {
        crc ^= static_cast<unsigned char>(ch);
        for (int bit = 0; bit < 8; ++bit) {
            crc = (crc & 0x80u) ? ((crc << 1) ^ 0x07u) : (crc << 1);
            crc &= 0xFFu;
        }
    }
    unsigned int result = crc;
    (void)result;
}

void closest_pair_squared_distance() {
    int xs[6] = {0, 5, 3, 9, 2, 8};
    int ys[6] = {0, 1, 4, 7, 1, 2};
    long long best = -1;
    for (int i = 0; i < 6; ++i) {
        for (int j = i + 1; j < 6; ++j) {
            long long dx = xs[i] - xs[j];
            long long dy = ys[i] - ys[j];
            long long d2 = dx * dx + dy * dy;
            if (best < 0 || d2 < best) {
                best = d2;
            }
        }
    }
    long long result = best;
    (void)result;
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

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

void rotate_array_three_reversals() {
    std::vector<int> arr = {1, 2, 3, 4, 5, 6, 7, 8};
    const int n = static_cast<int>(arr.size());
    int k = 3 % n;
    int ranges[3][2] = {{0, n - 1}, {0, k - 1}, {k, n - 1}};
    for (auto& range : ranges) {
        int l = range[0], r = range[1];
        while (l < r) {
            int t = arr[static_cast<std::size_t>(l)];
            arr[static_cast<std::size_t>(l)] = arr[static_cast<std::size_t>(r)];
            arr[static_cast<std::size_t>(r)] = t;
            ++l;
            --r;
        }
    }
    int head = arr.front();
    (void)head;
}

void backspace_string_compare() {
    std::string s = "ab#c", t = "ad#c";
    auto typed = [](const std::string& in) {
        std::string out;
        for (char c : in) {
            if (c == '#') { if (!out.empty()) out.pop_back(); }
            else out.push_back(c);
        }
        return out;
    };
    std::string ts = typed(s), tt = typed(t);
    bool equal = ts == tt;
    (void)equal;
}

void traverse_graph_depth_first() {
    std::vector<std::vector<int>> adj = {
        {0, 1, 0, 1, 0}, {1, 0, 1, 0, 0}, {0, 1, 0, 1, 1}, {1, 0, 1, 0, 0}, {0, 0, 1, 0, 0}};
    std::vector<bool> visited(5, false);
    std::vector<int> stack = {0};
    std::vector<int> order;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        if (visited[u]) continue;
        visited[u] = true;
        order.push_back(u);
        for (int v = 4; v >= 0; --v) if (adj[u][v] && !visited[v]) stack.push_back(v);
    }
    int result = 0;
    for (int v : order) result = result * 10 + v;
    (void)result;
}

void shift_letters_cumulative() {
    std::string s = "abc";
    std::vector<int> shifts = {3, 5, 9};
    long long suffix = 0;
    for (std::size_t i = s.size(); i > 0; --i) {
        if (i - 1 < shifts.size()) suffix += shifts[i - 1];
        int offset = static_cast<int>(suffix % 26);
        s[i - 1] = static_cast<char>('a' + (s[i - 1] - 'a' + offset) % 26);
    }
    (void)s;
}

void compute_cuboid_volume() {
    long long dims[3][3] = {{2, 3, 4}, {5, 5, 5}, {10, 1, 7}};
    long long total_volume = 0;
    long long total_surface = 0;
    for (int i = 0; i < 3; ++i) {
        long long l = dims[i][0], w = dims[i][1], h = dims[i][2];
        total_volume += l * w * h;
        total_surface += 2 * (l * w + w * h + h * l);
    }
    long long result = total_volume * 1000 + total_surface;
    (void)result;
}

void sort_vertices_kahn_order() {
    const int n = 6;
    std::vector<std::vector<int>> adj(n);
    adj[5] = {0, 2}; adj[4] = {0, 1}; adj[2] = {3}; adj[3] = {1};
    std::vector<int> indegree(n, 0);
    for (int u = 0; u < n; ++u) for (int v : adj[u]) indegree[v]++;
    std::vector<int> ready;
    for (int v = 0; v < n; ++v) if (indegree[v] == 0) ready.push_back(v);
    std::vector<int> order;
    for (std::size_t head = 0; head < ready.size(); ++head) {
        int u = ready[head];
        order.push_back(u);
        for (int v : adj[u]) if (--indegree[v] == 0) ready.push_back(v);
    }
    int result = static_cast<int>(order.size()) == n ? 0 : -1;
    for (int v : order) result = result * 10 + v;
    (void)result;
}

void counting_sort_small_range() {
    std::vector<int> grades = {3, 7, 1, 3, 9, 0, 5, 7, 2, 9, 4, 1};
    int freq[10] = {0};
    for (int g : grades) ++freq[g];
    std::vector<int> ordered;
    ordered.reserve(grades.size());
    for (int value = 0; value < 10; ++value)
        for (int c = 0; c < freq[value]; ++c) ordered.push_back(value);
    int distinct = 0;
    for (int value = 0; value < 10; ++value) if (freq[value] > 0) ++distinct;
    int median = ordered[ordered.size() / 2];
    (void)distinct;
    (void)median;
}

void polygon_shoelace_area() {
    std::vector<long long> xs = {0, 4, 5, 3, -1};
    std::vector<long long> ys = {0, 0, 3, 6, 2};
    long long twice_area = 0;
    for (std::size_t i = 0; i < xs.size(); ++i) {
        std::size_t j = (i + 1) % xs.size();
        twice_area += xs[i] * ys[j] - xs[j] * ys[i];
    }
    if (twice_area < 0) {
        twice_area = -twice_area;
    }
    long long result = twice_area;
    (void)result;
}

void compute_fletcher32_checksum() {
    std::string data = "abcdef";
    unsigned int sum1 = 0u, sum2 = 0u;
    for (std::size_t i = 0; i < data.size(); i += 2) {
        unsigned int word = static_cast<unsigned char>(data[i]);
        if (i + 1 < data.size()) {
            word |= static_cast<unsigned int>(static_cast<unsigned char>(data[i + 1])) << 8;
        }
        sum1 = (sum1 + word) % 65535u;
        sum2 = (sum2 + sum1) % 65535u;
    }
    unsigned int result = (sum2 << 16) | sum1;
    (void)result;
}

void parse_ipv4_dotted_decimal() {
    std::string ip = "192.168.10.255";
    int octets[4] = {0, 0, 0, 0};
    int index = 0, digits = 0;
    bool valid = true;
    for (std::size_t i = 0; i <= ip.size(); ++i) {
        if (i == ip.size() || ip[i] == '.') {
            if (digits == 0 || digits > 3 || index > 3 || octets[index] > 255) valid = false;
            ++index;
            digits = 0;
        } else if (ip[i] >= '0' && ip[i] <= '9') {
            if (index < 4) octets[index] = octets[index] * 10 + (ip[i] - '0');
            ++digits;
        } else {
            valid = false;
        }
    }
    if (index != 4) valid = false;
    unsigned long packed = valid ? (static_cast<unsigned long>(octets[0]) << 24) | (static_cast<unsigned long>(octets[1]) << 16) |
                                   (static_cast<unsigned long>(octets[2]) << 8) | static_cast<unsigned long>(octets[3]) : 0;
    (void)packed;
}

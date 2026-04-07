// Copyright (c) 2024 ACM Class, SJTU

#ifndef SRC_HPP
#define SRC_HPP

namespace sjtu {

class BuddyAllocator {
private:
    int ram_size;
    int min_block_size;
    int N;
    int* max_free;
    int* lazy;
    int* node_size;

    void build(int u, int l, int r) {
        node_size[u] = (r - l + 1) * min_block_size;
        max_free[u] = node_size[u];
        lazy[u] = 0;
        if (l == r) return;
        int mid = l + (r - l) / 2;
        build(2 * u, l, mid);
        build(2 * u + 1, mid + 1, r);
    }

    void push_down(int u) {
        if (lazy[u] == 1) {
            lazy[2 * u] = 1;
            max_free[2 * u] = node_size[2 * u];
            lazy[2 * u + 1] = 1;
            max_free[2 * u + 1] = node_size[2 * u + 1];
            lazy[u] = 0;
        } else if (lazy[u] == -1) {
            lazy[2 * u] = -1;
            max_free[2 * u] = 0;
            lazy[2 * u + 1] = -1;
            max_free[2 * u + 1] = 0;
            lazy[u] = 0;
        }
    }

    void push_up(int u) {
        if (max_free[2 * u] == node_size[2 * u] && max_free[2 * u + 1] == node_size[2 * u + 1]) {
            max_free[u] = node_size[u];
        } else {
            max_free[u] = max_free[2 * u] > max_free[2 * u + 1] ? max_free[2 * u] : max_free[2 * u + 1];
        }
    }

public:
    BuddyAllocator(int ram_size, int min_block_size) 
        : ram_size(ram_size), min_block_size(min_block_size) {
        N = ram_size / min_block_size;
        // N is a power of 2. The segment tree needs 2*N nodes.
        // We allocate 2*N to be safe.
        max_free = new int[2 * N];
        lazy = new int[2 * N];
        node_size = new int[2 * N];
        build(1, 0, N - 1);
    }

    ~BuddyAllocator() {
        delete[] max_free;
        delete[] lazy;
        delete[] node_size;
    }

    int malloc(int size) {
        if (size > ram_size) return -1;
        if (max_free[1] < size) return -1;
        int u = 1;
        while (node_size[u] > size) {
            push_down(u);
            if (max_free[2 * u] >= size) {
                u = 2 * u;
            } else {
                u = 2 * u + 1;
            }
        }
        max_free[u] = 0;
        lazy[u] = -1;
        
        int p = u / 2;
        while (p > 0) {
            push_up(p);
            p /= 2;
        }
        
        return u * node_size[u] - ram_size;
    }

    int malloc_at(int addr, int size) {
        if (size > ram_size) return -1;
        int u = (addr + ram_size) / size;
        
        int depth = 0;
        int ancestors[35];
        int temp = u;
        while (temp > 0) {
            ancestors[depth++] = temp;
            temp /= 2;
        }
        
        for (int i = depth - 1; i >= 1; --i) {
            push_down(ancestors[i]);
        }
        
        if (max_free[u] < size) {
            return -1;
        }
        
        max_free[u] = 0;
        lazy[u] = -1;
        
        for (int i = 1; i < depth; ++i) {
            push_up(ancestors[i]);
        }
        
        return addr;
    }

    void free_at(int addr, int size) {
        int u = (addr + ram_size) / size;
        
        int depth = 0;
        int ancestors[35];
        int temp = u;
        while (temp > 0) {
            ancestors[depth++] = temp;
            temp /= 2;
        }
        
        for (int i = depth - 1; i >= 1; --i) {
            push_down(ancestors[i]);
        }
        
        max_free[u] = size;
        lazy[u] = 1;
        
        for (int i = 1; i < depth; ++i) {
            push_up(ancestors[i]);
        }
    }
};

} // namespace sjtu

#endif // SRC_HPP
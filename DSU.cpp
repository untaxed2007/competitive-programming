struct DSU {
    vector<int> parent, sz;
    int components;

    DSU(int n) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(parent.begin(), parent.end(), 0); // parent[i] = i
        components = n;
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]); // Path compression
    }

    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY) return false; // Already in the same component

        // Union by size: attach smaller tree under larger tree
        if (sz[rootX] < sz[rootY]) swap(rootX, rootY);
        parent[rootY] = rootX;
        sz[rootX] += sz[rootY];
        components--;
        return true;
    }

    bool same(int x, int y) {
        return find(x) == find(y);
    }

    int getSize(int x) {
        return sz[find(x)];
    }
};

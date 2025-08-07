#include <vector>
#include <functional>
#include <stdexcept>

template<typename T, typename MergeOp>
class SegmentTree {
public:
    SegmentTree(const std::vector<T>& data, MergeOp op, T defaultVal)
      : n(data.size()), merge(op), defaultValue(defaultVal)
    {
        tree.resize(4*n);
        build(1, 0, n-1, data);
    }

    // Query on [l..r]
    T query(int l, int r) const {
        if (l<0||r>=n||l>r) throw std::out_of_range("Invalid query range");
        return queryRec(1, 0, n-1, l, r);
    }

    // Point update: set data[idx] = value
    void update(int idx, T value) {
        updateRec(1, 0, n-1, idx, value);
    }

private:
    int n;
    std::vector<T> tree;
    MergeOp merge;
    T defaultValue;

    void build(int node, int l, int r, const std::vector<T>& data) {
        if (l == r) {
            tree[node] = data[l];
        } else {
            int mid = (l+r)/2;
            build(2*node, l, mid, data);
            build(2*node+1, mid+1, r, data);
            tree[node] = merge(tree[2*node], tree[2*node+1]);
        }
    }

    T queryRec(int node, int l, int r, int ql, int qr) const {
        if (qr < l || ql > r) return defaultValue;
        if (ql <= l && r <= qr) return tree[node];
        int mid = (l+r)/2;
        T left  = queryRec(2*node, l, mid, ql, qr);
        T right = queryRec(2*node+1, mid+1, r, ql, qr);
        return merge(left, right);
    }

    void updateRec(int node, int l, int r, int idx, T value) {
        if (l == r) {
            tree[node] = value;
        } else {
            int mid = (l+r)/2;
            if (idx <= mid) updateRec(2*node, l, mid, idx, value);
            else           updateRec(2*node+1, mid+1, r, idx, value);
            tree[node] = merge(tree[2*node], tree[2*node+1]);
        }
    }
};

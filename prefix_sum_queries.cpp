#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long mxPrefix;
    long long sum;

    Node(long long a = 0, long long b = 0) {
        sum = a;
        mxPrefix = b;
    }
};

long long n;
// creating seg tree on node.
vector<Node*> seg;

Node* merge(Node* a, Node* b) {
    long long totalSum = a->sum + b->sum;
    // crux of the problem
    long long nPrefix = max(a->mxPrefix, a->sum + b->mxPrefix);
    return new Node(totalSum, nPrefix);
}

Node* query(long long idx, long long start, long long end, long long ql, long long qr) {
    if (qr < start || end < ql) return new Node(0, 0);  // neutral
    if (ql <= start && end <= qr) return seg[idx];
    long long mid = (start + end) / 2;
    Node* l = query(2 * idx, start, mid, ql, qr);
    Node* r = query(2 * idx + 1, mid + 1, end, ql, qr);
    return merge(l, r);
}

void build(long long idx, long long start, long long end, vector<long long>& nums) {
    if (start == end) {
        seg[idx] = new Node(nums[start], max(0LL, nums[start]));
        return;
    }
    long long mid = (start + end) / 2;
    build(2 * idx, start, mid, nums);
    build(2 * idx + 1, mid + 1, end, nums);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

void update(long long idx, long long start, long long end, long long pos, long long val) {
    if (start == end) {
        seg[idx] = new Node(val, max(0LL, val));
        return;
    }
    long long mid = (start + end) / 2;
    if (pos <= mid) update(2 * idx, start, mid, pos, val);
    else update(2 * idx + 1, mid + 1, end, pos, val);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long q;
    cin >> n >> q;

    vector<long long> arr(n);
    for (long long i = 0; i < n; i++) cin >> arr[i];

    seg.assign(4 * n, nullptr);
    build(1, 0, n - 1, arr);

    for (long long i = 0; i < q; i++) {
        long long a, b, c;
        cin >> a >> b >> c;
        if (a == 2) {
            cout << query(1, 0, n - 1, b - 1, c - 1)->mxPrefix << "\n";
        } else {
            update(1, 0, n - 1, b - 1, c);
        }
    }

    return 0;
}

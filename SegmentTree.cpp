struct Node {
	int sum;
	int prf;
	int suf;
	int mx;
	
	Node():sum(0), prf(0), suf(0), mx(0) {}
	
	Node(int val) {
		sum=val;
		prf=suf=mx=max(val, 0ll);
	}
};

Node operator+(const Node &l, const Node &r) {
	Node ans;
	ans.sum=l.sum+r.sum;
	ans.prf=max(l.prf, l.sum+r.prf);
	ans.suf=max(r.suf, r.sum+l.suf);
	ans.mx=max({l.mx, r.mx, l.suf+r.prf});
	return ans;
}

class SegmentTree {
private:
	int sz;
	vector<Node> seg;
	vector<Node> lazy;
public:
	SegmentTree(int sz, vector<int> &a){
		this->sz = sz;
		seg.assign(sz*4, Node());
		lazy.assign(sz*4, Node(-1));
		build(0, 0, sz-1, a);
	}
	
	void build(int lv, int l, int r, vector<int> &a) {
		if (l == r) {
			seg[lv]=Node(a[l]);
			return;
		}
		
		int mid = (l + r) / 2;
		build(2*lv+1, l, mid, a);
		build(2*lv+2, mid+1, r, a);
		
		seg[lv] = seg[2*lv+1] + seg[2*lv+2];
	}
	
	void propagate(int lv, int l, int r){
		if (~lazy[lv].sum) {
			seg[lv]=lazy[lv].sum*(r+1-l);
			if (l != r) lazy[lv*2+1]=lazy[lv*2+2]=Node(lazy[lv].sum);
			lazy[lv].sum=-1;
		}
	}
	
	Node query(int l, int r) {
		return query(l, r, 0, 0, sz-1);
	}
	Node query(int ql, int qr, int lv, int l, int r) {
		propagate(lv, l, r);
		if (l > qr || r < ql) return Node();
		if (l >= ql && r <= qr) return seg[lv];
		
		int mid = (l + r) / 2;
		return query(ql, qr, 2*lv+1, l, mid) + query(ql, qr, 2*lv+2, mid+1, r);
	}
	
	void update(int l, int r, int val) {
		update(l, r, 0, 0, sz-1, val);
	}
	void update(int ql, int qr, int lv, int l, int r, int val) {
		propagate(lv, l, r);
		if (l > qr || r < ql) return;
		if (l >= ql && r <= qr) {
			lazy[lv]=val;
			propagate(lv, l, r);
			return;
		}
		
		int mid = (l + r) / 2;
		update(ql, qr, lv*2+1, l, mid, val);
		update(ql, qr, lv*2+2, mid+1, r, val);
		
		seg[lv] = seg[2*lv+1] + seg[2*lv+2];
	}
};


struct Node {
	int mx;
	Node():mx(0) {}
	Node(int mx):mx(mx) {}
};

Node operator+(const Node &l, const Node &r) {
	return Node(max(l.mx, r.mx));
}

class SegmentTree {
private:
	int sz;
	vector<Node> seg;
public:
	SegmentTree(int sz){
		this->sz = sz;
		seg.assign(sz*4, Node());
		build(0, 0, sz-1);
	}
	
	void build(int lv, int l, int r) {
		if (l == r) {
			seg[lv]=Node(a[l]);
			return;
		}
		
		int mid = (l + r) / 2;
		build(2*lv+1, l, mid);
		build(2*lv+2, mid+1, r);
		
		seg[lv] = seg[2*lv+1] + seg[2*lv+2];
	}
	
	
	Node query(int l, int r) {
		return query(l, r, 0, 0, sz-1);
	}
	Node query(int ql, int qr, int lv, int l, int r) {
		if (l > qr || r < ql) return Node();
		if (l >= ql && r <= qr) return seg[lv];
		
		int mid = (l + r) / 2;
		return query(ql, qr, 2*lv+1, l, mid) + query(ql, qr, 2*lv+2, mid+1, r);
	}
};
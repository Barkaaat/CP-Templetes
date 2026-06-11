struct Node {
      int val;
      Node(): val(-1e9){}
      Node(int val): val(val){}
};

Node operator+(Node &l, Node &r) {
      return Node(max(l.val, r.val));
}

class SparseTable {
private:
      vector<vector<Node>> st;
      vector<int> lg;
public:
      SparseTable(vector<int> &a) {
            int sz=a.size();
            st.assign(25, vector<Node>(sz+9));
            lg.assign(sz+9, 0);
            lg[0]=-2;
            
            for (int i=0; i<sz; i++) st[0][i]=Node(a[i]), lg[i]=lg[(i>>1)]+1;
            lg[sz+1]=lg[sz+1>>1]+1;
            for (int i=1; i<22; i++) {
                  for (int j=0; j+(1<<i)<=sz; j++) {
                        st[i][j]=st[i-1][j]+st[i-1][j+(1<<(i-1))];
                  }
            }
      }
      
      Node query1(int l, int r) {
            Node ans;
            int len=r+1-l;
            for (int i=22; ~i; i--) {
                  if ((len>>i) & 1) {
                        ans=ans+st[i][l];
                        l+=(1<<i);
                  }
            }
            return ans;
      }
      
//    for MIN or MAX
      Node query2(int l, int r) {
            int i=lg[r+1-l];
            return Node(st[i][l]+st[i][r-(1<<i)+1]);
      }
};
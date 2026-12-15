class Solution {
public:
    int n, K;
    vector<array<array<int,5>,5>> M;
    vector<int> total;

    void pull(int node){
        int l=2*node, r=2*node+1;
        total[node] = (total[l]*total[r])%K;
        for(int r_=0;r_<K;r_++){
            int r2 = (r_*total[l])%K;
            for(int x=0;x<K;x++){
                M[node][r_][x] = M[l][r_][x] + M[r][r2][x];
            }
        }
    }

    void setLeaf(int node, int val){
        int t = val % K;
        total[node] = t;
        for(int r=0;r<K;r++){
            for(int x=0;x<K;x++){
                M[node][r][x] = ((r*t)%K==x) ? 1 : 0;
            }
        }
    }

    void build(int node,int l,int r, vector<int>& nums){
        if(l==r){ setLeaf(node, nums[l]); return; }
        int mid=(l+r)/2;
        build(2*node,l,mid,nums);
        build(2*node+1,mid+1,r,nums);
        pull(node);
    }

    void update(int node,int l,int r,int idx,int val){
        if(l==r){ setLeaf(node,val); return; }
        int mid=(l+r)/2;
        if(idx<=mid) update(2*node,l,mid,idx,val);
        else update(2*node+1,mid+1,r,idx,val);
        pull(node);
    }

    int curR;
    array<int,5> ans;

    void query(int node,int l,int r,int ql,int qr){
        if(r<ql||l>qr) return;
        if(ql<=l && r<=qr){
            for(int x=0;x<K;x++) ans[x]+=M[node][curR][x];
            curR = (curR*total[node])%K;
            return;
        }
        int mid=(l+r)/2;
        query(2*node,l,mid,ql,qr);
        query(2*node+1,mid+1,r,ql,qr);
    }

    vector<int> resultArray(vector<int>& nums, int k, vector<vector<int>>& queries) {
        n = nums.size(); K = k;
        M.assign(4*n, {});
        total.assign(4*n,0);
        build(1,0,n-1,nums);
        vector<int> res;
        for(auto& q: queries){
            int idx=q[0], val=q[1], start=q[2], x=q[3];
            nums[idx]=val;
            update(1,0,n-1,idx,val);
            curR = 1 % K;
            ans.fill(0);
            query(1,0,n-1,start,n-1);
            res.push_back(ans[x]);
        }
        return res;
    }
};
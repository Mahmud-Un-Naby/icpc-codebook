#include <bits/stdc++.h>
#include "../AhoCorasick.cpp"
#include "../BinaryLift.cpp"
#include "../CRT.cpp"
#include "../Centroid-Decomposition.cpp"
#include "../Combinations.cpp"
#include "../CustomHash.cpp"
#include "../DSU.cpp"
#include "../DigitDP.cpp"
#include "../Dinic.cpp"
#include "../DivideConquerDP.cpp"
#include "../Fenwick.cpp"
#include "../Fraction.cpp"
#include "../Geometry.cpp"
#include "../Hungarian.cpp"
#include "../KMP.cpp"
#include "../Kosaraju.cpp"
#include "../LiChao.cpp"
#include "../LowLink.cpp"
#include "../Manacher.cpp"
#include "../MatrixChain.cpp"
#include "../MergeSortTree.cpp"
#include "../MillerRabin.cpp"
#include "../Mint.cpp"
#include "../NTT.cpp"
#include "../PollardRho.cpp"
#include "../Reroot.cpp"
#include "../RollingHash.cpp"
#include "../SegTree.cpp"
namespace SegTreeChmax {
#include "../SegTreeChmax.cpp"
}
namespace SegTreeLazy {
#include "../SegTreeLazy.cpp"
}
namespace SegTreeRecursive {
#include "../SegTreeRecursive.cpp"
}
#include "../ShortestPaths.cpp"
#include "../Sieve.cpp"
#include "../SparseTable.cpp"
#include "../SuffixArray.cpp"
#include "../Trie.cpp"
#include "../TwoSat.cpp"
#include "../XorBasis.cpp"
#include "../Z.cpp"

mt19937 gen(2431);
int rnd(int n) { return gen() % n; }
void ranges() {
    for (int n = 1; n <= 41; n++) {
        vector<int> a(n), b(n), c(n);
        for (auto& v : a) v = rnd(101)-50;
        SparseTable<int> sp(a);
        for (int i=0; i<n; i++) for (int j=i; j<n; j++)
            assert(sp.fastQuery(i,j)==*min_element(a.begin()+i,a.begin()+j+1));
        SegTree it(a);
        SegTreeRecursive::SegTree rec(a);
        SegTreeChmax::SegTree mx(n);
        SegTreeLazy::SegTree lazy(n);
        BIT bit(n);
        for (int rep = 0; rep < 180; rep++) {
            int i = rnd(n), v = rnd(51)-25, l = rnd(n), r = l+1+rnd(n-l);
            it.update(i,v);
            rec.update(i,v);
            a[i] = v;
            mx.update(i,v);
            b[i] = max(b[i],v);
            if (rnd(2)) {
                lazy.set(l,r,v);
                fill(c.begin()+l,c.begin()+r,v);
            } else {
                lazy.add(l,r,v);
                for (int j=l; j<r; j++) c[j] += v;
            }
            bit.add(i,1);
            int k = rnd(rep+1)+1, p = bit.kth(k);
            assert(bit.sum(p-1)<k && bit.sum(p)>=k);
            assert(bit.kth(rep+2)==n);
            l = rnd(n);
            r = l+1+rnd(n-l);
            assert(rec.sum(l,r)==accumulate(a.begin()+l,a.begin()+r,0LL));
            assert(it.query(l,r)==*max_element(a.begin()+l,a.begin()+r));
            assert(mx.get_max(l,r)==*max_element(b.begin()+l,b.begin()+r));
            assert(lazy.calc(l,r)==accumulate(c.begin()+l,c.begin()+r,0LL));
        }
        lazy.set(0,n,7);
        lazy.set(0,n,0);
        assert(lazy.calc(0,1)==0);
        lazy.set(0,n,4);
        lazy.add(0,n,-4);
        assert(lazy.calc(n-1,n)==0);
    }
    BIT_2D grid(4,5);
    grid.add(1,3,5);
    assert(grid.sum(0,0,1,3)==5 && grid.sum(2,2,3,4)==0);
    XorBasis basis;
    assert(basis.insert(6) && basis.insert(5) && !basis.insert(3));
    assert(basis.contains(3) && !basis.contains(1) && basis.maximum()==6);
    assert(basis.insert(1ULL<<63) && basis.maximum()==(1ULL<<63)+6);
    unordered_map<i64,int,custom_hash> freq;
    freq[-3]++;
    assert(freq[-3]==1);
}

void merge_sort_tree_checks() {
    const MergeSortTree limits(vector<i64>{LLONG_MAX, LLONG_MIN, 0, LLONG_MAX});
    assert(limits.query(0,4,LLONG_MIN,LLONG_MAX)==4);
    assert(limits.query(0,4,LLONG_MAX,LLONG_MAX)==2);
    assert(limits.count_less(0,4,LLONG_MIN)==0 && limits.count_leq(0,4,LLONG_MAX)==4);
    assert(limits.kth(0,4,1)==LLONG_MIN && limits.kth(0,4,4)==LLONG_MAX);

    mt19937 rng(123);
    for (int n=0; n<=32; n++) {
        vector<int> a(n);
        for (int& x:a) x=int(rng()%11)-5;
        const MergeSortTree st(a);
        for (int l=0; l<=n; l++) for (int r=l; r<=n; r++) {
            vector<int> b(a.begin()+l,a.begin()+r);
            sort(b.begin(),b.end());
            for (int k=1; k<=r-l; k++) assert(st.kth(l,r,k)==b[k-1]);
            for (int x=-6; x<=6; x++) {
                int y=int(rng()%13)-6;
                assert(st.count_less(l,r,x)==count_if(b.begin(),b.end(),[&](int v){ return v<x; }));
                assert(st.count_leq(l,r,x)==count_if(b.begin(),b.end(),[&](int v){ return v<=x; }));
                assert(st.query(l,r,x,y)==count_if(b.begin(),b.end(),[&](int v){ return x<=v && v<=y; }));
            }
        }
    }
}

void range_xor_checks() {
    // The last 6 is dependent, but it moves the pivot for 3 from index 0 to 1.
    RangeXorBasis example(vector<int>{6,5,6});
    assert(example.contains(0,1,3) && !example.contains(1,1,3));
    assert(example.contains(1,2,3) && !example.contains(2,2,3));
    assert(!example.contains(1,1,6) && example.contains(2,2,6));
    assert(example.rank(0,2)==2 && example.rank(1,2)==2);

    mt19937_64 rng(1234);
    for (int rep=0; rep<100; rep++) {
        int n=1+rng()%9;
        vector<uint64_t> a(n);
        for (auto& x:a) x=rep%2 ? rng() : rng()%32;
        if (rep==0) a={0,0,1ULL<<63,UINT64_MAX,1ULL<<63,0};
        RangeXorBasis b(a);
        IndexedXorBasis sweep;
        for (int r=0; r<(int)a.size(); r++) {
            sweep.insert(a[r],r);
            set<uint64_t> sums{0};
            for (int l=r; l>=0; l--) {
                auto prev=sums;
                for (auto x:prev) sums.insert(x^a[l]);
                assert((1ULL<<b.rank(l,r))==sums.size());
                assert(sweep.rank(l)==b.rank(l,r));
                assert(b.maximum(l,r)==*sums.rbegin());
                uint64_t seed=rng(), best=0;
                for (auto x:sums) {
                    assert(b.contains(l,r,x) && sweep.contains(l,x));
                    best=max(best,x^seed);
                }
                assert(b.maximum(l,r,seed)==best && sweep.maximum(l,seed)==best);
                for (uint64_t x=0; x<32; x++)
                    assert(b.contains(l,r,x)==bool(sums.count(x)));
                assert(b.contains(l,r,seed)==bool(sums.count(seed)));
            }
        }
    }
}

void trees() {
    for (int n = 1; n <= 42; n++) {
        vector<vector<int>> t(n);
        vector<int> par(n,-1), depth(n), cnt(n+1);
        for (int v=1; v<n; v++) {
            int u=par[v]=rnd(v);
            depth[v]=depth[u]+1;
            t[u].push_back(v);
            t[v].push_back(u);
        }
        BinaryLift lift(t);
        Reroot r(t);
        for (int u=0; u<n; u++) {
            int x=u, total=0;
            for (int k=0; k<=depth[u]; k++) {
                assert(lift.kth_ancestor(u,k)==x);
                x=par[x];
            }
            assert(lift.kth_ancestor(u,n)==-1);
            for (int v=0; v<n; v++) {
                int i=u, j=v;
                while (i!=j) {
                    if (depth[i]>depth[j]) i=par[i];
                    else j=par[j];
                }
                int d=depth[u]+depth[v]-2*depth[i];
                assert(lift.lca(u,v)==i);
                assert(lift.distance(u,v)==d);
                total+=d;
                if (u<v) cnt[d]++;
            }
            assert(r.total_distance[u]==total);
        }
        for (int k=0; k<=n; k++) assert(count_paths(t,k)==cnt[k]);
    }
}

void graphs() {
    auto [bridges,cuts]=low_link(5,{{0,1},{0,1},{1,2},{3,4}});
    assert(bridges==vector<int>({0,0,1,1}) && cuts==vector<int>({0,1,0,0,0}));
    Dinic big(2);
    big.addEdge(0,1,9000000000LL);
    assert(big.maxFlow(0,1)==9000000000LL);
    for (int rep=0; rep<150; rep++) {
        int n=2+rnd(6);
        Graph g(n);
        Dinic d(n);
        vector<pair<int,int>> clauses;
        vector<tuple<int,int,int>> edges;
        for (int k=0; k<15; k++) {
            int u=rnd(n), v=rnd(n), c=rnd(8);
            edges.emplace_back(u,v,c);
            d.addEdge(u,v,c);
            g[u].emplace_back(v,c%2);
            clauses.emplace_back(rnd(2*n),rnd(2*n));
        }
        assert(dijkstra(g,0).first==bfs01(g,0));
        auto sol=two_sat(n,clauses);
        int best=INT_MAX;
        bool possible=false;
        auto valid=[&](int mask) {
            for (auto [u,v] : clauses)
                if (((mask>>(u/2))&1)!=(u&1) && ((mask>>(v/2))&1)!=(v&1)) return false;
            return true;
        };
        for (int mask=0; mask<(1<<n); mask++) {
            possible |= valid(mask);
            if (!(mask&1) || (mask>>(n-1))) continue;
            int cost=0;
            for (auto [u,v,c] : edges)
                if ((mask>>u&1) && !(mask>>v&1)) cost+=c;
            best=min(best,cost);
        }
        assert(d.maxFlow(0,n-1)==best && !d.residualReachable(0)[n-1]);
        assert(sol.has_value()==possible);
        if (sol) {
            int mask=0;
            for (int i=0; i<n; i++) mask |= ((*sol)[i]=='+')<<i;
            assert(valid(mask));
        }
        int m=1+rnd(6), rows=1+rnd(m);
        vector cost(rows, vector<i64>(m));
        for (auto& row: cost) for (auto& c:row) c=rnd(41)-20;
        auto [value,col]=hungarian(cost);
        vector<int> perm(m);
        iota(perm.begin(),perm.end(),0);
        auto sum=[&](const vector<int>& p) {
            i64 x=0;
            for (int i=0; i<rows; i++) x+=cost[i][p[i]];
            return x;
        };
        assert(sum(col)==value && int(set<int>(col.begin(),col.end()).size())==rows);
        do { assert(value<=sum(perm)); } while (next_permutation(perm.begin(),perm.end()));
    }
    DSU d(3);
    assert(d.unite(0,1) && !d.unite(0,1) && d.size(1)==2 && d.max()==2);
}

void strings() {
    auto word=[](int n) {
        string s(n,'a');
        for (char& c : s) c+=rnd(3);
        return s;
    };
    for (int rep=0; rep<160; rep++) {
        string s=word(rnd(31));
        int n=s.size();
        auto z=find_z(s);
        Manacher m(s);
        SuffixArray sa(s);
        for (int i=0; i<n; i++) {
            if (i) {
                assert(s.substr(sa.sa[i-1]) < s.substr(sa.sa[i]));
                int l=0;
                while (i+l<n && s[l]==s[i+l]) l++;
                assert(z[i]==l && sa.lcp(0,i)==l);
            }
            for (int j=i; j<=n; j++) {
                string x=s.substr(i,j-i), y=x;
                reverse(y.begin(),y.end());
                assert(m.pal(i,j)==(x==y));
                assert(sa.equal(i,0,j-i)==(x==s.substr(0,j-i)));
            }
        }
        Trie t;
        AhoCorasick ac;
        vector<string> patterns;
        for (int j=0; j<10; j++) {
            string p=word(1+rnd(5));
            patterns.push_back(p);
            t.insert(p);
            ac.insert(p);
        }
        ac.build();
        auto cnt=ac.count(s);
        for (int j=0; j<10; j++) {
            auto& p=patterns[j];
            vector<int> pos;
            for (int i=0; i<n; i++) if (s.substr(i,p.size())==p) pos.push_back(i);
            assert(cnt[j]==(int)pos.size() && kmp(s,p)==pos && rabin_karp(s,p)==pos);
            assert(t.count(p)==count(patterns.begin(),patterns.end(),p));
            assert(t.count(p,true)==count_if(patterns.begin(),patterns.end(),
                [&](auto& x){ return x.find(p)==0; }));
        }
    }
}

void geometry_dp() {
    Polygon p(4);
    p.a={{0,0},{3,0},{3,3},{0,3}};
    assert(p.area2()==18 && p.on({0,1}) && !p.in({1,0}) && p.in({2,1}) && !p.in({5,1}));
    assert(lineSegmentIntersect({{0,0},{3,0}},{{2,0},{5,0}}));
    assert(!lineSegmentIntersect({{0,0},{2,0}},{{3,0},{5,0}}));
    assert(lineSegmentIntersect({{0,0},{3,3}},{{0,3},{3,0}}));
    assert(convex_hull({{1,1},{0,0},{0,0},{2,2}}).size()==3);
    assert(convex_hull({{0,0},{2,2},{2,0},{0,2},{1,1},{1,2}}).size()==5);
    assert(Fraction(2,-3) < Fraction(1,2));
    assert(matrix_chain({30,35,15,5,10,20,25}).first==15125);
    for (int rep=0; rep<80; rep++) {
        int n=1+rnd(24), k=1+rnd(n);
        vector<i64> p(n+1), dp(n+1,1000000000);
        dp[0]=0;
        for (int i=1; i<=n; i++) p[i]=p[i-1]+rnd(9);
        auto cost=[&](int l,int r) { i64 d=p[r]-p[l-1]; return d*d; };
        for (int layer=0; layer<k; layer++) {
            vector<i64> next(n+1,1000000000);
            for (int l=1; l<=n; l++) for (int r=l; r<=n; r++)
                next[r]=min(next[r],dp[l-1]+cost(l,r));
            dp=next;
        }
        assert(partition_dp(n,k,cost)==dp[n]);
        LiChao hull(-30,30);
        vector<i64> best(61,LLONG_MAX);
        for (int j=0; j<n; j++) {
            int a=rnd(40)-20, b=rnd(100)-50;
            hull.add({a,b});
            for (int x=-30; x<=30; x++) {
                best[x+30]=min(best[x+30],i64(a*x+b));
                assert(hull.query(x)==best[x+30]);
            }
        }
    }
}

void digit_dp_checks() {
    assert(count_numbers(0,0)==1 && count_numbers(123,321)==171);
    assert(count_numbers(10,10)==1 && count_numbers(11,11)==0);
    assert(count_numbers(100,100)==0 && count_numbers(101,101)==1);
    assert(count_numbers(-10,-1)==0 && count_numbers(5,4)==0);
    assert(count_digit_sum(0,99,1000000000)==1 && count_digit_sum(1,99,172)==0);

    // Count each length separately. The first digit and each next digit have 9 choices.
    uint64_t total=1, ways=1;
    for (int len=1; len<=18; len++) {
        ways*=9;
        total+=ways;
    }
    assert(count_numbers(0,1000000000000000000LL)==total);
    auto any=[](int, int, bool) { return 0; };
    assert(digit_dp(LLONG_MIN,LLONG_MAX,1,any,[](int){ return true; })==(1ULL<<63));

    // Reject zero digits. Leading padding must never reach step, but zero itself must.
    auto no_zero=[](int, int d, bool) { return d==0 ? -1 : 0; };
    assert(digit_dp(0,100,1,no_zero,[](int){ return true; })==90);
    for (int rep=0; rep<400; rep++) {
        int l=rnd(10001)-100, r=l+rnd(301), k=1+rnd(40);
        uint64_t adjacent=0, divisible=0;
        for (int x=max(0,l); x<=r; x++) {
            int sum=0, prev=-1, y=x;
            bool ok=true;
            do {
                int d=y%10;
                sum+=d;
                if (d==prev) ok=false;
                prev=d;
                y/=10;
            } while (y);
            adjacent+=ok;
            divisible+=sum%k==0;
        }
        assert(count_numbers(l,r)==adjacent);
        assert(count_digit_sum(l,r,k)==divisible);
    }
}

void math_checks() {
    Combinations<1000000007> c(200);
    assert(c.C(8,3)==56 && c.C(3,4)==0 && c.C(0,0)==1);
    assert(Z(-7)/Z(2)*Z(2)==Z(-7));
    fill_spf();
    mobius();
    assert(coprime_pairs({1,2,3,6})==4);
    for (int n=1; n<=600; n++) {
        int totient=0, sum=0;
        for (int j=1; j<=n; j++) {
            totient+=gcd(n,j)==1;
            if (n%j==0) sum+=mob[j];
        }
        assert(totient==phi[n] && sum==(n==1));
        auto f=factor_small(n);
        assert(accumulate(f.begin(),f.end(),1,multiplies<int>())==n);
        assert(isPrime(n)==(f.size()==1));
    }
    assert(!isPrime(0) && !isPrime(341550071728321ULL));
    assert(isPrime(18446744073709551557ULL));
    for (u64 x : {1ULL,360ULL,1000000016000000063ULL,18446744073709551615ULL}) {
        u64 v=x;
        for (auto [prime,k]:factor(x)) {
            assert(isPrime(prime));
            while (k--) {assert(v%prime==0); v/=prime;}
        }
        assert(v==1);
    }
    for (int rep=0; rep<150; rep++) {
        int m=1+rnd(30), n=1+rnd(30), a=rnd(101)-50, b=rnd(101)-50;
        int x=0;
        while (x<m*n && ((x-a)%m || (x-b)%n)) x++;
        assert(crt(m,n,a,b)==(x==m*n ? -1 : x));
        vector<Z> u(n),v(m),ans(n+m-1);
        for (Z& z:u) z=rnd(200)-100;
        for (Z& z:v) z=rnd(200)-100;
        for (int i=0; i<n; i++) for (int j=0; j<m; j++) ans[i+j]+=u[i]*v[j];
        assert(convolution(u,v)==ans);
    }
}

int main() {
    ranges();
    merge_sort_tree_checks();
    range_xor_checks();
    trees();
    graphs();
    strings();
    geometry_dp();
    math_checks();
    digit_dp_checks();
    cout << "Checks passed\n";
}

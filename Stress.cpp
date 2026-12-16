// Local differential test. Compile with g++ -std=gnu++17 -O2 Stress.cpp -o stress
// Run ./stress 2220 > fail.in. The first mismatch goes to stdout in input format.
// At the workstation, put your solution functions above the harness and omit this include.
#include "DigitDP.cpp"

// EDIT 1. Keep generated tests valid and cheap for the brute force.
struct Test { i64 l, r; };
Test generate(mt19937& rng) {
    i64 l = rng() % 100000;
    return {l, l + i64(rng() % 101)};
}
void print_input(Test t) {
    cout << t.l << ' ' << t.r << '\n';
}

// EDIT 2. Run both solvers on the same input. Reset globals between cases.
uint64_t fast(Test t) {
#ifdef DEMO_BUG
    t.l = max(1LL, t.l); // for practice only, incorrectly excludes zero
#endif
    return count_numbers(t.l, t.r);
}
uint64_t brute(Test t) {
    uint64_t ans = 0;
    for (i64 x = t.l; ; x++) {
        string s = to_string(x);
        ans += adjacent_find(s.begin(), s.end()) == s.end();
        if (x == t.r) break;
    }
    return ans;
}

// EDIT 3. Add boundary cases. Replace equality for non-unique answers.
#if __INCLUDE_LEVEL__ == 0
int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? stoul(argv[1]) : 2220;
    mt19937 rng(seed);
    vector<Test> edge = {{0,0}, {0,10}, {9,11}, {98,102}, {111,111}, {999,1001}};
    for (int it = 0; it < 5000; it++) {
        Test t = it < (int)edge.size() ? edge[it] : generate(rng);
        auto got = fast(t);
        auto want = brute(t);
        if (got != want) {
            cerr << "seed=" << seed << " test=" << it
                 << " got=" << got << " expected=" << want << '\n';
            print_input(t);
            return 1;
        }
    }
    cerr << "Passed 5000 cases, seed=" << seed << '\n';
}
#endif

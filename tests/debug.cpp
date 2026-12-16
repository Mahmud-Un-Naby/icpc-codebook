#include "../Debug.cpp"

int main() {
#ifdef LOCAL
    map<int, vector<pair<int,int>>> a = {{1, {{2,3}, {4,5}}}};
    __int128 x = -(__int128(1) << 100);
    dbg(a, x);
    char buf[] = {'a', 'b', 'c'};
    int raw[] = {1, 2};
    dbg(buf, raw);
    dcheck(a.at(1).size() == 2);
#else
    int calls = 0;
    dbg(++calls);
    dcheck(++calls);
    assert(calls == 0);
#endif
    cout << "answer\n";
}

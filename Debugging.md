# On-site debugging in GNU C++17

## First minute

Save the smallest failing input in `in` and the correct answer in `expected`. Run these commands in a terminal from the directory containing `a.cpp`. Use `&&` so the program runs only after a successful build.

```bash
g++ -std=gnu++17 -g -O0 -Wall -Wextra -Wshadow -DLOCAL -D_GLIBCXX_DEBUG a.cpp -o check &&
./check < in > out 2> log
cat log
diff -u expected out
```

`out` has the answer. `log` has diagnostics. Read the first error. For multiple valid outputs, check validity and the objective value. For floating-point answers, apply the statement's tolerance.

**Quick trace to type from paper.** Put this above `work()` after the usual includes.

```cpp
#ifdef LOCAL
#define trace(x) (cerr << __LINE__ << " " << #x << " = " << (x) << '\n')
#define check(x) assert(x)
#else
#define trace(x) ((void)0)
#define check(x) ((void)0)
#endif
```

Check the index **before** the access. Use `check(0 <= i && i < n);` then `trace(a[i]);`. Trace one failing case. Stop at the first value that disagrees with your hand calculation.

| Symptom | First checks |
| --- | --- |
| Wrong answer | Re-read input, tie rules and endpoints. Try one element, equal values, zero, negatives if allowed, and the largest value. Run two tests together and in reverse order to expose stale globals. |
| Runtime error | Check indices, empty `back()`, invalid iterators, division by zero and recursion depth. Try a path-shaped tree. Move large local arrays to a vector. |
| Different answer with optimization | Check initialization, dangling references, signed overflow and shift widths. Widen **before** multiplying, e.g. `1LL * a * b`. Skip unreachable DP states before adding to infinity. |
| Time limit | Try `time ./sol < big.in > /dev/null` on an optimized build. Check loop progress, accidental vector copies, full resets per test, repeated flushes and debug output. |
| Memory limit | Multiply all dimensions by `sizeof(T)` in 64 bits. Include copies, nested vectors, recursion and per-test containers that keep growing. |

**Before submitting**, remove the harness, extra entry points and file redirection from the source. Rebuild without local flags, rerun the failing case and the samples, then submit the solution source.

```bash
g++ -std=gnu++17 -O2 a.cpp -o sol && ./sol < in > out && diff -u expected out
```

## Inspect several values at once

[Debug.cpp](Debug.cpp) contains a fuller logger. Copy the block from `#ifdef LOCAL` through its matching `#endif`. The demo below it is a separate program.

```cpp
vector<int> a = {7, -2, 4};
int l = 1, r = 3;
dcheck(0 <= l && l <= r && r <= (int)a.size());
dbg(make_pair(l, r), a);  // L… [make_pair(l, r), a]  (1, 3)  {7, -2, 4}
```

With `-DLOCAL`, `dbg` prints names, line number, pairs, nested containers and 128-bit integers to standard error. `dcheck` uses `assert`, so omit `-DNDEBUG`. Without `-DLOCAL`, neither macro evaluates its arguments. Keep increments, input reads and state updates on their own lines.

**Useful invariants.** A DSU root has a positive component size. A segment tree query on `[l,r)` needs `0 <= l <= r && r <= n`. In [digit DP](DigitDP.cpp), print `dbg(i, state, tight, started, d);` just before `step`. For zero, exactly one real digit must reach `step` along the all-zero path.

## Find a counterexample offline

[Stress.cpp](Stress.cpp) calls a fast solution and an independent brute force in one process. Practice from the codebook directory with [DigitDP.cpp](DigitDP.cpp) beside it. This drill deliberately skips zero **only in the test wrapper**.

```bash
mkdir -p build
g++ -std=gnu++17 -O2 -DDEMO_BUG Stress.cpp -o build/demo
./build/demo 2220 > build/fail.in
cat build/fail.in
g++ -std=gnu++17 -O2 DigitDP.cpp -o build/digit
./build/digit < build/fail.in
```

The demo exits with status 1. Its diagnostic is `seed=2220 test=0 got=0 expected=1`. The file contains just `0 0`, ready to replay. The correct solution prints `1`. Rebuild without the practice flag and use a different output file to preserve the failure.

```bash
g++ -std=gnu++17 -O2 Stress.cpp -o build/stress
./build/stress 2220 > build/next.in
```

The corrected run reports 5,000 passes on standard error. Change the seed for new random cases. Keep the same seed to reproduce a failure.

### Adapt it at the workstation

Keep the submission in its own file. In a scratch copy, replace the solution's `main` with the harness. The repository include is only for practice.

1. **Input.** Change `Test`, `generate` and `print_input` together. Generate small legal instances. Print exactly what the solution reads, including a test count if required.
2. **Solvers.** Give both functions fresh copies. Reset global state before each call. For a range tree, use a plain array for the brute force. For a graph algorithm, try enumerating all subsets on tiny graphs.
3. **Comparison.** Add hand-picked cases before random ones. For constructions, validate the result. When a case fails, delete operations or reduce values while the failure persists. For a crash, print the test index to `cerr` **before** calling the solver, then replay that seed through the same index.

## Optional tools to try during the mock

The [Dhaka 2026 environment](https://iubat.ac.bd/icpc/contest/environment) lists Ubuntu 24.04 and G++ 16. Test these tools during the mock. The trace and brute-force methods above work with the compiler alone.

- **Container errors.** [GNU library debug mode](https://gcc.gnu.org/onlinedocs/libstdc++/manual/debug_mode_using.html) checks many iterator and container mistakes. If it slows a big test too much, try `-D_GLIBCXX_ASSERTIONS` or add explicit checks at the suspected access.
- **Memory errors and undefined behavior.** If the [GCC sanitizers](https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html) are installed, run the command below. Read the first report and find the first frame in your source. A giant recursive call stack suggests a deep or cyclic traversal.

```bash
g++ -std=gnu++17 -O1 -g -DLOCAL -fsanitize=address,undefined \
    -fno-omit-frame-pointer -fno-sanitize-recover=all a.cpp -o san &&
./san < in
```

- **GDB.** Check `command -v gdb`. Start `gdb -q ./check` on the debug build. For the practice run, use `DigitDP.cpp` as `a.cpp` and put `123 321` in `in`. Type the following at the GDB prompt.

```text
break count_numbers
run < in
bt
info args
print l
continue
quit
```

Expect `l = 123`, `r = 321` and output `171`. In your own program, use `break a.cpp:42` at a relevant line or just `run < in` for a crash. Use `bt` to see callers, `frame 1` to select the caller, `info locals` to inspect variables, `next` to step over a call and `step` to enter it. Use `watch x` while `x` is in scope to stop when it changes.

## One computer, three teammates

Let one teammate trace the code on paper, one find a counterexample and one use the machine. Dhaka's [on-site rules 14–15, 17 and 19](https://iubat.ac.bd/icpc/contest/rules) allow code printouts through volunteers, up to 10 pages per request and 50 per team. Keep printouts within the team. The mock uses the same workstation as the contest. Run shell commands at the terminal only. Contest programs must avoid system commands and multithreading.

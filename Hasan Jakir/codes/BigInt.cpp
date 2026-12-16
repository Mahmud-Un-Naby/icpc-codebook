/* Description: Arbitrary Precision Integer (Base 10^9)
 * Assumes vector<ll> conv(const vector<ll>&, const vector<ll>&) exists (FFT/NTT).
 * No operator overloading; multi-object ops are free functions.
 * Time: Add/Sub O(N), Mul O(N log N) or O(N^2), Div O(N log N) or O(N^2)
 * Status: Tested */
struct bigInt {
  static constexpr int BASE = 1e9, DIG = 9;
  int sign = 1;
  // 1 for >= 0, -1 for < 0
  V<int>d;
  bigInt(ll v = 0) {
    if (v<0)sign = - 1, v = - v;
    for (; v>0; v /= BASE)d.push_back(v % BASE);
  }
  bigInt(const string & s) {from_str(s);}
  void trim() {
    while (!d.empty() && d.back() == 0)d.pop_back();
    if (d.empty())sign = 1;
  }
  bool is_zero()const {return d.empty();}
  void negate() {
    if (!is_zero())sign = - sign;
  }
  bigInt abs()const {
    bigInt r = * this;
    r.sign = 1;
    return r;
  }
  void from_str(const string & s) {
    sign = 1;
    d.clear();
    int pos = 0;
    if (pos<sz(s) && (s[pos] == '-' || s[pos] == '+')) {
      if (s[pos] == '-')sign = - 1;
      pos++;
    }
    for (int i = sz(s) - 1; i >= pos; i -= DIG) {
      int x = 0, l = max(pos, i - DIG + 1);
      for (int j = l; j <= i; j++)x = x * 10 + (s[j] - '0');
      d.push_back(x);
    }
    trim();
  }
  string to_str()const {
    if (is_zero())return"0";
    string s = (sign == - 1?"-":"") + to_string(d.back());
    for (int i = sz(d) - 2; i >= 0; i--) {
      string p = to_string(d[i]);
      s += string(DIG - sz(p), '0') + p;
    }
    return s;
  }
  // Shift by k base-10^9 limbs
  bigInt shift(int k)const {
    if (is_zero() || k <= 0)return * this;
    bigInt r;
    r.sign = sign;
    r.d.assign(k, 0);
    r.d.insert(r.d.end(), d.begin(), d.end());
    return r;
  }
  bigInt low(int k)const {
    bigInt r;
    r.sign = sign;
    r.d.assign(d.begin(), d.begin() + min(k, sz(d)));
    r.trim();
    return r;
  }
  bigInt high(int k)const {
    if (k >= sz(d))return bigInt(0);
    bigInt r;
    r.sign = sign;
    r.d.assign(d.begin() + k, d.end());
    return r;
}};
int cmp_abs(const bigInt & a, const bigInt & b) {
  if (sz(a.d) != sz(b.d))return sz(a.d)<sz(b.d)? - 1:1;
  for (int i = sz(a.d) - 1; i >= 0; i--)
    if (a.d[i] != b.d[i])return a.d[i]<b.d[i]? - 1:1;
  return 0;
}
int cmp(const bigInt & a, const bigInt & b) {
  if (a.sign != b.sign)return a.sign<b.sign? - 1:1;
  return a.sign * cmp_abs(a, b);
}
bigInt add_abs(const bigInt & a, const bigInt & b) {
  bigInt r;
  int n = max(sz(a.d), sz(b.d)), c = 0;
  r.d.resize(n);
  for (int i = 0; i<n; i++) {
    ll s = c + (i<sz(a.d)?a.d[i]:0) + (i<sz(b.d)?b.d[i]:0);
    r.d[i] = s % bigInt::BASE;
    c = s / bigInt::BASE;
  }
  if (c)r.d.push_back(c);
  return r;
}
// Assumes |a| >= |b|
bigInt sub_abs(const bigInt & a, const bigInt & b) {
  bigInt r;
  r.d.resize(sz(a.d));
  int c = 0;
  for (int i = 0; i<sz(a.d); i++) {
    ll s = (ll)a.d[i] - (i<sz(b.d)?b.d[i]:0) - c;
    if (s<0)s += bigInt::BASE, c = 1;else c = 0;
    r.d[i] = s;
  }
  r.trim();
  return r;
}
bigInt sub(const bigInt & a, const bigInt & b);
bigInt add(const bigInt & a, const bigInt & b) {
  if (a.sign == b.sign) {
    bigInt r = add_abs(a, b);
    r.sign = a.sign;
    r.trim();
    return r;
  }
  if (cmp_abs(a, b) >= 0) {
    bigInt r = sub_abs(a, b);
    r.sign = a.sign;
    r.trim();
    return r;
  }
  bigInt r = sub_abs(b, a);
  r.sign = b.sign;
  r.trim();
  return r;
}
bigInt sub(const bigInt & a, const bigInt & b) {
  bigInt nb = b;
  nb.negate();
  return add(a, nb);
}
// 1. Brute Force Multiplication: O(N * M)
bigInt mul_brute(const bigInt & a, const bigInt & b) {
  if (a.is_zero() || b.is_zero())return bigInt(0);
  bigInt r;
  r.sign = a.sign * b.sign;
  r.d.assign(sz(a.d) + sz(b.d), 0);
  for (int i = 0; i<sz(a.d); i++) {
    ll c = 0;
    for (int j = 0; j<sz(b.d) || c; j++) {
      ll cur =
        r.d[i + j] + c + (j<sz(b.d)?(ll)a.d[i] * b.d[j]:0);
      r.d[i + j] = cur % bigInt::BASE;
      c = cur / bigInt::BASE;
  }}
  r.trim();
  return r;
}
// 2. Fast Multiplication via FFT/NTT (Base 10^3 chunks for
// precision): O(N log N)
bigInt mul_fast(const bigInt & a, const bigInt & b) {
  if (a.is_zero() || b.is_zero())return bigInt(0);
  auto to_1e3 = [](const bigInt & x) {
    V<ll>v;
    v.reserve(sz(x.d) * 3);
    for (int w:x.d) {
      v.push_back(w % 1000);
      v.push_back((w / 1000) % 1000);
      v.push_back(w / 1000000);
    }
    return v;
  };
  V<ll>c = conv(to_1e3(a), to_1e3(b));
  ll carry = 0;
  for (int i = 0; i<sz(c) || carry; i++) {
    if (i == sz(c))c.push_back(0);
    c[i] += carry;
    carry = c[i] / 1000;
    c[i] %= 1000;
  }
  while (sz(c) % 3)c.push_back(0);
  bigInt r;
  r.sign = a.sign * b.sign;
  r.d.resize(sz(c) / 3);
  for (int i = 0; i<sz(r.d); i++)
    r.d[i] =
      c[3 * i] + c[3 * i + 1] * 1000 + c[3 * i + 2] * 1000000;
  r.trim();
  return r;
}
// Wrapper for Multiplication
bigInt mul(const bigInt & a, const bigInt & b) {
  if (min(sz(a.d), sz(b.d)) <= 64)return mul_brute(a, b);
  return mul_fast(a, b);
}
// Helper: bigInt * int (0 <= m < BASE)
bigInt mul_int(const bigInt & a, int m) {
  if (m == 0 || a.is_zero())return bigInt(0);
  bigInt r;
  r.sign = a.sign;
  r.d.resize(sz(a.d));
  ll c = 0;
  for (int i = 0; i<sz(a.d); i++) {
    ll cur = (ll)a.d[i] * m + c;
    r.d[i] = cur % bigInt::BASE;
    c = cur / bigInt::BASE;
  }
  if (c)r.d.push_back(c);
  return r;
}
// 1. Brute Force Division (Knuth's Algorithm D / Binary Search
// per limb): O(N * M)
pair<bigInt,
  bigInt>divmod_brute(const bigInt & a, const bigInt & b) {
  assert(!b.is_zero());
  int norm = bigInt::BASE / (b.d.back() + 1);
  bigInt x = mul_int(a.abs(), norm),
    y = mul_int(b.abs(), norm);
  bigInt q, r;
  q.d.resize(sz(x.d));
  for (int i = sz(x.d) - 1; i >= 0; i--) {
    r = r.shift(1);
    r.d.insert(r.d.begin(), x.d[i]);
    r.trim();
    int s1 = sz(r.d) <= sz(y.d)?0:r.d[sz(y.d)];
    int s2 = sz(r.d) <= sz(y.d) - 1?0:r.d[sz(y.d) - 1];
    int d = ((ll)bigInt::BASE * s1 + s2) / y.d.back();
    r = sub(r, mul_int(y, d));
    while (r.sign<0)r = add(r, y), d--;
    q.d[i] = d;
  }
  q.sign = a.sign * b.sign;
  q.trim();
  // Un-normalize remainder
  bigInt rem;
  rem.sign = a.sign;
  rem.d.resize(sz(r.d));
  ll c = 0;
  for (int i = sz(r.d) - 1; i >= 0; i--) {
    ll cur = r.d[i] + c * bigInt::BASE;
    rem.d[i] = cur / norm;
    c = cur % norm;
  }
  rem.trim();
  return{q, rem};
}
// Newton-Raphson Inverse: computes floor(B^(2k) / b) for k =
// sz(b.d), b normalized
bigInt inv_newton(const bigInt & b) {
  int k = sz(b.d);
  if (k <= 32) {
    bigInt num(1);
    num = num.shift(2 * k);
    return divmod_brute(num, b).first;
  }
  int m = (k + 1) / 2;
  bigInt b_hi = b.high(k - m);
  bigInt x = inv_newton(b_hi);
  // floor(B^(2m) / b_hi)
  // x_new = x * B^(k - m) * 2 - floor(b * x^2 / B^(2m))
  bigInt t1 = mul(x, bigInt(2)).shift(k - m);
  bigInt t2 = mul(b, mul(x, x)).high(2 * m);
  bigInt res = sub(t1, t2);
  // Adjust by at most +/- 2
  bigInt num(1);
  num = num.shift(2 * k);
  bigInt prod = mul(res, b);
  while (cmp(prod, num)>0)
    res = sub(res, bigInt(1)), prod = sub(prod, b);
  while (cmp(add(prod, b), num) <= 0)
    res = add(res, bigInt(1)), prod = add(prod, b);
  return res;
}
// 2. Fast Division via Newton-Raphson Reciprocal: O(N log N)
pair<bigInt,
  bigInt>divmod_fast(const bigInt & a, const bigInt & b) {
  assert(!b.is_zero());
  bigInt x = a.abs(), y = b.abs();
  if (cmp(x, y)<0)return{bigInt(0), a};
  // Normalize so y.d.back() >= BASE / 2
  int norm = bigInt::BASE / (y.d.back() + 1);
  x = mul_int(x, norm);
  y = mul_int(y, norm);
  int n = sz(x.d), m = sz(y.d);
  if (n>2 * m) {
    // Pad divisor by shifting to reduce to n <= 2m
    int s = n - 2 * m;
    x = x.shift(s);
    y = y.shift(s);
    n += s;
    m += s;
  }
  bigInt inv = inv_newton(y);
  // floor(B^(2m) / y)
  bigInt q = mul(x, inv).high(2 * m);
  bigInt r = sub(x, mul(q, y));
  while (r.sign<0)q = sub(q, bigInt(1)), r = add(r, y);
  while (cmp(r, y) >= 0)q = add(q, bigInt(1)), r = sub(r, y);
  q.sign = a.sign * b.sign;
  q.trim();
  // Un-normalize remainder
  bigInt rem;
  rem.sign = a.sign;
  rem.d.resize(sz(r.d));
  ll c = 0;
  for (int i = sz(r.d) - 1; i >= 0; i--) {
    ll cur = r.d[i] + c * bigInt::BASE;
    rem.d[i] = cur / norm;
    c = cur % norm;
  }
  rem.trim();
  return{q, rem};
}
// Wrapper for Division & Modulo
pair<bigInt,
  bigInt>divmod(const bigInt & a, const bigInt & b) {
  if (sz(b.d) <= 64 || sz(a.d) - sz(b.d) <= 64)
    return divmod_brute(a, b);
  return divmod_fast(a, b);
}
bigInt div(const bigInt & a, const bigInt & b) {
  return divmod(a, b).first;
}
bigInt mod(const bigInt & a, const bigInt & b) {
  return divmod(a, b).second;
}
bigInt gcd(bigInt a, bigInt b) {
  a = a.abs();
  b = b.abs();
  while (!b.is_zero()) {
    bigInt r = mod(a, b);
    a = b;
    b = r;
  }
  return a;
}

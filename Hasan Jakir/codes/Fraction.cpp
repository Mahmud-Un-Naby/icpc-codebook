/* Description: Arbitrary Precision Fraction using bigInt
 * Always maintained in reduced form with den > 0.
 * No operator overloading; multi-object ops are free functions.
 * Status: Tested */
struct Fraction {
  bigInt num, den;
  Fraction(ll n = 0, ll d = 1):num(n), den(d) {reduce();}
  Fraction(const bigInt & n,
    const bigInt & d = bigInt(1)):num(n), den(d) {
    reduce();
  }
  Fraction(const string & s) {from_str(s);}
  void reduce() {
    assert(!den.is_zero());
    if (num.is_zero()) {
      den = bigInt(1);
      return;
    }
    if (den.sign<0)num.negate(), den.negate();
    bigInt g = gcd(num, den);
    num = div(num, g);
    den = div(den, g);
  }
  void negate() {num.negate();}
  Fraction abs()const {return Fraction(num.abs(), den);}
  Fraction inv()const {
    assert(!num.is_zero());
    return Fraction(den, num);
  }
  // Parses "a/b", "a.b", or "a"
  void from_str(const string & s) {
    size_t slash = s.find('/');
    if (slash != string::npos) {
      num.from_str(s.substr(0, slash));
      den.from_str(s.substr(slash + 1));
      reduce();
      return;
    }
    size_t dot = s.find('.');
    if (dot != string::npos) {
      string int_part = s.substr(0, dot),
        frac_part = s.substr(dot + 1);
      num.from_str(int_part + frac_part);
      den.from_str("1" + string(sz(frac_part), '0'));
      reduce();
      return;
    }
    num.from_str(s);
    den = bigInt(1);
  }
  string to_str()const {
    if (cmp(den, bigInt(1)) == 0)return num.to_str();
    return num.to_str() + "/" + den.to_str();
}};
int cmp(const Fraction & a, const Fraction & b) {
  return cmp(mul(a.num, b.den), mul(b.num, a.den));
}
Fraction add(const Fraction & a, const Fraction & b) {
  bigInt g = gcd(a.den, b.den);
  bigInt da = div(a.den, g), db = div(b.den, g);
  return Fraction(add(mul(a.num, db), mul(b.num, da)),
    mul(da, b.den));
}
Fraction sub(const Fraction & a, const Fraction & b) {
  bigInt g = gcd(a.den, b.den);
  bigInt da = div(a.den, g), db = div(b.den, g);
  return Fraction(sub(mul(a.num, db), mul(b.num, da)),
    mul(da, b.den));
}
Fraction mul(const Fraction & a, const Fraction & b) {
  bigInt g1 = gcd(a.num, b.den), g2 = gcd(b.num, a.den);
  return Fraction(mul(div(a.num, g1), div(b.num, g2)),
    mul(div(a.den, g2), div(b.den, g1)));
}
Fraction div(const Fraction & a, const Fraction & b) {
  return mul(a, b.inv());
}

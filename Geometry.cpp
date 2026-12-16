#include <bits/stdc++.h>
using namespace std;
using i128 = __int128;

// CSES 2189–2192 and Convex Hull (2195). Keep cross products and area in i128.
// lineSegmentIntersect(s,t) includes touches, O(1). Polygon p(n); fill p.a.
// p.on(q), p.in(q) (strict), p.area2() take O(n). convex_hull(p.a) takes
// O(n log n) time, O(n) space. Assume |coordinate| <= 1e18 and area sum fits.
struct Point {
    long long x, y;
    void take() { cin >> x >> y; }
    bool operator==(Point p) const { return x == p.x && y == p.y; }
    i128 triangle2(Point b, Point c) const {
        return (i128(b.x)-x)*(i128(c.y)-y) - (i128(b.y)-y)*(i128(c.x)-x);
    }
    int orientation(Point b, Point c) const {
        i128 v = triangle2(b, c);
        return v == 0 ? 0 : (v < 0 ? 1 : 2); // 1 CW, 2 CCW
    }
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

struct LineSegment {
    Point A, B;
    void take() {
        A.take();
        B.take();
    }
};
int orientation(Point a, Point b, Point c) { return a.orientation(b, c); }
i128 cross(Point a, Point b, Point c) { return a.triangle2(b, c); }

bool lineSegmentIntersect(LineSegment a, LineSegment b) {
    auto onSegment = [&](Point p, Point q, Point r) {
        return q.x <= max(p.x, r.x) && q.x >= min(p.x, r.x) &&
               q.y <= max(p.y, r.y) && q.y >= min(p.y, r.y);
    };

    Point p1 = a.A, q1 = a.B, p2 = b.A, q2 = b.B;

    // Find the four orientations needed for the general and special cases
    int o1 = orientation(p1, q1, p2);
    int o2 = orientation(p1, q1, q2);
    int o3 = orientation(p2, q2, p1);
    int o4 = orientation(p2, q2, q1);

    // General case: segments intersect if orientations are different
    if (o1 != o2 && o3 != o4) return true;

    // Special cases: check if points are collinear and lie on the segment
    if (o1 == 0 && onSegment(p1, p2, q1)) return true;
    if (o2 == 0 && onSegment(p1, q2, q1)) return true;
    if (o3 == 0 && onSegment(p2, p1, q2)) return true;
    if (o4 == 0 && onSegment(p2, q1, q2)) return true;

    return false;
}

struct Polygon {
    vector <Point> a;
    Polygon(int n) : a(n) {}
    i128 area2() const {
        i128 area = 0;
        for (int i = 2; i < (int)a.size(); i++)
            area += a[0].triangle2(a[i-1], a[i]);
        return area < 0 ? -area : area;
    }
    bool on(Point const& p) {
        int n = a.size();
        for (int i = 0; i < n; i++) {
            Point A = a[i], B = a[(i + 1) % n];
            if (p.x < min(A.x, B.x) or p.x > max(A.x, B.x))
                continue;
            if (p.y < min(A.y, B.y) or p.y > max(A.y, B.y))
                continue;
            if (p.orientation(A, B) == 0)
                return true;
        }
        return false;
    }
    bool in(Point const& p) {
        if (on(p)) return false;

        int n = a.size();
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            Point A = a[i], B = a[(i + 1) % n];
            if (A.y > B.y) swap(A, B);
            if (p.y > A.y && p.y <= B.y && cross(A,B,p) > 0) {
                cnt++;
            }
        }
        return cnt & 1;
    }
};

// returns convex hull in CCW order, without repeating first point
vector<Point> convex_hull(vector<Point> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    int n = pts.size();
    if (n <= 2) return pts;
    // Include each boundary point once. For strict hull use <= 0 in both loops
    // and return just the endpoints in this all-collinear case.
    if (all_of(pts.begin(), pts.end(), [&](Point p) {
        return cross(pts.front(), pts.back(), p) == 0;
    })) return pts;

    vector<Point> hull;

    // lower hull
    for (auto &p : pts) {
        while (hull.size() >= 2 &&
               cross(hull[hull.size()-2], hull.back(), p) < 0)
            hull.pop_back();
        hull.push_back(p);
    }

    // upper hull
    int lower_size = hull.size();
    for (int i = n - 2; i >= 0; i--) {
        while ((int)hull.size() > lower_size &&
               cross(hull[hull.size()-2], hull.back(), pts[i]) < 0)
            hull.pop_back();
        hull.push_back(pts[i]);
    }

    hull.pop_back(); // last point is same as first
    return hull;
}

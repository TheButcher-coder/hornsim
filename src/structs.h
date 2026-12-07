#pragma once
#include <cmath>

struct point {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    point() = default;
    point(double _x, double _y, double _z) : x(_x), y(_y), z(_z) {}
};

struct tri {
    int p1 = 0;   // Index des ersten Punkts
    int p2 = 0;
    int p3 = 0;

    tri() = default;
    tri(int _p1, int _p2, int _p3) : p1(_p1), p2(_p2), p3(_p3) {}
};

// Hilfsfunktionen für den Solver
inline point operator+(const point& a, const point& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline point operator-(const point& a, const point& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline point operator*(double s, const point& a)       { return {s * a.x, s * a.y, s * a.z}; }
inline double dot(const point& a, const point& b)      { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline point cross(const point& a, const point& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
inline double norm(const point& a) { return std::sqrt(dot(a, a)); }
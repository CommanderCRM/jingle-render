#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>
using namespace std;
namespace {
constexpr double tau = 6.283185307179586;
struct Camera {
  int width, height;
  double center, cosPitch, sinPitch, scale;
  bool retro;
};

struct Vec3 {
  double x = 0, y = 0, z = 0;
  Vec3 operator+(Vec3 b) const { return {x + b.x, y + b.y, z + b.z}; }
  Vec3 operator-(Vec3 b) const { return {x - b.x, y - b.y, z - b.z}; }
  Vec3 operator*(double k) const { return {x * k, y * k, z * k}; }
  double dot(Vec3 b) const { return x * b.x + y * b.y + z * b.z; }
  Vec3 cross(Vec3 b) const {
    return {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
  }
  Vec3 unit() const { return *this * (1 / sqrt(dot(*this) + 1e-18)); }
};
Vec3 rgb(int c) {
  return Vec3{double(c >> 16), double(c >> 8 & 255), double(c & 255)};
}
Camera camera;
int width, height;
double yawAngle, phase, scale;
vector<Vec3> pixels;
vector<double> depth;
void setup(Camera c) {
  camera = c;
  width = c.width;
  height = c.height;
  scale = c.scale;
  pixels.resize(width * height);
  depth.resize(width * height);
}
Vec3 rot(Vec3 p) {
  return {p.x * cos(yawAngle) + p.z * sin(yawAngle), p.y,
          p.z * cos(yawAngle) - p.x * sin(yawAngle)};
}
Vec3 proj(Vec3 p) {
  p = rot(p);
  return {width * .5 + p.x * scale,
          height * .5 - (camera.cosPitch * (p.y - camera.center) -
                         camera.sinPitch * p.z) *
                            scale,
          camera.cosPitch * p.z + camera.sinPitch * p.y};
}
void tri(Vec3 A, Vec3 B, Vec3 C, int col) {
  Vec3 n = rot((B - A).cross(C - A).unit());
  A = proj(A);
  B = proj(B);
  C = proj(C);
  Vec3 u = B - A, v = C - A;
  double d = u.x * v.y - u.y * v.x;
  if (abs(d) < 1e-7)
    return;
  if (n.z * camera.cosPitch + n.y * camera.sinPitch < 0)
    n = n * (-1);
  double l = n.dot({-.54, .74, .39}), rim = max(0., n.dot({.82, .38, -.43}));
  Vec3 c = camera.retro
               ? rgb(col) * (.78 + .36 * l) + Vec3{12, 6, 26} * (.75 - .65 * l)
               : rgb(col) * (.78 + .31 * l + .04 * max(0., l)) +
                     Vec3{8, 16, 30} * (.6 - .6 * l) +
                     Vec3{66, 80, 85} * (rim * rim) +
                     Vec3{16, 8, 0} * max(0., l);
  int x0 = max(0, int(ceil(min({A.x, B.x, C.x})))),
      x1 = min(width - 1, int(max({A.x, B.x, C.x})));
  for (int y = max(0, int(ceil(min({A.y, B.y, C.y}))));
       y <= min(height - 1, int(max({A.y, B.y, C.y}))); y++)
    for (int x = x0; x <= x1; x++) {
      // Screen-space barycentric weights also interpolate depth.
      double f = ((x - A.x) * v.y - (y - A.y) * v.x) / d,
             g = (u.x * (y - A.y) - u.y * (x - A.x)) / d;
      if (f < -1e-7 || g < -1e-7 || f + g > 1.0000001)
        continue;
      double z = A.z + f * u.z + g * v.z;
      int i = y * width + x;
      if (z > depth[i]) {
        Vec3 h = c;
        if (!camera.retro && col == 0xdaf6ff) {
          double X = (x - width * .5) / scale, Z = (z - .22 * .04) / .9755;
          h = h * (1 - .39 * exp(-2.6 * (X * X + Z * Z)));
        }
        pixels[i] = h;
        depth[i] = z;
      }
    }
}
using Ring = vector<Vec3>;
void join(const Ring &b, const Ring &c, int k) {
  for (size_t i = 0; i < b.size(); i++) {
    size_t j = (i + 1) % b.size();
    tri(b[i], b[j], c[i], k);
    tri(c[i], c[j], b[j], k);
  }
}
Ring ring(Vec3 p, double r, double s, int m, double off = 0, double ang = 0) {
  Ring b;
  for (int i = 0; i < m; i++) {
    double f = i * tau / m + off;
    b.push_back(
        p + Vec3{r * cos(f) * cos(ang), -r * cos(f) * sin(ang), s * sin(f)});
  }
  return b;
}
void ball(Vec3 p, Vec3 r, int k, int m = 12, int h = 8, double yaw = 0,
          double pitch = 0) {
  Ring b;
  for (int j = 0; j <= h; j++) {
    double q = tau * (.5 * j / h - .25);
    Ring c = ring({0, r.y * sin(q), 0}, r.x * cos(q), r.z * cos(q), m,
                  (j % 2) * 2.1 / m);
    for (auto &v : c) {
      double y = v.y * cos(pitch) - v.z * sin(pitch),
             z = v.z * cos(pitch) + v.y * sin(pitch);
      v = p +
          Vec3{v.x * cos(yaw) + z * sin(yaw), y, z * cos(yaw) - v.x * sin(yaw)};
    }
    join(b, c, k);
    b = c;
  }
}
void tube(vector<Vec3> pts, double r, double end, int k, int m = 8) {
  Ring b;
  Vec3 e = {0, 1, 0};
  int j = 0;
  for (Vec3 p : pts) {
    Vec3 dir =
             (pts[min(j + 1, int(pts.size() - 1))] - pts[max(0, j - 1)]).unit(),
         w = dir.cross(e).unit();
    e = w.cross(dir);
    Ring c;
    for (int i = 0; i < m; i++) {
      double f = tau * i / m;
      c.push_back(p + (e * cos(f) + w * sin(f)) *
                          (r + (end - r) * j / (pts.size() - 1)));
    }
    join(b, c, k);
    b = c;
    j++;
  }
}
} // namespace

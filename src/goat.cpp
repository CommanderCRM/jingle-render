#include "render.hpp"
int cream = 0xffefcf, ochre = 0xaa6941, brown = 0x66392a, black = 0x21172a,
    red = 0xff1423, wh = 0xffffff;
void scene() {
  Ring b;
  // Begin each new part with an empty ring.
  auto row = [&](double y, double z, double x, double rx, double rz, int col,
                 int m = 8, double tilt = 0.) {
    auto c = ring({x, y, z}, rx, rz, m, tau / m * .5,
                  tilt); // Only the horns use hexagonal sections. Bend them
                         // along the arc.
    if (m == 6)
      for (auto &v : c) {
        double angle = (1.03 - z) * 1.46;
        v.y += (v.z - z) * sin(angle);
        v.z = z + (v.z - z) * cos(angle);
      }
    join(b, c, col);
    b = c;
  };
  row(.86, 0, 0, 0, 0, cream);
  row(1.11, 0, 0, .49, 1.04, cream);
  row(1.52, 0, 0, .585, 1.17, cream);
  row(1.92, -.04, 0, .44, 1.03, cream);
  row(1.97, -.04, 0, 0, 0, ochre);
  b.clear();
  row(1.39, .66, 0, .47, .45, cream);
  row(2.07, .91, 0, .36, .38, cream);
  row(2.65, 1.05, 0, .315, .35, ochre);
  b.clear();
  row(2.02, .91, 0, .405, .41, red);
  row(2.16, .94, 0, .398, .42, red);
  tube({{0, 2.1, 1.32}, {0, 1.91, 1.37}}, .039, .042, 0xffbb00, 5);
  ball({0, 1.915, 1.37}, {.145, .166, .14}, 0xffbd00, 6, 4);
  b.clear();
  row(2.346, 1.655, 0, .21, .182, cream);
  row(2.51, 1.53, 0, .335, .455, cream);
  row(2.92, 1.19, 0, .51, .56, ochre);
  row(3.21, 1.077, 0, .43, .475, ochre);
  row(3.33, 1.06, 0, 0, 0, brown);
  b.clear();
  row(2.29, 1.72, 0, .18, .19, cream);
  row(2.53, 1.75, 0, .29, .27, cream);
  row(2.62, 1.72, 0, .213, .185, cream);
  row(2.62, 1.72, 0, 0, 0, cream);
  ball({0, 2.52, 1.984}, {.186, .099, .063}, black, 6, 4);
  b.clear();
  row(2.34, 1.66, 0, .196, .146, brown, 5);
  row(2.11, 1.69, 0, .155, .119, brown, 5);
  row(1.796, 1.84, 0, 0, 0, brown, 5);
  b.clear();
  row(1.65, -.95, 0, .13, .14, cream, 5);
  row(1.956, -1.23, 0, .168, .184, cream, 5);
  row(2.216, -1.395, 0, 0, 0, cream, 5);
  for (int s : {-1, 1}) {
    for (int l : {-1, 1}) {
      double x = s * .335, z = l * .729;
      b.clear();
      row(1.59, z, x, .216, .281, cream, 5);
      row(.988, z, x, .165, .211, l < 0 ? ochre : cream, 5);
      row(.648, z - .114, x, .117, .138, cream, 5);
      row(.268, z, x, .087, .09, brown, 5);
      row(.205, z, x, .141, .161, black, 5);
      row(.035, z + .059, x, .16, .201, black, 5);
      row(.035, z + .059, x, 0, 0, black, 5);
    }
    double f = s * .797;
    ball({s * .338, 2.897, 1.542}, {.174, .158, .061}, brown, 7, 5, f);
    ball({s * .376, 2.889, 1.579}, {.112, .096, .041}, 0xffc442, 8, 4, f);
    ball({s * .398, 2.89, 1.604}, {.09, .037, .023}, 0x100915, 6, 4, f);
    Vec3 A = {s * .353, 3.068, 1.143}, B = {s * .645, 3.14, 1.034},
         C = {s * .975, 2.971, .947}, D = {s * .628, 2.867, 1.13},
         E = {s * .6, 3, .917};
    tri(A, B, C, ochre);
    tri(A, C, D, 0xf38776);
    tri(B, C, E, brown);
    tri(E, C, D, ochre);
    tri(A, E, D, brown);
    tri(A, E, B, ochre);
    b.clear();
    row(3.074, 1.01, s * .346, .169, .185, brown, 6);
    row(3.45, .836, s * .514, .14, .164, 0xc79959, 6);
    row(3.525, .751, s * .55, .126, .133, brown, 6);
    row(3.698, .428, s * .653, .113, .129, 0xe5bc77, 6);
    row(3.709, .331, s * .673, .105, .12, brown, 6);
    row(3.69, .041, s * .724, .077, .085, 0xe5bc77, 6);
    row(3.531, -.278, s * .747, 0, 0, 0xd99555, 6);
  }
  b.clear();
  row(3.125, 1.183, 0, .473, .472, wh);
  row(3.185, 1.183, 0, .517, .506, wh);
  row(3.34, 1.183, 0, .479, .486, wh);
  row(3.355, 1.183, 0, .408, .412, wh);
  row(3.711, 1.205, -.05, .282, .259, red, 8, -.348);
  row(3.88, 1.231, -.224, .158, .161, red, 8, -1.12);
  row(3.89, 1.27, -.434, .105, .114, red, 8, -1.87);
  row(3.65, 1.38, -.625, .015, .015, red, 8, -2.61);
  ball({-.63, 3.642, 1.38}, {.152, .167, .153}, wh, 7, 5);
}
int main() {
  setup({320, 240, 1.85, .99, .14, 47, true});
  for (int frame = 0; frame < 105; frame++) {
    phase = frame / 105.;
    yawAngle = tau * phase - .94;
    fill(depth.begin(), depth.end(), -100);
    auto put = [&](int x, int y, int c) {
      if (x >= 0 && x < width && y >= 0 && y < 240)
        pixels[y * width + x] = rgb(c);
    };
    for (int y = 0; y < 240; y++)
      for (int x = 0; x < width; x++) {
        double h = y / 153.;
        Vec3 c = Vec3{9, 3, 54} + Vec3{39, 48, 143} * h +
                 Vec3{133, 36, 0} * pow(h, 4);
        if (y > 151) {
          double z = 640. / (y - 138), u = (x - 160) * z / 320;
          c = rgb((int(floor(u)) + int(z)) % 2 ? 0x38369a : 0x151450);
          if (z - floor(z) < .045 || u - floor(u) < .027)
            c = rgb(0x5674dc);
          if (pow((x - 160) / 71., 2) + pow((y - 206) / 12., 2) < 1)
            c = c * .5;
        }
        pixels[y * width + x] = c;
      }
    mt19937 gen(16);
    for (int j = 0; j < 85; j++) {
      int x = gen() % 320, y = gen() % 147,
          k = j % 8 ? 0 : int(2 + 2 * cos(tau * phase * 3 + j));
      for (int i = -k; i <= k; i++) {
        put(x + i, y, 0x82eaff);
        put(x, y + i, 0xa9dfff);
      }
      put(x, y, 0xffffff);
    }
    for (int j = 0; j < 2; j++)
      for (int i = 0; i < 75; i++) {
        int x = gen() % 320, h = 7 + gen() % (j ? 29 : 51);
        for (int y = 0; y < h; y++) {
          int r = (y + h / 6) % (h / 3 + 1);
          int w = (y + r) / 5;
          for (int u = -w; u <= w; u++)
            put(x + u, 152 - h + y,
                r < 3 && y > h / 6 ? 0x94bbff : (j ? 0x080c36 : 0x282479));
        }
      }
    for (int i = 0; i < 152; i++) {
      int x = (gen() % 320 + int(5 * sin(i + tau * phase)) + 320) % 320,
          y = (gen() % 240 + frame * 240 / 105) % 240;
      put(x, y, 0xffffff);
      if (i % 6 == 0) {
        put(x - 1, y, 0xccccff);
        put(x + 1, y, 0xffffff);
        put(x, y + 1, 0xccccff);
        put(x, y - 1, 0xffffff);
      }
    }
    scene();
    for (int i = 0; i < 320 * 240; i++) {
      auto p = pixels[i];
      int d[] = {-4, 2, 4, -2};
      for (double q : {p.x, p.y, p.z})
        putchar(clamp(int(q + d[i % 2 + (i / 320 % 2) * 2]), 0, 255) & 248);
    }
  }
  return fflush(stdout) || ferror(stdout);
}

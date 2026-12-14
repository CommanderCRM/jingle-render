#include "render.hpp"
int fur = 0x9295a3, pink = 0xff969f, white = 0xfff7eb, red = 0xe41437,
    gold = 0xffb521;
void scene() {
  Ring b;
  auto layer = [&](double y, double r, int k) {
    Ring c = ring({0, y, 0}, r, r, 64);
    join(b, c, k);
    b = c;
  };
  layer(-.27, 1.53, red);
  layer(-.23, 1.61, gold);
  layer(-.19, 1.62, gold);
  layer(-.07, 1.62, 0xbb1233);
  layer(-.045, 1.65, gold);
  layer(.01, 1.66, white);
  layer(.05, 1.59, 0xdaf6ff);
  layer(.05, 0, 0xdaf6ff);
  for (int i = 0; i < 32; i++) {
    double f = tau * i / 32;
    ball({1.618 * sin(f), -.129, 1.618 * cos(f)}, {.037, .04, .025}, gold, 6, 4,
         f);
  }
  vector<Vec3> tail;
  for (int i = 0; i <= 26; i++) {
    double f = i / 26., q = f * 3.55 - .25;
    tail.push_back({1.32 * sin(q) * (1 - pow(1 - f, 8)),
                    .142 + .24 * pow(1 - f, 7) - .058 * pow(f, 3),
                    -1.22 * cos(q) + .81 * pow(1 - f, 7)});
  }
  tube(tail, .091, .022, 0xf08d99, 10);
  ball({0, .91, -.12}, {.76, .91, .72}, fur, 16, 10);
  ball({0, .88, .237}, {.57, .745, .46}, 0xe7dede, 14);
  for (int s : {-1, 1}) {
    ball({s * .524, .525, -.06}, {.382, .46, .51}, 0x858995);
    ball({s * .495, .193, .365}, {.25, .148, .405}, pink, 10, 6, s * .23);
    for (int j = -1; j <= 1; j++)
      ball({s * .56 + j * .102, .159, .696 - j * s * .026}, {.069, .079, .12},
           0xffa6a6, 8, 6, s * .23);
  }
  ball({0, 2.035, .166}, {.87, .762, .76}, fur, 16, 11);
  for (int s : {-1, 1}) {
    double f = s * .52;
    ball({s * .755, 2.485, .052}, {.412, .453, .18}, 0x808494, 14, 9, f);
    ball({s * .807, 2.49, .149}, {.314, .35, .105}, 0xf78594, 14, 8, f);
    ball({s * .535, 1.901, .695}, {.122, .058, .035}, 0xed969c, 10, 6, f);
    ball({s * .417, 2.153, .81}, {.128, .155, .097}, 0x110e1a, 14, 10, f);
    ball({s * .45 - .026, 2.205, .884 + s * .013}, {.04, .043, .033}, 0xffffff,
         9, 6);
  }
  ball({0, 1.995, .772}, {.49, .393, .579}, 0xb3b2b9, 12, 8, 0, .17);
  for (int s : {-1, 1}) {
    ball({s * .158, 1.802, 1.074}, {.251, .201, .27}, 0xf0e3db, 12, 7);
    for (int j = -1; j <= 1; j++)
      tube({{s * .31, 1.81 + j * .046, 1.228},
            {s * .676, 1.82 + j * .11, 1.28},
            {s * (.99 - .06 * abs(j)), 1.79 + .2 * j, 1.26}},
           .012, .005, 0x514156, 5);
    ball({s * .508, 1.196, .51}, {.199, .204, .432}, fur, 10, 7, -s * .44,
         .448);
    ball({s * .333, 1.093, .893}, {.153, .147, .147}, pink, 10, 7);
  }
  ball({0, 1.952, 1.343}, {.143, .106, .102}, 0xf86a80, 10, 6);
  ball({-.04, 2, 1.414}, {.032, .018, .02}, white, 7, 5);
  Vec3 o = {0, 1.065, .97};
  for (int i = 0; i < 10; i++) {
    auto star = [&](int j) {
      double f = tau * j / 10;
      return o + Vec3{sin(f), cos(f), 0} * (j % 2 ? .207 : .406);
    };
    tri(star(i), star(i + 1), o + Vec3{0, 0, .147},
        i % 2 ? 0xffb000 : 0xffdd38);
    tri(star(i), star(i + 1), o - Vec3{0, 0, .12}, gold);
  }
  b.clear();
  auto hat = [&](double x, double y, double z, double r, double ang, int k) {
    Ring c = ring({x, y, z}, r, r * .94, 16, 0, ang);
    join(b, c, k);
    b = c;
  };
  hat(0, 2.56, .12, .665, 0, red);
  hat(.03, 2.97, .1, .547, .13, red);
  hat(.14, 3.257, .09, .392, .47, red);
  hat(.336, 3.394, .08, .28, 1.07, red);
  hat(.554, 3.418, .102, .208, 1.69, red);
  hat(.76, 3.31, .16, .133, 2.22, red);
  hat(.886, 3.093, .247, .057, 2.58, red);
  b.clear();
  hat(0, 2.524, .13, .66, 0, white);
  hat(0, 2.589, .13, .762, 0, white);
  hat(0, 2.763, .13, .746, 0, white);
  hat(0, 2.835, .13, .635, 0, white);
  ball({.903, 3.057, .26}, {.215, .218, .209}, white, 11, 7);
}
int main() {
  setup({2160, 2160, 1.53, .9755, .22, 2160 / 4.96, false});
  vector<unsigned char> data(width * width * 3);
  for (int frame = 0; frame < 210; frame++) {
    phase = frame / 210.;
    yawAngle = tau * phase - .74;
    fill(depth.begin(), depth.end(), -100);
    for (int y = 0; y < width; y++)
      for (int x = 0; x < width; x++) {
        double u = x * 1. / width - .5, v = y * 1. / width - .58;
        pixels[y * width + x] =
            Vec3{6, 15, 44} + Vec3{12, 117, 127} * exp(-5.4 * (u * u + v * v)) +
            Vec3{7, 18, 24} * max(0., v * 2);
      }
    mt19937 gen(345);
    auto randf = [&]() { return gen() / 4294967296.; };
    for (int j = 0; j < 175; j++) {
      double X = width * (randf() + .016 * sin(tau * phase + j)),
             Y = width * fmod(randf() + phase, 1.),
             r = width * (.00085 + .003 * pow(randf(), 3)),
             l = .24 + .72 * randf();
      bool star = j % 12 == 0;
      if (star) {
        r = width * (.009 + .01 * randf()) *
            (.78 + .22 * cos(3 * tau * phase + j));
        l = 1;
      }
      for (int y = max(0, int(Y - r)); y < min(double(width), Y + r); y++)
        for (int x = max(0, int(X - r)); x < min(double(width), X + r); x++) {
          double u = abs(x - X) / r, v = abs(y - Y) / r;
          if (star ? sqrt(u) + sqrt(v) < 1 : u * u + v * v < 1)
            pixels[y * width + x] =
                pixels[y * width + x] * (1 - l) +
                (star ? Vec3{255, 232, 153} : Vec3{219, 251, 255}) * l;
        }
    }
    scene();
    int i = 0;
    for (auto p : pixels)
      for (double q : {p.x, p.y, p.z})
        data[i++] = clamp(q, 0., 255.);
    fwrite(data.data(), 1, data.size(), stdout);
  }
  return fflush(stdout) || ferror(stdout);
}

#include <math.h>
#include "ray.h"

struct Vec3 v_make(double x, double y, double z) {
  struct Vec3 r;
  r.x = x;
  r.y = y;
  r.z = z;
  return r;
}

struct Vec3 v_add(struct Vec3 a, struct Vec3 b) {
  struct Vec3 r;
  r.x = a.x + b.x;
  r.y = a.y + b.y;
  r.z = a.z + b.z;
  return r;
}

struct Vec3 v_sub(struct Vec3 a, struct Vec3 b) {
  struct Vec3 r;
  r.x = a.x - b.x;
  r.y = a.y - b.y;
  r.z = a.z - b.z;
  return r;
}

struct Vec3 v_mul(struct Vec3 a, double s) {
  struct Vec3 r;
  r.x = a.x * s;
  r.y = a.y * s;
  r.z = a.z * s;
  return r;
}

struct Vec3 v_div(struct Vec3 a, double s) {
  struct Vec3 r;
  double inv = 1.0 / s;
  r.x = a.x * inv;
  r.y = a.y * inv;
  r.z = a.z * inv;
  return r;
}

struct Vec3 v_neg(struct Vec3 a) {
  struct Vec3 r;
  r.x = -a.x;
  r.y = -a.y;
  r.z = -a.z;
  return r;
}

struct Vec3 v_hadamard(struct Vec3 a, struct Vec3 b) {
  struct Vec3 r;
  r.x = a.x * b.x;
  r.y = a.y * b.y;
  r.z = a.z * b.z;
  return r;
}

struct Vec3 v_cross(struct Vec3 a, struct Vec3 b) {
  struct Vec3 r;
  r.x = a.y * b.z - a.z * b.y;
  r.y = a.z * b.x - a.x * b.z;
  r.z = a.x * b.y - a.y * b.x;
  return r;
}

double v_dot(struct Vec3 a, struct Vec3 b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

double v_len2(struct Vec3 a) {
  return v_dot(a, a);
}

double v_len(struct Vec3 a) {
  return sqrt(v_len2(a));
}

struct Vec3 v_norm(struct Vec3 a) {
  double l = v_len(a);
  if (l < 1e-12) {
    return v_make(0.0, 0.0, 0.0);
  }
  return v_div(a, l);
}

struct Vec3 v_reflect(struct Vec3 d, struct Vec3 n) {
  double k = 2.0 * v_dot(d, n);
  return v_sub(d, v_mul(n, k));
}

struct Vec3 v_lerp(struct Vec3 a, struct Vec3 b, double t) {
  struct Vec3 r;
  r.x = a.x + (b.x - a.x) * t;
  r.y = a.y + (b.y - a.y) * t;
  r.z = a.z + (b.z - a.z) * t;
  return r;
}

struct Vec3 v_min(struct Vec3 a, struct Vec3 b) {
  struct Vec3 r;
  r.x = min_d(a.x, b.x);
  r.y = min_d(a.y, b.y);
  r.z = min_d(a.z, b.z);
  return r;
}

struct Vec3 v_max(struct Vec3 a, struct Vec3 b) {
  struct Vec3 r;
  r.x = max_d(a.x, b.x);
  r.y = max_d(a.y, b.y);
  r.z = max_d(a.z, b.z);
  return r;
}

double v_dist(struct Vec3 a, struct Vec3 b) {
  return v_len(v_sub(a, b));
}

double v_maxcomp(struct Vec3 a) {
  double m = a.x;
  if (a.y > m) m = a.y;
  if (a.z > m) m = a.z;
  return m;
}

double v_mincomp(struct Vec3 a) {
  double m = a.x;
  if (a.y < m) m = a.y;
  if (a.z < m) m = a.z;
  return m;
}

int v_near_zero(struct Vec3 a) {
  return v_len2(a) < 1e-18;
}

struct Color c_make(double r, double g, double b) {
  struct Color c;
  c.r = r;
  c.g = g;
  c.b = b;
  return c;
}

struct Color c_add(struct Color a, struct Color b) {
  return c_make(a.r + b.r, a.g + b.g, a.b + b.b);
}

struct Color c_mul(struct Color a, double s) {
  return c_make(a.r * s, a.g * s, a.b * s);
}

struct Color c_hadamard(struct Color a, struct Color b) {
  return c_make(a.r * b.r, a.g * b.g, a.b * b.b);
}

struct Color c_scale(struct Color a, struct Color b) {
  return c_hadamard(a, b);
}

struct Color c_mix(struct Color a, struct Color b, double t) {
  double u = 1.0 - t;
  return c_make(a.r * u + b.r * t,
                a.g * u + b.g * t,
                a.b * u + b.b * t);
}

struct Color c_clamp(struct Color a) {
  return c_make(clamp_d(a.r, 0.0, 1.0),
                clamp_d(a.g, 0.0, 1.0),
                clamp_d(a.b, 0.0, 1.0));
}

double c_luma(struct Color a) {
  return 0.2126 * a.r + 0.7152 * a.g + 0.0722 * a.b;
}

double clamp_d(double x, double lo, double hi) {
  if (x < lo) return lo;
  if (x > hi) return hi;
  return x;
}

double max_d(double a, double b) {
  if (a > b) return a;
  return b;
}

double min_d(double a, double b) {
  if (a < b) return a;
  return b;
}

double smoothstep_d(double a, double b, double x) {
  if (a == b) return 0.0;
  double t = clamp_d((x - a) / (b - a), 0.0, 1.0);
  return t * t * (3.0 - 2.0 * t);
}

struct Material mat_make(struct Color base, double ambient, double diffuse,
                         double specular, double shininess, double reflect) {
  struct Material m;
  m.base = base;
  m.ambient = ambient;
  m.diffuse = diffuse;
  m.specular = specular;
  m.shininess = shininess;
  m.reflect = reflect;
  m.checker = 0;
  m.check_scale = 1.0;
  m.alt = base;
  return m;
}

struct Material mat_checker(struct Color a, struct Color b, double scale,
                            double ambient, double diffuse, double specular,
                            double shininess, double reflect) {
  struct Material m;
  m.base = a;
  m.alt = b;
  m.ambient = ambient;
  m.diffuse = diffuse;
  m.specular = specular;
  m.shininess = shininess;
  m.reflect = reflect;
  m.checker = 1;
  m.check_scale = scale;
  return m;
}

static double floor_d(double x) {
  double f = (double)(int)x;
  if (x < 0.0 && f != x) f = f - 1.0;
  return f;
}

static int parity_of_cell(double x, double y, double z) {
  int ix = (int)floor_d(x);
  int iy = (int)floor_d(y);
  int iz = (int)floor_d(z);
  int p = (ix + iy + iz) & 1;
  if (p < 0) p = -p;
  return p & 1;
}

struct Material mat_apply_checker(struct Material m, struct Vec3 p) {
  if (m.checker == 1) {
    double s = m.check_scale;
    int pv = parity_of_cell(p.x * s, p.y * s, p.z * s);
    if (pv == 1) {
      m.base = m.alt;
    } else {
      m.base = m.base;
    }
  }
  return m;
}

struct Ray ray_make(struct Vec3 o, struct Vec3 d) {
  struct Ray r;
  r.o = o;
  r.d = d;
  return r;
}

struct Vec3 ray_at(struct Ray r, double t) {
  return v_add(r.o, v_mul(r.d, t));
}

int sphere_intersect(struct Sphere s, struct Ray r, double tmin, double tmax,
                     double *tout, struct Vec3 *nout) {
  struct Vec3 oc = v_sub(r.o, s.center);
  double a = v_dot(r.d, r.d);
  double b = 2.0 * v_dot(oc, r.d);
  double c = v_dot(oc, oc) - s.radius * s.radius;
  double disc = b * b - 4.0 * a * c;
  if (disc < 0.0) return 0;
  double sd = sqrt(disc);
  double t0 = (-b - sd) / (2.0 * a);
  double t1 = (-b + sd) / (2.0 * a);
  double t = t0;
  if (t < tmin) t = t1;
  if (t < tmin || t > tmax) return 0;
  struct Vec3 p = ray_at(r, t);
  struct Vec3 n = v_norm(v_sub(p, s.center));
  *tout = t;
  *nout = n;
  return 1;
}

int plane_intersect(struct Plane p, struct Ray r, double tmin, double tmax,
                    double *tout, struct Vec3 *nout) {
  double denom = v_dot(r.d, p.normal);
  if (denom > -1e-10 && denom < 1e-10) return 0;
  double t = v_dot(v_sub(p.point, r.o), p.normal) / denom;
  if (t < tmin || t > tmax) return 0;
  struct Vec3 n = p.normal;
  if (denom > 0.0) n = v_neg(n);
  *tout = t;
  *nout = n;
  return 1;
}

int box_intersect(struct Box b, struct Ray r, double tmin, double tmax,
                  double *tout, struct Vec3 *nout) {
  double tx0 = (b.lo.x - r.o.x) / r.d.x;
  double tx1 = (b.hi.x - r.o.x) / r.d.x;
  double ty0 = (b.lo.y - r.o.y) / r.d.y;
  double ty1 = (b.hi.y - r.o.y) / r.d.y;
  double tz0 = (b.lo.z - r.o.z) / r.d.z;
  double tz1 = (b.hi.z - r.o.z) / r.d.z;
  double txn = min_d(tx0, tx1);
  double txf = max_d(tx0, tx1);
  double tyn = min_d(ty0, ty1);
  double tyf = max_d(ty0, ty1);
  double tzn = min_d(tz0, tz1);
  double tzf = max_d(tz0, tz1);
  double tn = max_d(max_d(txn, tyn), tzn);
  double tf = min_d(min_d(txf, tyf), tzf);
  if (tn > tf) return 0;
  double t = tn;
  if (t < tmin) t = tf;
  if (t < tmin || t > tmax) return 0;
  struct Vec3 p = ray_at(r, t);
  struct Vec3 n = v_make(0.0, 0.0, 0.0);
  double eps = 1e-6;
  if (p.x - b.lo.x < eps) n = v_make(-1.0, 0.0, 0.0);
  else if (b.hi.x - p.x < eps) n = v_make(1.0, 0.0, 0.0);
  else if (p.y - b.lo.y < eps) n = v_make(0.0, -1.0, 0.0);
  else if (b.hi.y - p.y < eps) n = v_make(0.0, 1.0, 0.0);
  else if (p.z - b.lo.z < eps) n = v_make(0.0, 0.0, -1.0);
  else n = v_make(0.0, 0.0, 1.0);
  if (v_dot(n, r.d) > 0.0) n = v_neg(n);
  *tout = t;
  *nout = n;
  return 1;
}

int triangle_intersect(struct Triangle tri, struct Ray r, double tmin,
                       double tmax, double *tout, struct Vec3 *nout) {
  struct Vec3 e1 = v_sub(tri.b, tri.a);
  struct Vec3 e2 = v_sub(tri.c, tri.a);
  struct Vec3 pv = v_cross(r.d, e2);
  double det = v_dot(e1, pv);
  if (det > -1e-10 && det < 1e-10) return 0;
  double inv = 1.0 / det;
  struct Vec3 tv = v_sub(r.o, tri.a);
  double u = v_dot(tv, pv) * inv;
  if (u < 0.0 || u > 1.0) return 0;
  struct Vec3 qv = v_cross(tv, e1);
  double v = v_dot(r.d, qv) * inv;
  if (v < 0.0 || u + v > 1.0) return 0;
  double t = v_dot(e2, qv) * inv;
  if (t < tmin || t > tmax) return 0;
  struct Vec3 n = tri.normal;
  if (v_dot(n, r.d) > 0.0) n = v_neg(n);
  *tout = t;
  *nout = n;
  return 1;
}

struct Camera camera_make(struct Vec3 eye, struct Vec3 target, struct Vec3 up,
                          double fov, int width, int height) {
  struct Camera c;
  c.eye = eye;
  c.target = target;
  c.up = up;
  c.fov = fov;
  c.width = width;
  c.height = height;
  return c;
}

struct Vec3 camera_ray_dir(struct Camera *cam, double u, double v) {
  struct Vec3 fwd = v_norm(v_sub(cam->target, cam->eye));
  struct Vec3 right = v_norm(v_cross(fwd, cam->up));
  struct Vec3 upv = v_cross(right, fwd);
  double aspect = (double)cam->width / (double)cam->height;
  double half = 0.5 * cam->fov * 3.14159265358979323846 / 180.0;
  double h = tan(half);
  double w = aspect * h;
  struct Vec3 dir = v_add(fwd, v_add(v_mul(right, u * w),
                                     v_mul(upv, v * h)));
  return v_norm(dir);
}

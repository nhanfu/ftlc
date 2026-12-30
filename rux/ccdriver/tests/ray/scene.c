#include <math.h>
#include <stdio.h>
#include "ray.h"

void scene_init(struct Scene *s) {
  s->nspheres = 0;
  s->nplanes = 0;
  s->nboxes = 0;
  s->ntriangles = 0;
  s->nlights = 0;
  s->sky_top = c_make(0.22, 0.42, 0.82);
  s->sky_bottom = c_make(0.82, 0.88, 0.96);
  s->ambient = c_make(0.10, 0.11, 0.14);
}

void scene_add_sphere(struct Scene *s, struct Vec3 c, double r, struct Material m) {
  if (s->nspheres >= MAX_SPHERES) return;
  int i = s->nspheres;
  s->spheres[i].center = c;
  s->spheres[i].radius = r;
  s->spheres[i].mat = m;
  s->nspheres++;
}

void scene_add_plane(struct Scene *s, struct Vec3 p, struct Vec3 n, struct Material m) {
  if (s->nplanes >= MAX_PLANES) return;
  int i = s->nplanes;
  s->planes[i].point = p;
  s->planes[i].normal = v_norm(n);
  s->planes[i].mat = m;
  s->nplanes++;
}

void scene_add_box(struct Scene *s, struct Vec3 lo, struct Vec3 hi, struct Material m) {
  if (s->nboxes >= MAX_BOXES) return;
  int i = s->nboxes;
  s->boxes[i].lo = lo;
  s->boxes[i].hi = hi;
  s->boxes[i].mat = m;
  s->nboxes++;
}

void scene_finalize_triangle(struct Triangle *t) {
  struct Vec3 e1 = v_sub(t->b, t->a);
  struct Vec3 e2 = v_sub(t->c, t->a);
  t->normal = v_norm(v_cross(e1, e2));
}

void scene_add_triangle(struct Scene *s, struct Vec3 a, struct Vec3 b,
                        struct Vec3 c, struct Material m) {
  if (s->ntriangles >= MAX_TRIANGLES) return;
  int i = s->ntriangles;
  s->triangles[i].a = a;
  s->triangles[i].b = b;
  s->triangles[i].c = c;
  s->triangles[i].mat = m;
  scene_finalize_triangle(&s->triangles[i]);
  s->ntriangles++;
}

void scene_add_light(struct Scene *s, struct Vec3 p, struct Color c, double intensity) {
  if (s->nlights >= MAX_LIGHTS) return;
  int i = s->nlights;
  s->lights[i].pos = p;
  s->lights[i].color = c;
  s->lights[i].intensity = intensity;
  s->nlights++;
}

static int scene_spheres(struct Scene *s, struct Ray r, double tmin, double tmax,
                         struct Hit *out) {
  int found = 0;
  double best = tmax;
  int i;
  for (i = 0; i < s->nspheres; i++) {
    double t = 0.0;
    struct Vec3 n = v_make(0.0, 0.0, 0.0);
    if (sphere_intersect(s->spheres[i], r, tmin, best, &t, &n) == 1) {
      best = t;
      out->hit = 1;
      out->t = t;
      out->p = ray_at(r, t);
      out->n = n;
      out->mat = mat_apply_checker(s->spheres[i].mat, out->p);
      found = 1;
    }
  }
  return found;
}

static int scene_planes(struct Scene *s, struct Ray r, double tmin, double tmax,
                        struct Hit *out) {
  int found = 0;
  double best = tmax;
  int i;
  for (i = 0; i < s->nplanes; i++) {
    double t = 0.0;
    struct Vec3 n = v_make(0.0, 0.0, 0.0);
    if (plane_intersect(s->planes[i], r, tmin, best, &t, &n) == 1) {
      best = t;
      out->hit = 1;
      out->t = t;
      out->p = ray_at(r, t);
      out->n = n;
      out->mat = mat_apply_checker(s->planes[i].mat, out->p);
      found = 1;
    }
  }
  return found;
}

static int scene_boxes(struct Scene *s, struct Ray r, double tmin, double tmax,
                       struct Hit *out) {
  int found = 0;
  double best = tmax;
  int i;
  for (i = 0; i < s->nboxes; i++) {
    double t = 0.0;
    struct Vec3 n = v_make(0.0, 0.0, 0.0);
    if (box_intersect(s->boxes[i], r, tmin, best, &t, &n) == 1) {
      best = t;
      out->hit = 1;
      out->t = t;
      out->p = ray_at(r, t);
      out->n = n;
      out->mat = mat_apply_checker(s->boxes[i].mat, out->p);
      found = 1;
    }
  }
  return found;
}

static int scene_triangles(struct Scene *s, struct Ray r, double tmin, double tmax,
                           struct Hit *out) {
  int found = 0;
  double best = tmax;
  int i;
  for (i = 0; i < s->ntriangles; i++) {
    double t = 0.0;
    struct Vec3 n = v_make(0.0, 0.0, 0.0);
    if (triangle_intersect(s->triangles[i], r, tmin, best, &t, &n) == 1) {
      best = t;
      out->hit = 1;
      out->t = t;
      out->p = ray_at(r, t);
      out->n = n;
      out->mat = s->triangles[i].mat;
      found = 1;
    }
  }
  return found;
}

int scene_intersect(struct Scene *s, struct Ray r, double tmin, double tmax,
                    struct Hit *out) {
  struct Hit tmp;
  int any = 0;
  struct Hit best;
  best.hit = 0;
  best.t = tmax;
  best.p = v_make(0.0, 0.0, 0.0);
  best.n = v_make(0.0, 1.0, 0.0);
  best.mat = mat_make(c_make(0.0, 0.0, 0.0), 0.0, 0.0, 0.0, 1.0, 0.0);
  tmp = best;
  if (scene_spheres(s, r, tmin, best.t, &tmp) == 1) {
    best = tmp;
    any = 1;
  }
  tmp = best;
  if (scene_planes(s, r, tmin, best.t, &tmp) == 1) {
    best = tmp;
    any = 1;
  }
  tmp = best;
  if (scene_boxes(s, r, tmin, best.t, &tmp) == 1) {
    best = tmp;
    any = 1;
  }
  tmp = best;
  if (scene_triangles(s, r, tmin, best.t, &tmp) == 1) {
    best = tmp;
    any = 1;
  }
  if (any == 1) {
    *out = best;
    return 1;
  }
  out->hit = 0;
  return 0;
}

static double sky_mix_factor(double y) {
  double t = clamp_d(y * 0.5 + 0.5, 0.0, 1.0);
  return smoothstep_d(0.0, 1.0, t);
}

struct Color scene_sky(struct Scene *s, struct Ray r) {
  struct Vec3 d = v_norm(r.d);
  double t = sky_mix_factor(d.y);
  struct Color c = c_mix(s->sky_bottom, s->sky_top, t);
  double sun = max_d(0.0, v_dot(d, v_norm(v_make(-0.45, 0.65, 0.6))));
  double glow = sun * sun * sun * sun * 0.22;
  c = c_add(c, c_make(glow, glow * 0.92, glow * 0.72));
  return c;
}

static int sphere_occluded(struct Scene *s, struct Ray shadow, double maxt) {
  int i;
  for (i = 0; i < s->nspheres; i++) {
    double t = 0.0;
    struct Vec3 n = v_make(0.0, 0.0, 0.0);
    if (sphere_intersect(s->spheres[i], shadow, 0.001, maxt, &t, &n) == 1) {
      return 1;
    }
  }
  return 0;
}

static int plane_occluded(struct Scene *s, struct Ray shadow, double maxt) {
  int i;
  for (i = 0; i < s->nplanes; i++) {
    double t = 0.0;
    struct Vec3 n = v_make(0.0, 0.0, 0.0);
    if (plane_intersect(s->planes[i], shadow, 0.001, maxt, &t, &n) == 1) {
      return 1;
    }
  }
  return 0;
}

static int box_occluded(struct Scene *s, struct Ray shadow, double maxt) {
  int i;
  for (i = 0; i < s->nboxes; i++) {
    double t = 0.0;
    struct Vec3 n = v_make(0.0, 0.0, 0.0);
    if (box_intersect(s->boxes[i], shadow, 0.001, maxt, &t, &n) == 1) {
      return 1;
    }
  }
  return 0;
}

static int triangle_occluded(struct Scene *s, struct Ray shadow, double maxt) {
  int i;
  for (i = 0; i < s->ntriangles; i++) {
    double t = 0.0;
    struct Vec3 n = v_make(0.0, 0.0, 0.0);
    if (triangle_intersect(s->triangles[i], shadow, 0.001, maxt, &t, &n) == 1) {
      return 1;
    }
  }
  return 0;
}

static int scene_occluded(struct Scene *s, struct Vec3 p, struct Vec3 dir, double dist) {
  struct Ray shadow = ray_make(v_add(p, v_mul(dir, 0.002)), dir);
  if (sphere_occluded(s, shadow, dist) == 1) return 1;
  if (plane_occluded(s, shadow, dist) == 1) return 1;
  if (box_occluded(s, shadow, dist) == 1) return 1;
  if (triangle_occluded(s, shadow, dist) == 1) return 1;
  return 0;
}

struct Color shade_direct(struct Scene *s, struct Hit *h, struct Ray r) {
  struct Color base = c_hadamard(s->ambient, h->mat.base);
  struct Color total = base;
  double ambient_scale = h->mat.ambient;
  total = c_add(total, c_mul(c_hadamard(s->ambient, h->mat.base), ambient_scale));
  int li;
  for (li = 0; li < s->nlights; li++) {
    struct Light *light = &s->lights[li];
    struct Vec3 to_light = v_sub(light->pos, h->p);
    double dist = v_len(to_light);
    if (dist < 1e-9) continue;
    struct Vec3 ldir = v_div(to_light, dist);
    int occluded = scene_occluded(s, h->p, ldir, dist - 0.002);
    if (occluded == 1) continue;
    double ndotl = v_dot(h->n, ldir);
    if (ndotl < 0.0) ndotl = 0.0;
    struct Color lc = c_mul(light->color, light->intensity);
    double attenuation = 1.0 / (1.0 + 0.08 * dist + 0.015 * dist * dist);
    struct Color diff = c_mul(c_hadamard(h->mat.base, lc),
                              ndotl * h->mat.diffuse * attenuation);
    total = c_add(total, diff);
    if (ndotl > 0.0) {
      struct Vec3 vdir = v_neg(r.d);
      struct Vec3 hvec = v_norm(v_add(ldir, vdir));
      double ndoth = v_dot(h->n, hvec);
      if (ndoth > 0.0) {
        double spec = ndoth;
        int e;
        for (e = 1; e < (int)h->mat.shininess; e++) spec = spec * ndoth;
        if (spec < 0.0) spec = 0.0;
        struct Color sp = c_mul(lc, spec * h->mat.specular * attenuation);
        total = c_add(total, sp);
      }
    }
  }
  return total;
}

static struct Color material_emission(struct Hit *h) {
  double glow = h->mat.reflect * 0.04;
  if (h->mat.checker == 1) {
    return c_mul(h->mat.base, glow);
  }
  return c_mul(h->mat.base, glow * 0.5);
}

struct Color trace_ray(struct Scene *s, struct Ray r, int depth) {
  struct Hit h;
  h.hit = 0;
  if (depth <= 0) {
    return scene_sky(s, r);
  }
  if (scene_intersect(s, r, 0.001, 1000.0, &h) == 0) {
    return scene_sky(s, r);
  }
  struct Color direct = shade_direct(s, &h, r);
  struct Color emis = material_emission(&h);
  struct Color result = c_add(direct, emis);
  double refl = h.mat.reflect;
  if (refl > 0.0 && depth > 1) {
    struct Vec3 q = v_norm(v_add(h.p, v_mul(h.n, 0.002)));
    struct Vec3 rd = v_norm(v_reflect(r.d, h.n));
    double fresnel = 1.0;
    double ndotv = -v_dot(r.d, h.n);
    if (ndotv < 0.0) ndotv = 0.0;
    double om = 1.0 - ndotv;
    if (om > 0.0) {
      double f = om * om * om;
      fresnel = 0.04 + 0.96 * f;
    }
    struct Color reflected = trace_ray(s, ray_make(q, rd), depth - 1);
    if (refl > 0.5) {
      result = c_add(c_mul(result, 1.0 - refl), c_mul(reflected, refl * fresnel));
    } else {
      result = c_add(result, c_mul(reflected, refl * fresnel));
    }
  }
  return c_clamp(result);
}

static int quantize(double x) {
  double v = floor(x * 255.0 + 0.5);
  if (v < 0.0) v = 0.0;
  if (v > 255.0) v = 255.0;
  return (int)v;
}

struct Color render_at(struct Scene *s, struct Camera *cam, int px, int py) {
  double u = ((double)px + 0.5) / (double)cam->width * 2.0 - 1.0;
  double v = 1.0 - ((double)py + 0.5) / (double)cam->height * 2.0;
  struct Vec3 dir = camera_ray_dir(cam, u, v);
  struct Ray ray = ray_make(cam->eye, dir);
  struct Color c = trace_ray(s, ray, MAX_DEPTH);
  return c_clamp(c);
}

void render_image(struct Scene *s, struct Camera *cam, int *buffer) {
  int y;
  int x;
  for (y = 0; y < cam->height; y++) {
    for (x = 0; x < cam->width; x++) {
      struct Color c = render_at(s, cam, x, y);
      int idx = (y * cam->width + x) * 3;
      buffer[idx] = quantize(c.r);
      buffer[idx + 1] = quantize(c.g);
      buffer[idx + 2] = quantize(c.b);
    }
  }
}

int image_checksum(int *buf, int count) {
  long sum = 0;
  int i;
  for (i = 0; i < count; i++) {
    sum = sum * 31L + (long)buf[i];
    sum = sum & 2147483647L;
  }
  return (int)sum;
}

int count_bright_pixels(int *buf, int count, int threshold) {
  int n = count / 3;
  int count_high = 0;
  int i;
  for (i = 0; i < n; i++) {
    int r = buf[i * 3];
    int g = buf[i * 3 + 1];
    int b = buf[i * 3 + 2];
    int l = (r * 3 + g * 6 + b) / 10;
    if (l >= threshold) count_high++;
  }
  return count_high;
}

void print_scene_stats(struct Scene *s) {
  printf("scene spheres=%d planes=%d boxes=%d triangles=%d lights=%d\n",
         s->nspheres, s->nplanes, s->nboxes, s->ntriangles, s->nlights);
}

void build_scene(struct Scene *s) {
  scene_init(s);
  struct Material floor_mat = mat_checker(c_make(0.82, 0.84, 0.88),
                                          c_make(0.18, 0.20, 0.26),
                                          1.0, 0.16, 0.78, 0.18, 32.0, 0.14);
  scene_add_plane(s, v_make(0.0, -1.0, 0.0), v_make(0.0, 1.0, 0.0), floor_mat);
  struct Material back_mat = mat_make(c_make(0.66, 0.38, 0.26),
                                      0.15, 0.72, 0.10, 16.0, 0.05);
  scene_add_plane(s, v_make(0.0, 0.0, -3.2), v_make(0.0, 0.0, 1.0), back_mat);
  struct Material red = mat_make(c_make(0.92, 0.16, 0.18),
                                 0.18, 0.86, 0.55, 64.0, 0.32);
  scene_add_sphere(s, v_make(-1.55, -0.05, 0.1), 0.95, red);
  struct Material blue = mat_make(c_make(0.15, 0.42, 0.94),
                                  0.16, 0.80, 0.62, 96.0, 0.48);
  scene_add_sphere(s, v_make(0.35, -0.15, -0.4), 0.85, blue);
  struct Material gold = mat_make(c_make(0.95, 0.72, 0.24),
                                  0.18, 0.75, 0.80, 48.0, 0.65);
  scene_add_sphere(s, v_make(1.85, -0.45, 0.55), 0.55, gold);
  struct Material green = mat_make(c_make(0.22, 0.74, 0.35),
                                   0.14, 0.78, 0.40, 40.0, 0.20);
  scene_add_sphere(s, v_make(0.0, 0.65, -1.7), 0.35, green);
  struct Material cube = mat_checker(c_make(0.90, 0.86, 0.72),
                                     c_make(0.42, 0.36, 0.32),
                                     0.75, 0.17, 0.80, 0.25, 32.0, 0.18);
  scene_add_box(s, v_make(1.05, -1.0, -1.35), v_make(1.85, -0.35, -0.55), cube);
  struct Material pedestal = mat_make(c_make(0.58, 0.58, 0.64),
                                      0.15, 0.72, 0.22, 48.0, 0.12);
  scene_add_box(s, v_make(-2.45, -1.0, -1.65), v_make(-1.85, -0.55, -0.95), pedestal);
  struct Material pyramid1 = mat_make(c_make(0.88, 0.62, 0.35),
                                      0.15, 0.82, 0.35, 32.0, 0.10);
  struct Material pyramid2 = mat_make(c_make(0.72, 0.28, 0.82),
                                      0.15, 0.80, 0.35, 32.0, 0.24);
  struct Vec3 apex = v_make(-0.65, 0.65, 1.55);
  struct Vec3 base_a = v_make(-1.35, -1.0, 1.15);
  struct Vec3 base_b = v_make(0.05, -1.0, 1.15);
  struct Vec3 base_c = v_make(-0.65, -1.0, 2.05);
  scene_add_triangle(s, apex, base_a, base_b, pyramid1);
  scene_add_triangle(s, apex, base_b, base_c, pyramid1);
  scene_add_triangle(s, apex, base_c, base_a, pyramid1);
  scene_add_triangle(s, base_a, base_c, base_b, pyramid2);
  struct Vec3 apex2 = v_make(-2.15, -0.15, 0.55);
  struct Vec3 b2a = v_make(-2.65, -0.55, 0.25);
  struct Vec3 b2b = v_make(-1.65, -0.55, 0.25);
  struct Vec3 b2c = v_make(-2.15, -0.55, 0.95);
  scene_add_triangle(s, apex2, b2a, b2b, pyramid2);
  scene_add_triangle(s, apex2, b2b, b2c, pyramid2);
  scene_add_triangle(s, apex2, b2c, b2a, pyramid2);
  scene_add_light(s, v_make(-5.5, 7.5, 6.0), c_make(1.0, 0.96, 0.88), 1.25);
  scene_add_light(s, v_make(5.0, 3.5, 2.0), c_make(0.55, 0.68, 1.0), 0.55);
  scene_add_light(s, v_make(0.0, 6.0, -4.0), c_make(1.0, 0.72, 0.55), 0.45);
  scene_add_light(s, v_make(2.0, 0.2, 5.0), c_make(0.9, 0.95, 1.0), 0.30);
}

#include <stdio.h>
#include <stdlib.h>
#include "ray.h"

static int parse_size(int argc, char **argv, int fallback) {
  if (argc < 2) return fallback;
  int v = atoi(argv[1]);
  if (v < 8) return fallback;
  if (v > 320) return fallback;
  return v;
}

static void print_camera(struct Camera *cam) {
  printf("camera eye=(%.2f,%.2f,%.2f) target=(%.2f,%.2f,%.2f) fov=%.1f\n",
         cam->eye.x, cam->eye.y, cam->eye.z,
         cam->target.x, cam->target.y, cam->target.z,
         cam->fov);
}

static void render_small_probe(struct Scene *s, struct Camera *cam) {
  int probes[5][2];
  probes[0][0] = cam->width / 2;
  probes[0][1] = cam->height / 2;
  probes[1][0] = 4;
  probes[1][1] = 4;
  probes[2][0] = cam->width - 5;
  probes[2][1] = 4;
  probes[3][0] = 4;
  probes[3][1] = cam->height - 5;
  probes[4][0] = cam->width - 5;
  probes[4][1] = cam->height - 5;
  int i;
  for (i = 0; i < 5; i++) {
    struct Color c = render_at(s, cam, probes[i][0], probes[i][1]);
    printf("probe %d %d %.3f %.3f %.3f\n", probes[i][0], probes[i][1],
           c.r, c.g, c.b);
  }
}

static void trace_bounce_samples(struct Scene *s) {
  struct Ray r1 = ray_make(v_make(-4.0, 2.5, 5.0), v_norm(v_make(-0.8, -0.6, -1.0)));
  struct Color c1 = trace_ray(s, r1, MAX_DEPTH);
  printf("bounce1 %.4f %.4f %.4f\n", c1.r, c1.g, c1.b);
  struct Ray r2 = ray_make(v_make(4.5, 3.0, 4.5), v_norm(v_make(0.55, -0.75, -1.0)));
  struct Color c2 = trace_ray(s, r2, MAX_DEPTH);
  printf("bounce2 %.4f %.4f %.4f\n", c2.r, c2.g, c2.b);
  struct Ray r3 = ray_make(v_make(0.0, 1.0, 8.0), v_norm(v_make(0.0, 0.05, -1.0)));
  struct Color c3 = trace_ray(s, r3, MAX_DEPTH);
  printf("bounce3 %.4f %.4f %.4f\n", c3.r, c3.g, c3.b);
}

static void verify_vec_math(void) {
  struct Vec3 a = v_make(1.0, 2.0, 3.0);
  struct Vec3 b = v_make(-2.0, 0.5, 4.0);
  struct Vec3 c = v_cross(a, b);
  double d = v_dot(a, b);
  struct Vec3 n = v_norm(a);
  printf("vec cross=%.2f,%.2f,%.2f dot=%.2f len=%.5f\n",
         c.x, c.y, c.z, d, v_len(a));
  printf("vec norm=%.5f,%.5f,%.5f\n", n.x, n.y, n.z);
  struct Vec3 r = v_reflect(v_make(1.0, -1.0, 0.0), v_make(0.0, 1.0, 0.0));
  printf("vec reflect=%.2f,%.2f,%.2f\n", r.x, r.y, r.z);
}

static void verify_materials(void) {
  struct Material m = mat_checker(c_make(1.0, 1.0, 1.0),
                                 c_make(0.0, 0.0, 0.0),
                                 1.0, 0.2, 0.7, 0.3, 32.0, 0.25);
  struct Material a = mat_apply_checker(m, v_make(0.5, 0.5, 0.5));
  struct Material b = mat_apply_checker(m, v_make(1.5, 0.5, 0.5));
  printf("mat a=%.1f,%.1f,%.1f b=%.1f,%.1f,%.1f\n",
         a.base.r, a.base.g, a.base.b,
         b.base.r, b.base.g, b.base.b);
}

static struct Camera build_camera(int size) {
  int w = size;
  int h = (size * 3) / 4;
  if (h < 6) h = 6;
  return camera_make(v_make(0.15, 0.95, 6.3),
                     v_make(0.0, 0.05, -0.2),
                     v_make(0.0, 1.0, 0.0),
                     46.0, w, h);
}

int main(int argc, char **argv) {
  struct Scene scene;
  build_scene(&scene);
  print_scene_stats(&scene);
  verify_vec_math();
  verify_materials();
  int size = parse_size(argc, argv, 64);
  struct Camera cam = build_camera(size);
  print_camera(&cam);
  printf("grid %dx%d pixels=%d\n", cam.width, cam.height, cam.width * cam.height);
  trace_bounce_samples(&scene);
  render_small_probe(&scene, &cam);
  int count = cam.width * cam.height * 3;
  int *buffer = malloc((unsigned long)count * sizeof(int));
  if (buffer == 0) {
    printf("allocation failed\n");
    return 90;
  }
  render_image(&scene, &cam, buffer);
  int write_file = 0;
  if (argc > 2) write_file = 1;
  ray_report_image(buffer, cam.width, cam.height, write_file);
  write_ppm(buffer, cam.width, cam.height);
  free(buffer);
  return 0;
}

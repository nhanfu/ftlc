#ifndef RAY_H
#define RAY_H

#define MAX_SPHERES 16
#define MAX_PLANES 8
#define MAX_BOXES 8
#define MAX_TRIANGLES 12
#define MAX_LIGHTS 8
#define MAX_DEPTH 4

struct Vec3 {
  double x;
  double y;
  double z;
};

struct Ray {
  struct Vec3 o;
  struct Vec3 d;
};

struct Color {
  double r;
  double g;
  double b;
};

struct Material {
  struct Color base;
  double ambient;
  double diffuse;
  double specular;
  double shininess;
  double reflect;
  int checker;
  double check_scale;
  struct Color alt;
};

struct Sphere {
  struct Vec3 center;
  double radius;
  struct Material mat;
};

struct Plane {
  struct Vec3 point;
  struct Vec3 normal;
  struct Material mat;
};

struct Box {
  struct Vec3 lo;
  struct Vec3 hi;
  struct Material mat;
};

struct Triangle {
  struct Vec3 a;
  struct Vec3 b;
  struct Vec3 c;
  struct Vec3 normal;
  struct Material mat;
};

struct Light {
  struct Vec3 pos;
  struct Color color;
  double intensity;
};

struct Camera {
  struct Vec3 eye;
  struct Vec3 target;
  struct Vec3 up;
  double fov;
  int width;
  int height;
};

struct Scene {
  struct Sphere spheres[MAX_SPHERES];
  int nspheres;
  struct Plane planes[MAX_PLANES];
  int nplanes;
  struct Box boxes[MAX_BOXES];
  int nboxes;
  struct Triangle triangles[MAX_TRIANGLES];
  int ntriangles;
  struct Light lights[MAX_LIGHTS];
  int nlights;
  struct Color sky_top;
  struct Color sky_bottom;
  struct Color ambient;
};

struct Hit {
  int hit;
  double t;
  struct Vec3 p;
  struct Vec3 n;
  struct Material mat;
};

struct Vec3 v_make(double x, double y, double z);
struct Vec3 v_add(struct Vec3 a, struct Vec3 b);
struct Vec3 v_sub(struct Vec3 a, struct Vec3 b);
struct Vec3 v_mul(struct Vec3 a, double s);
struct Vec3 v_div(struct Vec3 a, double s);
struct Vec3 v_neg(struct Vec3 a);
struct Vec3 v_hadamard(struct Vec3 a, struct Vec3 b);
struct Vec3 v_cross(struct Vec3 a, struct Vec3 b);
struct Vec3 v_norm(struct Vec3 a);
struct Vec3 v_reflect(struct Vec3 d, struct Vec3 n);
struct Vec3 v_lerp(struct Vec3 a, struct Vec3 b, double t);
struct Vec3 v_min(struct Vec3 a, struct Vec3 b);
struct Vec3 v_max(struct Vec3 a, struct Vec3 b);
double v_dot(struct Vec3 a, struct Vec3 b);
double v_len2(struct Vec3 a);
double v_len(struct Vec3 a);
double v_dist(struct Vec3 a, struct Vec3 b);
double v_maxcomp(struct Vec3 a);
double v_mincomp(struct Vec3 a);
int v_near_zero(struct Vec3 a);
struct Color c_make(double r, double g, double b);
struct Color c_add(struct Color a, struct Color b);
struct Color c_mul(struct Color a, double s);
struct Color c_hadamard(struct Color a, struct Color b);
struct Color c_scale(struct Color a, struct Color b);
struct Color c_mix(struct Color a, struct Color b, double t);
struct Color c_clamp(struct Color a);
double c_luma(struct Color a);
double clamp_d(double x, double lo, double hi);
double max_d(double a, double b);
double min_d(double a, double b);
double smoothstep_d(double a, double b, double x);
struct Material mat_make(struct Color base, double ambient, double diffuse,
                         double specular, double shininess, double reflect);
struct Material mat_checker(struct Color a, struct Color b, double scale,
                            double ambient, double diffuse, double specular,
                            double shininess, double reflect);
struct Material mat_apply_checker(struct Material m, struct Vec3 p);
struct Ray ray_make(struct Vec3 o, struct Vec3 d);
struct Vec3 ray_at(struct Ray r, double t);
int sphere_intersect(struct Sphere s, struct Ray r, double tmin, double tmax,
                     double *tout, struct Vec3 *nout);
int plane_intersect(struct Plane p, struct Ray r, double tmin, double tmax,
                    double *tout, struct Vec3 *nout);
int box_intersect(struct Box b, struct Ray r, double tmin, double tmax,
                  double *tout, struct Vec3 *nout);
int triangle_intersect(struct Triangle tri, struct Ray r, double tmin,
                       double tmax, double *tout, struct Vec3 *nout);
void scene_init(struct Scene *s);
void scene_add_sphere(struct Scene *s, struct Vec3 c, double r, struct Material m);
void scene_add_plane(struct Scene *s, struct Vec3 p, struct Vec3 n, struct Material m);
void scene_add_box(struct Scene *s, struct Vec3 lo, struct Vec3 hi, struct Material m);
void scene_add_triangle(struct Scene *s, struct Vec3 a, struct Vec3 b,
                        struct Vec3 c, struct Material m);
void scene_add_light(struct Scene *s, struct Vec3 p, struct Color c, double intensity);
void scene_finalize_triangle(struct Triangle *t);
int scene_intersect(struct Scene *s, struct Ray r, double tmin, double tmax,
                    struct Hit *out);
struct Color scene_sky(struct Scene *s, struct Ray r);
struct Color shade_direct(struct Scene *s, struct Hit *h, struct Ray r);
struct Color trace_ray(struct Scene *s, struct Ray r, int depth);
void render_image(struct Scene *s, struct Camera *cam, int *buffer);
void write_ppm_header(int w, int h);
void write_ppm_pixel(int v);
void write_ppm_row(int *row, int w);
void write_ppm(int *buf, int w, int h);
void print_scene_stats(struct Scene *s);
struct Camera camera_make(struct Vec3 eye, struct Vec3 target, struct Vec3 up,
                          double fov, int width, int height);
struct Color render_at(struct Scene *s, struct Camera *cam, int px, int py);
struct Vec3 camera_ray_dir(struct Camera *cam, double u, double v);
void build_scene(struct Scene *s);
int image_checksum(int *buf, int count);
int count_bright_pixels(int *buf, int count, int threshold);
void render_ascii_preview(int *buf, int w, int h, int cols, int rows);
void render_channel_histogram(int *buf, int w, int h);
void ray_report_image(int *buf, int w, int h, int write_file);

#endif

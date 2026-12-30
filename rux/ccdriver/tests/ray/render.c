#include <stdio.h>
#include <stdlib.h>
#include "ray.h"

void write_ppm_header(int w, int h) {
  printf("P3\n");
  printf("# rux ray tracer text image\n");
  printf("%d %d\n", w, h);
  printf("255\n");
}

void write_ppm_pixel(int v) {
  printf("%d", v);
}

void write_ppm_row(int *row, int w) {
  int x;
  for (x = 0; x < w; x++) {
    if (x > 0) printf(" ");
    printf("%d %d %d", row[x * 3], row[x * 3 + 1], row[x * 3 + 2]);
  }
  printf("\n");
}

void write_ppm(int *buf, int w, int h) {
  write_ppm_header(w, h);
  int y;
  for (y = 0; y < h; y++) {
    write_ppm_row(buf + y * w * 3, w);
  }
}

static int file_write_ppm(const char *path, int *buf, int w, int h) {
  FILE *f = fopen(path, "w");
  if (f == 0) return 1;
  fprintf(f, "P3\n# rux ray tracer text image\n%d %d\n255\n", w, h);
  int y;
  for (y = 0; y < h; y++) {
    int x;
    for (x = 0; x < w; x++) {
      int idx = (y * w + x) * 3;
      if (x > 0) fputc(' ', f);
      fprintf(f, "%d %d %d", buf[idx], buf[idx + 1], buf[idx + 2]);
    }
    fputc('\n', f);
  }
  fclose(f);
  return 0;
}

static int luminance_of_pixel(int *buf, int idx) {
  int r = buf[idx * 3];
  int g = buf[idx * 3 + 1];
  int b = buf[idx * 3 + 2];
  return (r * 30 + g * 59 + b * 11) / 100;
}

static char ascii_char_for_level(int l) {
  if (l < 24) return ' ';
  if (l < 48) return '.';
  if (l < 72) return ':';
  if (l < 96) return '-';
  if (l < 120) return '=';
  if (l < 144) return '+';
  if (l < 168) return '*';
  if (l < 192) return '#';
  if (l < 216) return '%';
  return '@';
}

void render_ascii_preview(int *buf, int w, int h, int cols, int rows) {
  int ry;
  for (ry = 0; ry < rows; ry++) {
    int rx;
    for (rx = 0; rx < cols; rx++) {
      int x0 = (rx * w) / cols;
      int x1 = ((rx + 1) * w) / cols;
      int y0 = (ry * h) / rows;
      int y1 = ((ry + 1) * h) / rows;
      int sum = 0;
      int n = 0;
      int y;
      for (y = y0; y < y1; y++) {
        int x;
        for (x = x0; x < x1; x++) {
          sum += luminance_of_pixel(buf, y * w + x);
          n++;
        }
      }
      int avg = 0;
      if (n > 0) avg = sum / n;
      putchar(ascii_char_for_level(avg));
    }
    putchar('\n');
  }
}

void render_channel_histogram(int *buf, int w, int h) {
  int hist[8];
  int i;
  for (i = 0; i < 8; i++) hist[i] = 0;
  int n = w * h;
  int p;
  for (p = 0; p < n; p++) {
    int r = buf[p * 3];
    int g = buf[p * 3 + 1];
    int b = buf[p * 3 + 2];
    hist[r / 32]++;
    hist[g / 32]++;
    hist[b / 32]++;
  }
  printf("hist");
  for (i = 0; i < 8; i++) {
    printf(" %d", hist[i]);
  }
  printf("\n");
}

static int max_channel_value(int *buf, int count) {
  int m = 0;
  int i;
  for (i = 0; i < count; i++) {
    if (buf[i] > m) m = buf[i];
  }
  return m;
}

static int min_channel_value(int *buf, int count) {
  if (count <= 0) return 0;
  int m = buf[0];
  int i;
  for (i = 1; i < count; i++) {
    if (buf[i] < m) m = buf[i];
  }
  return m;
}

static double average_luma(int *buf, int w, int h) {
  int n = w * h;
  long sum = 0;
  int p;
  for (p = 0; p < n; p++) {
    int r = buf[p * 3];
    int g = buf[p * 3 + 1];
    int b = buf[p * 3 + 2];
    sum += (long)(r * 2126 + g * 7152 + b * 722) / 10000L;
  }
  if (n == 0) return 0.0;
  return (double)sum / (double)n;
}

static int count_red_dominant(int *buf, int w, int h) {
  int n = w * h;
  int p;
  int count = 0;
  for (p = 0; p < n; p++) {
    int r = buf[p * 3];
    int g = buf[p * 3 + 1];
    int b = buf[p * 3 + 2];
    if (r > g + 30 && r > b + 30) count++;
  }
  return count;
}

static int count_blue_dominant(int *buf, int w, int h) {
  int n = w * h;
  int p;
  int count = 0;
  for (p = 0; p < n; p++) {
    int r = buf[p * 3];
    int g = buf[p * 3 + 1];
    int b = buf[p * 3 + 2];
    if (b > r + 25 && b > g + 10) count++;
  }
  return count;
}

static int count_green_dominant(int *buf, int w, int h) {
  int n = w * h;
  int p;
  int count = 0;
  for (p = 0; p < n; p++) {
    int r = buf[p * 3];
    int g = buf[p * 3 + 1];
    int b = buf[p * 3 + 2];
    if (g > r + 20 && g > b + 10) count++;
  }
  return count;
}

static int edge_energy(int *buf, int w, int h) {
  int total = 0;
  int y;
  for (y = 0; y < h - 1; y++) {
    int x;
    for (x = 0; x < w - 1; x++) {
      int i0 = y * w + x;
      int i1 = i0 + 1;
      int i2 = i0 + w;
      int l0 = luminance_of_pixel(buf, i0);
      int l1 = luminance_of_pixel(buf, i1);
      int l2 = luminance_of_pixel(buf, i2);
      int d1 = l1 - l0;
      int d2 = l2 - l0;
      if (d1 < 0) d1 = -d1;
      if (d2 < 0) d2 = -d2;
      total += d1 + d2;
    }
  }
  return total;
}

void ray_report_image(int *buf, int w, int h, int write_file) {
  int count = w * h * 3;
  printf("image %dx%d channels=%d checksum=%d bright=%d\n",
         w, h, count, image_checksum(buf, count),
         count_bright_pixels(buf, count, 128));
  printf("channels min=%d max=%d luma=%.3f\n",
         min_channel_value(buf, count), max_channel_value(buf, count),
         average_luma(buf, w, h));
  printf("dominant red=%d green=%d blue=%d\n",
         count_red_dominant(buf, w, h),
         count_green_dominant(buf, w, h),
         count_blue_dominant(buf, w, h));
  printf("edge energy=%d\n", edge_energy(buf, w, h));
  render_channel_histogram(buf, w, h);
  render_ascii_preview(buf, w, h, 48, 24);
  if (write_file == 1) {
    int rc = file_write_ppm("/tmp/rux_ray_output.ppm", buf, w, h);
    if (rc == 0) printf("wrote /tmp/rux_ray_output.ppm\n");
    else printf("file write skipped\n");
  }
}

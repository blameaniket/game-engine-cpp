#ifndef MATH_H
#define MATH_H

#include <math.h>

#define PI 3.14159265358979323846f

struct vec2 {
    float x, y;
};

vec2 vec2_zero();
vec2 vec2_add(vec2 v1, vec2 v2);
vec2 vec2_subtract(vec2 v1, vec2 v2);
vec2 vec2_scale(vec2 v, float scale);
vec2 vec2_normalize(vec2 v);
float vec2_length(vec2 v);

struct vec3 {
    float x, y, z;
};

vec3 vec3_zero();
vec3 vec3_create(float x, float y, float z);
vec3 vec3_add(vec3 v1, vec3 v2);
vec3 vec3_subtract(vec3 v1, vec3 v2);
vec3 vec3_scale(vec3 v, float scale);
float vec3_length(vec3 v);
vec3 vec3_normalize(vec3 v);
vec3 vec3_cross_product(vec3 v1, vec3 v2);
float vec3_dot_product(vec3 v1, vec3 v2);

struct vec4 {
    float x, y, z, w;
};

struct mat4 {
    float m[16];
};

mat4 mat4_identity();
mat4 mat4_multiply(mat4 left, mat4 right);
mat4 mat4_translate(float x, float y, float z);
mat4 mat4_rotate_x(float angle_rad);
mat4 mat4_rotate_y(float angle_rad);
mat4 mat4_rotate_z(float angle_rad);
mat4 mat4_rotate(vec3 axis, float angle_rad);
mat4 mat4_scale(float x, float y, float z);
mat4 mat4_ortho(float left, float right, float bottom, float top, float near_plane, float far_plane);
mat4 mat4_perspective(float fov_rad, float aspect, float near_plane, float far_plane);
mat4 mat4_look_at(vec3 eye, vec3 target, vec3 up);

#endif // MATH_H

#include "math.h"
#include <string.h>

vec2 vec2_zero() {
    return (vec2){ 0.0f, 0.0f };
}

vec2 vec2_create(float x, float y) {
    return (vec2){ x, y };
}

vec2 vec2_add(vec2 v1, vec2 v2) {
    return (vec2){ v1.x + v2.x, v1.y + v2.y };
}

vec2 vec2_subtract(vec2 v1, vec2 v2) {
    return (vec2){ v1.x - v2.x, v1.y - v2.y };
}

vec2 vec2_scale(vec2 v, float scale) {
    return (vec2){ v.x * scale, v.y * scale };
}

float vec2_length(vec2 v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}

vec2 vec2_normalize(vec2 v) {
    float len = vec2_length(v);
    if (len > 0.000001f) {
        return (vec2){ v.x / len, v.y / len };
    }
    return (vec2){ 0.0f, 0.0f };
}

vec3 vec3_zero() {
    return (vec3){ 0.0f, 0.0f, 0.0f };
}

vec3 vec3_create(float x, float y, float z) {
    return (vec3){ x, y, z };
}

vec3 vec3_add(vec3 v1, vec3 v2) {
    return (vec3){ v1.x + v2.x, v1.y + v2.y, v1.z + v2.z };
}

vec3 vec3_subtract(vec3 v1, vec3 v2) {
    return (vec3){ v1.x - v2.x, v1.y - v2.y, v1.z - v2.z };
}

vec3 vec3_scale(vec3 v, float scale) {
    return (vec3){ v.x * scale, v.y * scale, v.z * scale };
}

float vec3_length(vec3 v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

vec3 vec3_normalize(vec3 v) {
    float len = vec3_length(v);
    if (len > 0.000001f) {
        return (vec3){ v.x / len, v.y / len, v.z / len };
    }
    return (vec3){ 0.0f, 0.0f, 0.0f };
}

vec3 vec3_cross_product(vec3 v1, vec3 v2) {
    return (vec3){
        v1.y * v2.z - v1.z * v2.y,
        v1.z * v2.x - v1.x * v2.z,
        v1.x * v2.y - v1.y * v2.x
    };
}

float vec3_dot_product(vec3 v1, vec3 v2) {
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

mat4 mat4_identity() {
    mat4 result = { 0 };
    result.m[0] = 1.0f;
    result.m[5] = 1.0f;
    result.m[10] = 1.0f;
    result.m[15] = 1.0f;
    return result;
}

// Column-major mat4 multiplication: result = left * right
mat4 mat4_multiply(mat4 left, mat4 right) {
    mat4 res = { 0 };
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            res.m[i + j * 4] =
                left.m[i + 0 * 4] * right.m[0 + j * 4] +
                left.m[i + 1 * 4] * right.m[1 + j * 4] +
                left.m[i + 2 * 4] * right.m[2 + j * 4] +
                left.m[i + 3 * 4] * right.m[3 + j * 4];
        }
    }
    return res;
}

mat4 mat4_translate(float x, float y, float z) {
    mat4 res = mat4_identity();
    res.m[12] = x;
    res.m[13] = y;
    res.m[14] = z;
    return res;
}

mat4 mat4_rotate_x(float angle_rad) {
    mat4 res = mat4_identity();
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    res.m[5] = c;
    res.m[6] = s;
    res.m[9] = -s;
    res.m[10] = c;
    return res;
}

mat4 mat4_rotate_y(float angle_rad) {
    mat4 res = mat4_identity();
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    res.m[0] = c;
    res.m[2] = -s;
    res.m[8] = s;
    res.m[10] = c;
    return res;
}

mat4 mat4_rotate_z(float angle_rad) {
    mat4 res = mat4_identity();
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    res.m[0] = c;
    res.m[1] = s;
    res.m[4] = -s;
    res.m[5] = c;
    return res;
}

mat4 mat4_rotate(vec3 axis, float angle_rad) {
    mat4 res = mat4_identity();
    axis = vec3_normalize(axis);
    float x = axis.x, y = axis.y, z = axis.z;
    float c = cosf(angle_rad);
    float s = sinf(angle_rad);
    float t = 1.0f - c;

    res.m[0] = t * x * x + c;
    res.m[1] = t * x * y + s * z;
    res.m[2] = t * x * z - s * y;

    res.m[4] = t * x * y - s * z;
    res.m[5] = t * y * y + c;
    res.m[6] = t * y * z + s * x;

    res.m[8] = t * x * z + s * y;
    res.m[9] = t * y * z - s * x;
    res.m[10] = t * z * z + c;

    return res;
}

mat4 mat4_scale(float x, float y, float z) {
    mat4 res = mat4_identity();
    res.m[0] = x;
    res.m[5] = y;
    res.m[10] = z;
    return res;
}

mat4 mat4_ortho(float left, float right, float bottom, float top, float near_plane, float far_plane) {
    mat4 res = mat4_identity();
    float rl = right - left;
    float tb = top - bottom;
    float fn = far_plane - near_plane;

    res.m[0] = 2.0f / rl;
    res.m[5] = 2.0f / tb;
    res.m[10] = -2.0f / fn;

    res.m[12] = -(right + left) / rl;
    res.m[13] = -(top + bottom) / tb;
    res.m[14] = -(far_plane + near_plane) / fn;

    return res;
}

mat4 mat4_perspective(float fov_rad, float aspect, float near_plane, float far_plane) {
    mat4 res = { 0 };
    float top = near_plane * tanf(fov_rad * 0.5f);
    float right = top * aspect;

    res.m[0] = near_plane / right;
    res.m[5] = near_plane / top;
    res.m[10] = -(far_plane + near_plane) / (far_plane - near_plane);
    res.m[11] = -1.0f;
    res.m[14] = -(2.0f * far_plane * near_plane) / (far_plane - near_plane);
    return res;
}

mat4 mat4_look_at(vec3 eye, vec3 target, vec3 up) {
    vec3 f = vec3_normalize(vec3_subtract(target, eye));
    vec3 r = vec3_normalize(vec3_cross_product(f, up));
    vec3 u = vec3_cross_product(r, f);

    mat4 res = mat4_identity();
    res.m[0] = r.x;
    res.m[4] = r.y;
    res.m[8] = r.z;

    res.m[1] = u.x;
    res.m[5] = u.y;
    res.m[9] = u.z;

    res.m[2] = -f.x;
    res.m[6] = -f.y;
    res.m[10] = -f.z;

    res.m[12] = -vec3_dot_product(r, eye);
    res.m[13] = -vec3_dot_product(u, eye);
    res.m[14] = vec3_dot_product(f, eye);

    return res;
}

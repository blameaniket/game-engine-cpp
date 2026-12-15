#ifndef COLOR_H
#define COLOR_H

struct Color {
    float r, g, b, a;
};

Color get_color(const char *hex_value);

#endif // COLOR_H

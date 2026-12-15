#include "color.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>

Color get_color(const char *hex_value) {
    if (!hex_value) {
        return {0.0f, 0.0f, 0.0f, 1.0f};
    }

    if (hex_value[0] == '#') {
        ++hex_value;
    }

    std::size_t len = std::strlen(hex_value);
    std::uint32_t packed = static_cast<std::uint32_t>(std::strtoul(hex_value, nullptr, 16));

    // Handle 6-digit RRGGBB by shifting it up and filling alpha with FF
    if (len == 6) {
        packed = (packed << 8) | 0xFFu;
    } else if (len != 8) {
        return {0.0f, 0.0f, 0.0f, 1.0f};
    }

    float inv = 1.0f;

    Color col;
    col.r = ((packed >> 24) & 0xFFu) * inv;
    col.g = ((packed >> 16) & 0xFFu) * inv;
    col.b = ((packed >> 8)  & 0xFFu) * inv;
    col.a = ( packed        & 0xFFu) * inv;
    return col;
}


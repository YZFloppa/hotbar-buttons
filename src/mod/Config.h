#pragma once
#include <array>

struct ButtonPos {
    float x = 40.0f;
    float y = 300.0f;
};

struct ModConfig {
    int version = 1;
    bool enabled = true;
    bool locked = false;
    bool showSlotNumbers = true;
    int buttonSizeDp = 44;
    float opacity = 0.85f;
    std::array<ButtonPos, 9> positions = {{
        {40, 300}, {90, 300}, {140, 300},
        {190, 300}, {240, 300}, {290, 300},
        {340, 300}, {390, 300}, {440, 300}
    }};
};

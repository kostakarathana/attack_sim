#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <array>

namespace sim {

using EntityID = uint32_t;
constexpr EntityID INVALID_ENTITY = 0;

struct Rect {
    float x, y, w, h;

    bool contains(float px, float py) const {
        return px >= x && px <= x + w && py >= y && py <= y + h;
    }
};

struct ColorRGBA {
    uint8_t r, g, b, a;

    constexpr ColorRGBA() : r(255), g(255), b(255), a(255) {}
    constexpr ColorRGBA(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255)
        : r(r), g(g), b(b), a(a) {}

    static ColorRGBA lerp(const ColorRGBA& a, const ColorRGBA& b, float t) {
        return ColorRGBA(
            static_cast<uint8_t>(a.r + (b.r - a.r) * t),
            static_cast<uint8_t>(a.g + (b.g - a.g) * t),
            static_cast<uint8_t>(a.b + (b.b - a.b) * t),
            static_cast<uint8_t>(a.a + (b.a - a.a) * t)
        );
    }

    ColorRGBA withAlpha(uint8_t newAlpha) const {
        return ColorRGBA(r, g, b, newAlpha);
    }
};

// Predefined colors
namespace Colors {
    constexpr ColorRGBA White{255, 255, 255, 255};
    constexpr ColorRGBA Black{0, 0, 0, 255};
    constexpr ColorRGBA Red{255, 0, 0, 255};
    constexpr ColorRGBA Green{0, 255, 0, 255};
    constexpr ColorRGBA Blue{0, 0, 255, 255};
    constexpr ColorRGBA DarkRed{139, 0, 0, 255};
    constexpr ColorRGBA Blood{138, 7, 7, 255};
    constexpr ColorRGBA BrightBlood{200, 15, 15, 255};
    constexpr ColorRGBA DarkBlood{80, 0, 0, 255};
    constexpr ColorRGBA Bruise{80, 40, 90, 200};
    constexpr ColorRGBA DeepBruise{50, 20, 60, 220};
    constexpr ColorRGBA Skin{228, 185, 151, 255};
    constexpr ColorRGBA SkinShadow{200, 158, 126, 255};
    constexpr ColorRGBA SkinHighlight{242, 206, 178, 255};
    constexpr ColorRGBA Hair{60, 40, 25, 255};
    constexpr ColorRGBA EyeWhite{245, 245, 245, 255};
    constexpr ColorRGBA Iris{70, 130, 180, 255};
    constexpr ColorRGBA Pupil{15, 15, 15, 255};
    constexpr ColorRGBA Lip{190, 120, 110, 255};
    constexpr ColorRGBA Bone{230, 225, 210, 255};
    constexpr ColorRGBA Muscle{150, 50, 50, 255};
    constexpr ColorRGBA RoomWall{65, 65, 75, 255};
    constexpr ColorRGBA RoomFloor{45, 45, 52, 255};
    constexpr ColorRGBA PanelBg{20, 20, 25, 220};
    constexpr ColorRGBA PanelBorder{80, 80, 90, 255};
    constexpr ColorRGBA TextPrimary{230, 230, 235, 255};
    constexpr ColorRGBA TextSecondary{160, 160, 170, 255};
    constexpr ColorRGBA HealthGreen{50, 200, 80, 255};
    constexpr ColorRGBA HealthYellow{220, 200, 50, 255};
    constexpr ColorRGBA HealthOrange{220, 140, 40, 255};
    constexpr ColorRGBA HealthRed{220, 50, 50, 255};
    constexpr ColorRGBA HealthCritical{160, 20, 20, 255};
}

} // namespace sim

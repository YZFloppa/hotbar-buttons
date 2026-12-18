#pragma once
#include "mod/Config.h"
#include <array>

namespace ll::mod {
class NativeMod;
}

namespace hotbar_buttons {

struct HotbarButton {
    int slotIndex = 0;
    float x = 0.0f;
    float y = 0.0f;
    float size = 44.0f;

    bool contains(float px, float py) const {
        return px >= x && px <= (x + size) && py >= y && py <= (y + size);
    }
};

class HotbarButtonsMod {
public:
    HotbarButtonsMod();
    bool load();
    bool enable();
    bool disable();
    bool unload();

    ll::mod::NativeMod& getSelf() const { return mSelf; }
    static HotbarButtonsMod& getInstance();

private:
    void syncButtonsFromConfig();
    void savePositionsToConfig();
    bool handleTouch(int action, float x, float y);
    void selectHotbarSlot(int slotIndex);

    ll::mod::NativeMod& mSelf;
    ModConfig mConfig{};
    bool mEnabled = false;
    std::array<HotbarButton, 9> mButtons{};

    int mDraggingSlot = -1;
    bool mDidDrag = false;
    float mTouchStartX = 0.0f;
    float mTouchStartY = 0.0f;
    float mDragOffsetX = 0.0f;
    float mDragOffsetY = 0.0f;
};

} // namespace hotbar_buttons

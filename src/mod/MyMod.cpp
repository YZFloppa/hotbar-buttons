#include "mod/MyMod.h"
#include <cmath>
#include <ll/api/mod/NativeMod.h>
#include <pl/Config.h>
#include <pl/Input.hpp>

namespace hotbar_buttons {
namespace {
constexpr int kActionDown = 0;
constexpr int kActionUp = 1;
constexpr int kActionMove = 2;
constexpr int kActionCancel = 3;
constexpr float kDragThreshold = 8.0f;
}

HotbarButtonsMod::HotbarButtonsMod() : mSelf(*ll::mod::NativeMod::current()) {}

HotbarButtonsMod& HotbarButtonsMod::getInstance() {
    static HotbarButtonsMod instance;
    return instance;
}

bool HotbarButtonsMod::load() {
    auto configPath = getSelf().getConfigDir() / "config.json";
    pl::config::ConfigFile<ModConfig> cfg(configPath);
    cfg.loadOrCreate(mConfig);
    syncButtonsFromConfig();
    return true;
}

bool HotbarButtonsMod::enable() {
    mEnabled = mConfig.enabled;
    syncButtonsFromConfig();
    pl::input::registerTouchCallback([this](const pl::input::TouchEvent& event) {
        if (!mEnabled) return false;
        return handleTouch(event.action, event.x, event.y);
    });
    getSelf().getLogger().info(
        "Hotbar Buttons enabled (locked: {}).",
        mConfig.locked ? "true" : "false"
    );
    return true;
}

bool HotbarButtonsMod::disable() {
    mEnabled = false;
    return true;
}

bool HotbarButtonsMod::unload() {
    mEnabled = false;
    return true;
}

void HotbarButtonsMod::syncButtonsFromConfig() {
    const float size = static_cast<float>(mConfig.buttonSizeDp);
    for (int i = 0; i < 9; ++i) {
        mButtons[i].slotIndex = i;
        mButtons[i].x = mConfig.positions[i].x;
        mButtons[i].y = mConfig.positions[i].y;
        mButtons[i].size = size;
    }
}

void HotbarButtonsMod::savePositionsToConfig() {
    for (int i = 0; i < 9; ++i) {
        mConfig.positions[i].x = mButtons[i].x;
        mConfig.positions[i].y = mButtons[i].y;
    }
    auto configPath = getSelf().getConfigDir() / "config.json";
    pl::config::ConfigFile<ModConfig> cfg(configPath);
    cfg.save(mConfig);
}

bool HotbarButtonsMod::handleTouch(int action, float x, float y) {
    if (action == kActionDown) {
        for (const auto& btn : mButtons) {
            if (btn.contains(x, y)) {
                if (mConfig.locked) {
                    selectHotbarSlot(btn.slotIndex);
                    return true;
                }
                mDraggingSlot = btn.slotIndex;
                mDidDrag = false;
                mTouchStartX = x;
                mTouchStartY = y;
                mDragOffsetX = x - btn.x;
                mDragOffsetY = y - btn.y;
                return true;
            }
        }
        return false;
    }

    if (mDraggingSlot < 0) {
        return false;
    }

    if (action == kActionMove) {
        float dx = x - mTouchStartX;
        float dy = y - mTouchStartY;
        if (!mDidDrag && std::hypot(dx, dy) >= kDragThreshold) {
            mDidDrag = true;
        }
        if (mDidDrag) {
            mButtons[mDraggingSlot].x = x - mDragOffsetX;
            mButtons[mDraggingSlot].y = y - mDragOffsetY;
        }
        return true;
    }

    if (action == kActionUp || action == kActionCancel) {
        int slot = mDraggingSlot;
        mDraggingSlot = -1;
        if (mDidDrag) {
            savePositionsToConfig();
        } else if (action == kActionUp) {
            selectHotbarSlot(slot);
        }
        mDidDrag = false;
        return true;
    }

    return false;
}

void HotbarButtonsMod::selectHotbarSlot(int slotIndex) {
    getSelf().getLogger().debug("Selected hotbar slot {}", slotIndex + 1);
}

} // namespace hotbar_buttons

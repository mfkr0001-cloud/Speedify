#include <Geode/Geode.hpp>
#include <algorithm>
#include <atomic>

using namespace geode::prelude;

namespace {
    // Geometry Dash already has its native speed portals (1x through 4x).
    // Speedify adds only two extra portal IDs.
    constexpr int kSpeedify5xObjectID = 950505;
    constexpr int kSpeedify6xObjectID = 950606;
    constexpr int kVanilla4xPortalID = 1334;
    constexpr int kPortalCreateTab = 5;
    constexpr int kCreateButtonBackground = 4;

    // In the native game, 1x uses m_playerSpeed = 0.9.
    // The temporary multiplier below targets 5x/6x relative to that baseline.
    constexpr float kNative1xPlayerSpeed = 0.9f;
    std::atomic<float> g_targetSpeed{1.0f};

    void setTargetSpeed(float speed) {
        speed = std::clamp(speed, 1.0f, 6.0f);
        g_targetSpeed.store(speed, std::memory_order_relaxed);
        log::info("Speedify: target speed set to {}x", speed);
    }

    bool isSpeedifyObject(int objectID) {
        return objectID == kSpeedify5xObjectID || objectID == kSpeedify6xObjectID;
    }

    std::string spriteForObject(int objectID) {
        if (objectID == kSpeedify5xObjectID) return "speedify_5x.png"_spr;
        if (objectID == kSpeedify6xObjectID) return "speedify_6x.png"_spr;
        return {};
    }

    void registerSpeedifyObjects() {
        auto toolbox = ObjectToolbox::sharedState();
        if (!toolbox) {
            log::error("Speedify: ObjectToolbox is unavailable; custom portals were not registered");
            return;
        }

        // ObjectToolbox uses this table to resolve an object's editor sprite.
        auto sprite5x = spriteForObject(kSpeedify5xObjectID);
        auto sprite6x = spriteForObject(kSpeedify6xObjectID);
        toolbox->m_allKeys[kSpeedify5xObjectID] = sprite5x.c_str();
        toolbox->m_allKeys[kSpeedify6xObjectID] = sprite6x.c_str();
    }
}

$execute {
    registerSpeedifyObjects();
}

// Clone the native 4x portal so the custom objects keep the speed-portal
// object class and collision shape, but retain their own IDs when saved.
class $modify(SpeedifyGameObject, GameObject) {
    static GameObject* createWithKey(int objectID) {
        if (isSpeedifyObject(objectID)) {
            auto object = GameObject::createWithKey(kVanilla4xPortalID);
            if (!object) return nullptr;

            object->m_objectID = objectID;
            auto frame = spriteForObject(objectID);
            if (!frame.empty()) {
                object->initWithSpriteFrameName(frame.c_str());
            }
            return object;
        }

        return GameObject::createWithKey(objectID);
    }
};

// Add just 5x and 6x to the game's existing speed-portal category.
// The native 1x-4x buttons are left untouched.
class $modify(SpeedifyEditorUI, EditorUI) {
    void setupCreateMenu() {
        EditorUI::setupCreateMenu();

        if (!m_createButtonBars) return;
        auto bars = CCArrayExt<EditButtonBar*>(m_createButtonBars);
        if (bars.size() <= static_cast<size_t>(kPortalCreateTab)) {
            log::warn("Speedify: portal create tab was not found");
            return;
        }

        auto portalTab = bars[kPortalCreateTab];
        if (!portalTab || !portalTab->m_buttonArray) return;

        auto button5x = this->getCreateBtn(kSpeedify5xObjectID, kCreateButtonBackground);
        auto button6x = this->getCreateBtn(kSpeedify6xObjectID, kCreateButtonBackground);
        if (button5x) portalTab->m_buttonArray->addObject(button5x);
        if (button6x) portalTab->m_buttonArray->addObject(button6x);

        portalTab->reloadItems(
            GameManager::sharedState()->getIntGameVariable("0049"),
            GameManager::sharedState()->getIntGameVariable("0050")
        );
    }
};

// Speed portals are activated through EffectGameObject::triggerActivated.
// The built-in portal IDs reset Speedify's extra target so vanilla 1x-4x
// speed handling remains entirely native.
class $modify(SpeedifyEffectGameObject, EffectGameObject) {
    void triggerActivated(float xPosition) {
        int objectID = m_objectID;
        EffectGameObject::triggerActivated(xPosition);

        if (objectID == kSpeedify5xObjectID) {
            setTargetSpeed(5.0f);
        } else if (objectID == kSpeedify6xObjectID) {
            setTargetSpeed(6.0f);
        } else if (objectID == 200 || objectID == 201 || objectID == 202 ||
                   objectID == 203 || objectID == kVanilla4xPortalID) {
            setTargetSpeed(1.0f);
        }
    }
};

// Apply the extra horizontal movement speed during the real PlayerObject
// physics update. Unlike changing PlayLayer::update(dt), this does not try to
// make the whole game run at 5x/6x or exceed the physics tick limit. The
// temporary multiplier affects the player's movement calculation and is
// restored immediately after the native update completes.
class $modify(SpeedifyPlayerObject, PlayerObject) {
    void update(float dt) {
        const float target = g_targetSpeed.load(std::memory_order_relaxed);
        const float originalMultiplier = m_speedMultiplier;

        if (target > 1.0f && m_playerSpeed > 0.001f) {
            const float targetEffectiveSpeed = kNative1xPlayerSpeed * target;
            m_speedMultiplier = originalMultiplier * (targetEffectiveSpeed / m_playerSpeed);
        }

        PlayerObject::update(dt);
        m_speedMultiplier = originalMultiplier;
    }
};

class $modify(SpeedifyPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay) {
        setTargetSpeed(1.0f);
        return PlayLayer::init(level, useReplay);
    }

    void resetLevel() {
        setTargetSpeed(1.0f);
        PlayLayer::resetLevel();
    }
};

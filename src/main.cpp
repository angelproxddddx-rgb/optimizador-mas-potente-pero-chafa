#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(PerfPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) {
            return false;
        }

        auto mod = Mod::get();

        if (mod->getSettingValue<bool>("hide-bg") && m_background) {
            m_background->setVisible(false);
        }
        if (mod->getSettingValue<bool>("hide-mg") && m_middleground) {
            m_middleground->setVisible(false);
        }
        if (mod->getSettingValue<bool>("hide-ground")) {
            if (m_groundLayer) m_groundLayer->setVisible(false);
            if (m_groundLayer2) m_groundLayer2->setVisible(false);
        }
        if (mod->getSettingValue<bool>("hide-attempts") && m_attemptLabel) {
            m_attemptLabel->setVisible(false);
        }

        return true;
    }

    void updateShake(float dt) {
        if (Mod::get()->getSettingValue<bool>("disable-shake")) return;
        PlayLayer::updateShake(dt);
    }
};

class $modify(PerfBaseLayer, GJBaseGameLayer) {
    CCParticleSystemQuad* spawnParticle(const char* plist, int zOrder, tCCPositionType posType, CCPoint pos) {
        if (Mod::get()->getSettingValue<bool>("disable-particles")) return nullptr;
        return GJBaseGameLayer::spawnParticle(plist, zOrder, posType, pos);
    }

    void updatePulse(float dt) {
        if (Mod::get()->getSettingValue<bool>("disable-pulse")) return;
        GJBaseGameLayer::updatePulse(dt);
    }
};

class $modify(PerfPlayerObject, PlayerObject) {
    void activateStreak() {
        if (Mod::get()->getSettingValue<bool>("disable-trail")) return;
        PlayerObject::activateStreak();
    }

    void toggleGhostEffect(GhostType type) {
        if (Mod::get()->getSettingValue<bool>("disable-ghost")) return;
        PlayerObject::toggleGhostEffect(type);
    }

    void playDeathEffect() {
        if (Mod::get()->getSettingValue<bool>("disable-death-effect")) return;
        PlayerObject::playDeathEffect();
    }
};

class $modify(PerfGameObject, GameObject) {
    void addGlow(gd::string frameName) {
        if (Mod::get()->getSettingValue<bool>("disable-glow")) return;
        GameObject::addGlow(frameName);
    }
};

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/GJEffectManager.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(PerfPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) {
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

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (Mod::get()->getSettingValue<bool>("disable-particles") && m_objectLayer) {
            for (auto* child : CCArrayExt<CCNode*>(m_objectLayer->getChildren())) {
                if (typeinfo_cast<CCParticleSystemQuad*>(child)) {
                    child->setVisible(false);
                }
            }
        }
    }
};

class $modify(PerfBaseLayer, GJBaseGameLayer) {
    void shakeCamera(float duration, float strength, float interval) {
        if (Mod::get()->getSettingValue<bool>("disable-shake")) return;
        GJBaseGameLayer::shakeCamera(duration, strength, interval);
    }
};

class $modify(PerfEffectManager, GJEffectManager) {
    void updatePulseEffects(float dt) {
        if (Mod::get()->getSettingValue<bool>("disable-pulse")) return;
        GJEffectManager::updatePulseEffects(dt);
    }
};

class $modify(PerfPlayerObject, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);
        auto mod = Mod::get();

        if (mod->getSettingValue<bool>("disable-trail") && m_regularTrail) {
            m_regularTrail->setVisible(false);
        }
        if (mod->getSettingValue<bool>("disable-ghost")) {
            this->toggleGhostEffect(GhostType::Disabled);
        }
    }

    void playDeathEffect() {
        if (Mod::get()->getSettingValue<bool>("disable-death-effect")) return;
        PlayerObject::playDeathEffect();
    }
};

#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystem.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

namespace ParticleBoost {
    bool disableParticles = false;
    bool keepPlayerParticles = true;
    bool keepInteractiveParticles = true;
    bool disableParticleGlow = false;
    int particlePercentage = 20;
    float particleSizeScale = 1.0f;
    float particleLifeScale = 1.0f;
    int maxGlobalParticles = 1000;
    bool autoHideLag = false;
    int fpsThreshold = 45;

    float smoothFPS = 60.0f;
    float lagHoldTimer = 0.0f;
    bool isCurrentlyLagHiding = false;
    unsigned int activeParticlesThisFrame = 0;

    void updateSettings() {
        auto* mod = Mod::get();
        disableParticles = mod->getSettingValue<bool>("disable-particles");
        keepPlayerParticles = mod->getSettingValue<bool>("keep-player-particles");
        keepInteractiveParticles = mod->getSettingValue<bool>("keep-interactive-particles");
        disableParticleGlow = mod->getSettingValue<bool>("disable-particle-glow");
        particlePercentage = static_cast<int>(mod->getSettingValue<int64_t>("particle-percentage"));
        particleSizeScale = std::max(0.05f, mod->getSettingValue<int64_t>("particle-size") / 100.f);
        particleLifeScale = std::max(0.1f, mod->getSettingValue<int64_t>("particle-lifetime") / 100.f);
        maxGlobalParticles = static_cast<int>(mod->getSettingValue<int64_t>("max-global-particles"));
        autoHideLag = mod->getSettingValue<bool>("auto-hide-lag");
        fpsThreshold = static_cast<int>(mod->getSettingValue<int64_t>("fps-threshold"));
    }

    enum class ParticleOwner {
        Level,
        Player,
        Interactive
    };

    ParticleOwner detectOwner(CCNode* node) {
        CCNode* parent = node->getParent();
        while (parent) {
            if (typeinfo_cast<PlayerObject*>(parent)) return ParticleOwner::Player;
            if (typeinfo_cast<RingObject*>(parent) || typeinfo_cast<EffectGameObject*>(parent)) {
                return ParticleOwner::Interactive;
            }
            parent = parent->getParent();
        }
        return ParticleOwner::Level;
    }
}

$execute {
    ParticleBoost::updateSettings();

    listenForSettingChanges<bool>("disable-particles", [](bool val) { ParticleBoost::disableParticles = val; });
    listenForSettingChanges<bool>("keep-player-particles", [](bool val) { ParticleBoost::keepPlayerParticles = val; });
    listenForSettingChanges<bool>("keep-interactive-particles", [](bool val) { ParticleBoost::keepInteractiveParticles = val; });
    listenForSettingChanges<bool>("disable-particle-glow", [](bool val) { ParticleBoost::disableParticleGlow = val; });
    listenForSettingChanges<int64_t>("particle-percentage", [](int64_t val) { ParticleBoost::particlePercentage = static_cast<int>(val); });
    listenForSettingChanges<int64_t>("particle-size", [](int64_t val) { ParticleBoost::particleSizeScale = std::max(0.05f, val / 100.f); });
    listenForSettingChanges<int64_t>("particle-lifetime", [](int64_t val) { ParticleBoost::particleLifeScale = std::max(0.1f, val / 100.f); });
    listenForSettingChanges<int64_t>("max-global-particles", [](int64_t val) { ParticleBoost::maxGlobalParticles = static_cast<int>(val); });
    listenForSettingChanges<bool>("auto-hide-lag", [](bool val) {
        ParticleBoost::autoHideLag = val;
        if (!val) {
            ParticleBoost::isCurrentlyLagHiding = false;
            ParticleBoost::lagHoldTimer = 0.0f;
        }
    });
    listenForSettingChanges<int64_t>("fps-threshold", [](int64_t val) { ParticleBoost::fpsThreshold = static_cast<int>(val); });
}
class $modify(MyBaseGameLayer, GJBaseGameLayer) {
    void update(float dt) {
        ParticleBoost::activeParticlesThisFrame = 0;

        if (ParticleBoost::autoHideLag && dt > 0.0001f && dt < 0.5f) {
            float instantFPS = 1.0f / dt;
            ParticleBoost::smoothFPS = ParticleBoost::smoothFPS * 0.9f + instantFPS * 0.1f;

            if (ParticleBoost::smoothFPS < static_cast<float>(ParticleBoost::fpsThreshold)) {
                ParticleBoost::isCurrentlyLagHiding = true;
                ParticleBoost::lagHoldTimer = 1.5f;
            } else if (ParticleBoost::isCurrentlyLagHiding) {
                ParticleBoost::lagHoldTimer -= dt;
                if (ParticleBoost::lagHoldTimer <= 0.0f && ParticleBoost::smoothFPS >= static_cast<float>(ParticleBoost::fpsThreshold + 5)) {
                    ParticleBoost::isCurrentlyLagHiding = false;
                }
            }
        } else {
            ParticleBoost::isCurrentlyLagHiding = false;
        }

        GJBaseGameLayer::update(dt);
    }
};

class $modify(MyParticleSystem, CCParticleSystem) {
    struct Fields {
        float m_appliedSize = 1.0f;
        float m_appliedLife = 1.0f;
        bool m_hiddenByMod = false;
        bool m_checkedOwner = false;
        ParticleBoost::ParticleOwner m_owner = ParticleBoost::ParticleOwner::Level;
    };

    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        unsigned int count = std::max(1u, (numberOfParticles * static_cast<unsigned int>(ParticleBoost::particlePercentage)) / 100u);
        return CCParticleSystem::initWithTotalParticles(count, v);
    }

    void update(float dt) {
        auto fields = m_fields.self();

        if (!fields->m_checkedOwner && this->getParent()) {
            fields->m_owner = ParticleBoost::detectOwner(this);
            fields->m_checkedOwner = true;
        }

        bool isProtected = (fields->m_owner == ParticleBoost::ParticleOwner::Player && ParticleBoost::keepPlayerParticles) ||
                           (fields->m_owner == ParticleBoost::ParticleOwner::Interactive && ParticleBoost::keepInteractiveParticles);

        unsigned int currentCount = this->getParticleCount();

        if (isProtected) {
            if (fields->m_hiddenByMod) {
                this->setVisible(true);
                fields->m_hiddenByMod = false;
            }
            ParticleBoost::activeParticlesThisFrame += currentCount;
            CCParticleSystem::update(dt);
            return;
        }

        bool overGlobalCap = (ParticleBoost::activeParticlesThisFrame + currentCount) > static_cast<unsigned int>(ParticleBoost::maxGlobalParticles);
        bool shouldHide = ParticleBoost::disableParticles || ParticleBoost::isCurrentlyLagHiding || overGlobalCap;

        if (shouldHide) {
            if (this->isVisible()) {
                this->setVisible(false);
                fields->m_hiddenByMod = true;
            }
            return;
        } else if (fields->m_hiddenByMod) {
            this->setVisible(true);
            fields->m_hiddenByMod = false;
        }

        ParticleBoost::activeParticlesThisFrame += currentCount;

        if (ParticleBoost::disableParticleGlow) {
            ccBlendFunc blend = this->getBlendFunc();
            if (blend.src == GL_ONE && blend.dst == GL_ONE) {
                this->setBlendFunc({GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA});
            }
        }

        float targetSize = ParticleBoost::particleSizeScale;
        if (fields->m_appliedSize != targetSize && fields->m_appliedSize > 0.001f) {
            float ratio = targetSize / fields->m_appliedSize;
            this->m_fStartSize *= ratio;
            this->m_fStartSizeVar *= ratio;
            if (this->m_fEndSize != -1.0f) {
                this->m_fEndSize *= ratio;
                this->m_fEndSizeVar *= ratio;
            }
            fields->m_appliedSize = targetSize;
        }

        float targetLife = ParticleBoost::particleLifeScale;
        if (fields->m_appliedLife != targetLife && fields->m_appliedLife > 0.001f) {
            float ratio = targetLife / fields->m_appliedLife;
            this->m_fLife *= ratio;
            this->m_fLifeVar *= ratio;
            fields->m_appliedLife = targetLife;
        }

        CCParticleSystem::update(dt);
    }
};

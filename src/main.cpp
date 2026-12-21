#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystem.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <string_view>

using namespace geode::prelude;

namespace ParticleBoost {
    bool disableParticles = false;
    bool disableInEditor = true;
    bool keepPlayerParticles = true;
    bool keepInteractiveParticles = true;
    bool disableParticleGlow = false;
    bool showParticleCount = false;

    int particlePercentage = 20;
    float particleSizeScale = 1.0f;
    float particleLifeScale = 1.0f;
    float particleOpacityScale = 1.0f;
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
        disableInEditor = mod->getSettingValue<bool>("disable-in-editor");
        keepPlayerParticles = mod->getSettingValue<bool>("keep-player-particles");
        keepInteractiveParticles = mod->getSettingValue<bool>("keep-interactive-particles");
        disableParticleGlow = mod->getSettingValue<bool>("disable-particle-glow");
        showParticleCount = mod->getSettingValue<bool>("show-particle-count");

        particlePercentage = static_cast<int>(mod->getSettingValue<int64_t>("particle-percentage"));
        particleSizeScale = std::max(0.05f, mod->getSettingValue<int64_t>("particle-size") / 100.f);
        particleLifeScale = std::max(0.1f, mod->getSettingValue<int64_t>("particle-lifetime") / 100.f);
        particleOpacityScale = std::clamp(mod->getSettingValue<int64_t>("particle-opacity") / 100.f, 0.05f, 1.0f);
        maxGlobalParticles = static_cast<int>(mod->getSettingValue<int64_t>("max-global-particles"));
        autoHideLag = mod->getSettingValue<bool>("auto-hide-lag");
        fpsThreshold = static_cast<int>(mod->getSettingValue<int64_t>("fps-threshold"));
    }

    enum class ParticleOwner {
        Level,
        Player,
        Interactive
    };

    ParticleOwner classifyByPlist(std::string_view plist) {
        if (plist.find("ring") != std::string_view::npos ||
            plist.find("portal") != std::string_view::npos ||
            plist.find("pad") != std::string_view::npos ||
            plist.find("burst") != std::string_view::npos) {
            return ParticleOwner::Interactive;
        }
        if (plist.find("drag") != std::string_view::npos ||
            plist.find("ship") != std::string_view::npos ||
            plist.find("ufo") != std::string_view::npos ||
            plist.find("robot") != std::string_view::npos ||
            plist.find("spider") != std::string_view::npos ||
            plist.find("swing") != std::string_view::npos ||
            plist.find("dash") != std::string_view::npos ||
            plist.find("land") != std::string_view::npos) {
            return ParticleOwner::Player;
        }
        return ParticleOwner::Level;
    }

    bool isAttachedToPlayer(CCNode* node) {
        CCNode* parent = node->getParent();
        while (parent) {
            if (typeinfo_cast<PlayerObject*>(parent)) return true;
            parent = parent->getParent();
        }
        return false;
    }

    bool isEditorActive() {
        return disableInEditor && (LevelEditorLayer::get() != nullptr);
    }
}

$execute {
    ParticleBoost::updateSettings();

    listenForSettingChanges<bool>("disable-particles", [](bool val) { ParticleBoost::disableParticles = val; });
    listenForSettingChanges<bool>("disable-in-editor", [](bool val) { ParticleBoost::disableInEditor = val; });
    listenForSettingChanges<bool>("keep-player-particles", [](bool val) { ParticleBoost::keepPlayerParticles = val; });
    listenForSettingChanges<bool>("keep-interactive-particles", [](bool val) { ParticleBoost::keepInteractiveParticles = val; });
    listenForSettingChanges<bool>("disable-particle-glow", [](bool val) { ParticleBoost::disableParticleGlow = val; });
    listenForSettingChanges<bool>("show-particle-count", [](bool val) { ParticleBoost::showParticleCount = val; });

    listenForSettingChanges<int64_t>("particle-percentage", [](int64_t val) { ParticleBoost::particlePercentage = static_cast<int>(val); });
    listenForSettingChanges<int64_t>("particle-size", [](int64_t val) { ParticleBoost::particleSizeScale = std::max(0.05f, val / 100.f); });
    listenForSettingChanges<int64_t>("particle-lifetime", [](int64_t val) { ParticleBoost::particleLifeScale = std::max(0.1f, val / 100.f); });
    listenForSettingChanges<int64_t>("particle-opacity", [](int64_t val) { ParticleBoost::particleOpacityScale = std::clamp(val / 100.f, 0.05f, 1.0f); });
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

        if (!ParticleBoost::isEditorActive() && ParticleBoost::autoHideLag && dt > 0.0001f && dt < 0.5f) {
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

class $modify(MyPlayLayer, PlayLayer) {
    struct Fields {
        CCLabelBMFont* m_countLabel = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        auto winSize = CCDirector::get()->getWinSize();
        auto label = CCLabelBMFont::create("Particles: 0", "chatFont.fnt");
        label->setScale(0.55f);
        label->setAnchorPoint({1.f, 1.f});
        label->setPosition({winSize.width - 42.f, winSize.height - 8.f});
        label->setOpacity(185);
        label->setVisible(ParticleBoost::showParticleCount);
        label->setID("particle-count-label"_spr);
        this->addChild(label, 100);
        m_fields->m_countLabel = label;

        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        auto label = m_fields->m_countLabel;
        if (!label) return;

        if (!ParticleBoost::showParticleCount) {
            if (label->isVisible()) label->setVisible(false);
            return;
        }

        if (!label->isVisible()) label->setVisible(true);

        unsigned int count = ParticleBoost::activeParticlesThisFrame;
        int maxCap = ParticleBoost::maxGlobalParticles;

        if (ParticleBoost::disableParticles) {
            label->setString(fmt::format("Particles: {} (Disabled)", count).c_str());
            label->setColor({255, 100, 100});
        } else {
            label->setString(fmt::format("Particles: {} / {}", count, maxCap).c_str());
            if (ParticleBoost::isCurrentlyLagHiding || count >= static_cast<unsigned int>(maxCap)) {
                label->setColor({255, 90, 90});
            } else if (count >= static_cast<unsigned int>(maxCap * 0.8f)) {
                label->setColor({255, 220, 80});
            } else {
                label->setColor({255, 255, 255});
            }
        }
    }
};

class $modify(MyParticleSystem, CCParticleSystem) {
    struct Fields {
        float m_appliedSize = 1.0f;
        float m_appliedLife = 1.0f;
        float m_appliedOpacity = 1.0f;
        bool m_hiddenByMod = false;
        bool m_checkedParent = false;
        ParticleBoost::ParticleOwner m_owner = ParticleBoost::ParticleOwner::Level;
    };

    bool initWithFile(const char* plistFile, bool v) {
        if (plistFile) {
            m_fields->m_owner = ParticleBoost::classifyByPlist(plistFile);
        }
        return CCParticleSystem::initWithFile(plistFile, v);
    }

    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        if (ParticleBoost::isEditorActive()) {
            return CCParticleSystem::initWithTotalParticles(numberOfParticles, v);
        }
        unsigned int count = std::max(1u, (numberOfParticles * static_cast<unsigned int>(ParticleBoost::particlePercentage)) / 100u);
        return CCParticleSystem::initWithTotalParticles(count, v);
    }

    void update(float dt) {
        auto fields = m_fields.self();

        if (ParticleBoost::isEditorActive()) {
            if (fields->m_hiddenByMod) {
                this->setVisible(true);
                fields->m_hiddenByMod = false;
            }
            CCParticleSystem::update(dt);
            return;
        }

        if (!fields->m_checkedParent && this->getParent()) {
            if (fields->m_owner == ParticleBoost::ParticleOwner::Level && ParticleBoost::isAttachedToPlayer(this)) {
                fields->m_owner = ParticleBoost::ParticleOwner::Player;
            }
            fields->m_checkedParent = true;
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

        float targetOpacity = ParticleBoost::particleOpacityScale;
        if (fields->m_appliedOpacity != targetOpacity && fields->m_appliedOpacity > 0.001f) {
            float ratio = targetOpacity / fields->m_appliedOpacity;
            this->m_tStartColor.r *= ratio;
            this->m_tStartColor.g *= ratio;
            this->m_tStartColor.b *= ratio;
            this->m_tStartColor.a *= ratio;

            this->m_tStartColorVar.r *= ratio;
            this->m_tStartColorVar.g *= ratio;
            this->m_tStartColorVar.b *= ratio;
            this->m_tStartColorVar.a *= ratio;

            this->m_tEndColor.r *= ratio;
            this->m_tEndColor.g *= ratio;
            this->m_tEndColor.b *= ratio;
            this->m_tEndColor.a *= ratio;

            this->m_tEndColorVar.r *= ratio;
            this->m_tEndColorVar.g *= ratio;
            this->m_tEndColorVar.b *= ratio;
            this->m_tEndColorVar.a *= ratio;

            fields->m_appliedOpacity = targetOpacity;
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


        CCParticleSystem::update(dt);
    }
};

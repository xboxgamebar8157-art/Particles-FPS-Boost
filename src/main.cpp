#include <Geode/Geode.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/modify/CCParticleSystem.hpp>
#include <Geode/modify/MoreOptionsLayer.hpp>

using namespace geode::prelude;

namespace ParticleBoost {
    bool disableParticles = false;
    bool keepPlayerParticles = true;
    int particlePercentage = 20;
    float particleSizeScale = 1.0f;
    float particleLifeScale = 1.0f;
    bool autoHideLag = false;
    int fpsThreshold = 45;
    bool showPauseButton = true;

    void updateSettings() {
        auto* mod = Mod::get();
        disableParticles = mod->getSettingValue<bool>("disable-particles");
        keepPlayerParticles = mod->getSettingValue<bool>("keep-player-particles");
        particlePercentage = static_cast<int>(mod->getSettingValue<int64_t>("particle-percentage"));
        particleSizeScale = std::max(0.05f, mod->getSettingValue<int64_t>("particle-size") / 100.f);
        particleLifeScale = std::max(0.1f, mod->getSettingValue<int64_t>("particle-lifetime") / 100.f);
        autoHideLag = mod->getSettingValue<bool>("auto-hide-lag");
        fpsThreshold = static_cast<int>(mod->getSettingValue<int64_t>("fps-threshold"));
        showPauseButton = mod->getSettingValue<bool>("pause-button");
    }

    bool isPlayerParticle(CCNode* node) {
        CCNode* parent = node->getParent();
        while (parent) {
            if (typeinfo_cast<PlayerObject*>(parent)) {
                return true;
            }
            parent = parent->getParent();
        }
        return false;
    }

    void lockPauseSettingInPopup(CCNode* popup) {
        if (!popup) return;
        if (auto* settingNode = popup->getChildByIDRecursive("pause-button")) {
            for (auto* child : CCArrayExt<CCNode*>(settingNode->getChildren())) {
                if (auto* ccMenu = typeinfo_cast<CCMenu*>(child)) {
                    for (auto* item : CCArrayExt<CCMenuItem*>(ccMenu->getChildren())) {
                        item->setEnabled(false);
                        if (auto* rgba = typeinfo_cast<CCRGBAProtocol*>(item)) {
                            rgba->setOpacity(100);
                        }
                    }
                }
            }
        }
    }
}

$execute {
    ParticleBoost::updateSettings();

    listenForSettingChanges<bool>("disable-particles", [](bool val) { ParticleBoost::disableParticles = val; });
    listenForSettingChanges<bool>("keep-player-particles", [](bool val) { ParticleBoost::keepPlayerParticles = val; });
    listenForSettingChanges<int64_t>("particle-percentage", [](int64_t val) { ParticleBoost::particlePercentage = static_cast<int>(val); });
    listenForSettingChanges<int64_t>("particle-size", [](int64_t val) { ParticleBoost::particleSizeScale = std::max(0.05f, val / 100.f); });
    listenForSettingChanges<int64_t>("particle-lifetime", [](int64_t val) { ParticleBoost::particleLifeScale = std::max(0.1f, val / 100.f); });
    listenForSettingChanges<bool>("auto-hide-lag", [](bool val) { ParticleBoost::autoHideLag = val; });
    listenForSettingChanges<int64_t>("fps-threshold", [](int64_t val) { ParticleBoost::fpsThreshold = static_cast<int>(val); });
    listenForSettingChanges<bool>("pause-button", [](bool val) { ParticleBoost::showPauseButton = val; });
}

class $modify(MyParticleSystem, CCParticleSystem) {
    struct Fields {
        float m_appliedSize = 1.0f;
        float m_appliedLife = 1.0f;
        bool m_hiddenByMod = false;
        bool m_checkedPlayer = false;
        bool m_isPlayer = false;
    };

    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        unsigned int count = std::max(1u, (numberOfParticles * static_cast<unsigned int>(ParticleBoost::particlePercentage)) / 100u);
        return CCParticleSystem::initWithTotalParticles(count, v);
    }

    void update(float dt) {
        auto fields = m_fields.self();

        if (!fields->m_checkedPlayer && this->getParent()) {
            fields->m_isPlayer = ParticleBoost::isPlayerParticle(this);
            fields->m_checkedPlayer = true;
        }

        if (fields->m_isPlayer && ParticleBoost::keepPlayerParticles) {
            if (fields->m_hiddenByMod) {
                this->setVisible(true);
                fields->m_hiddenByMod = false;
            }
            CCParticleSystem::update(dt);
            return;
        }

        bool isLagging = ParticleBoost::autoHideLag && (dt > 0.0001f) && ((1.0f / dt) < ParticleBoost::fpsThreshold);
        bool shouldHide = ParticleBoost::disableParticles || isLagging;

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

class $modify(MyMoreOptionsLayer, MoreOptionsLayer) {
    bool init() {
        if (!MoreOptionsLayer::init()) return false;

        if (!ParticleBoost::showPauseButton || !PlayLayer::get()) return true;

        auto spr = ButtonSprite::create("Particle setting mod", "goldFont.fnt", "GJ_button_01.png", 0.7f);
        spr->setScale(0.65f);

        auto btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(MyMoreOptionsLayer::onParticleSettings)
        );

        int lastPage = this->m_pages->count() - 1;
        this->addToggle("Particle setting mod", "particle-btn-dummy", "Open mod settings.");
        if (auto* page = typeinfo_cast<CCLayer*>(this->m_pages->objectAtIndex(lastPage))) {
            if (auto* menu = page->getChildByType<CCMenu>(0)) {
                btn->setPosition({0.f, -85.f});
                menu->addChild(btn);
            }
        }

        return true;
    }

    void onParticleSettings(CCObject*) {
        auto popup = openSettingsPopup(Mod::get(), false);
        ParticleBoost::lockPauseSettingInPopup(popup);
    }
};

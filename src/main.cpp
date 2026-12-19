#include <Geode/Geode.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/modify/CCParticleSystem.hpp>
#include <Geode/modify/GameOptionsLayer.hpp>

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
            if (typeinfo_cast<PlayerObject*>(parent)) return true;
            parent = parent->getParent();
        }
        return false;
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
class $modify(MyGameOptionsLayer, GameOptionsLayer) {
    struct Fields {
        std::vector<CCNode*> m_p1LayerNodes;
        std::vector<CCNode*> m_p1MenuItems;
        std::vector<CCNode*> m_p2LayerNodes;
        std::vector<CCNode*> m_p2MenuItems;

        CCMenuItemSpriteExtra* m_leftBtn = nullptr;
        CCMenuItemSpriteExtra* m_rightBtn = nullptr;
    };

    void setupOptions() {
        GameOptionsLayer::setupOptions();
        if (!ParticleBoost::showPauseButton || !this->m_mainLayer || !this->m_buttonMenu) return;

        auto fields = m_fields.self();
        auto winSize = CCDirector::get()->getWinSize();

        for (auto* child : CCArrayExt<CCNode*>(this->m_mainLayer->getChildren())) {
            if (child == this->m_buttonMenu || typeinfo_cast<CCScale9Sprite*>(child)) continue;
            fields->m_p1LayerNodes.push_back(child);
        }
        for (auto* item : CCArrayExt<CCNode*>(this->m_buttonMenu->getChildren())) {
            // Chỉ giữ lại duy nhất nút đóng X theo ID chuẩn của Geode, ẩn toàn bộ ô tích còn lại
            if (item->getID() == "close-button") continue;
            fields->m_p1MenuItems.push_back(item);
        }

        auto title = CCLabelBMFont::create("Particle setting mod", "goldFont.fnt");
        title->setScale(0.72f);
        title->setPosition({winSize.width / 2.f, winSize.height / 2.f + 104.f});
        title->setVisible(false);
        this->m_mainLayer->addChild(title, 10);
        fields->m_p2LayerNodes.push_back(title);

        auto addToggle = [&](const char* name, bool initial, CCPoint menuPos, SEL_MenuHandler callback, bool locked = false) {
            auto offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
            auto onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
            offSpr->setScale(0.60f);
            onSpr->setScale(0.60f);

            auto toggle = CCMenuItemToggler::create(offSpr, onSpr, this, callback);
            toggle->toggle(initial);
            toggle->setPosition(menuPos);
            toggle->setVisible(false);
            this->m_buttonMenu->addChild(toggle);
            fields->m_p2MenuItems.push_back(toggle);

            auto label = CCLabelBMFont::create(name, "bigFont.fnt");
            label->setScale(0.35f);
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition({winSize.width / 2.f + menuPos.x + 18.f, winSize.height / 2.f + menuPos.y});
            label->setVisible(false);
            this->m_mainLayer->addChild(label, 10);
            fields->m_p2LayerNodes.push_back(label);

            if (locked) {
                toggle->setEnabled(false);
                offSpr->setOpacity(100);
                onSpr->setOpacity(100);
                label->setOpacity(110);
            }
        };

        auto addNumberInput = [&](const char* name, int currentVal, int minVal, int maxVal, CCPoint offsetFromCenter, const char* settingKey) {
            auto label = CCLabelBMFont::create(name, "bigFont.fnt");
            label->setScale(0.35f);
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition({winSize.width / 2.f + offsetFromCenter.x - 10.f, winSize.height / 2.f + offsetFromCenter.y});
            label->setVisible(false);
            this->m_mainLayer->addChild(label, 10);
            fields->m_p2LayerNodes.push_back(label);

            auto input = TextInput::create(50.f, "...");
            input->setPosition({winSize.width / 2.f + offsetFromCenter.x + 125.f, winSize.height / 2.f + offsetFromCenter.y});
            input->setScale(0.72f);
            input->setCommonFilter(CommonFilter::Int);
            input->setMaxCharCount(3);
            input->setString(fmt::format("{}", currentVal));
            input->setVisible(false);
            input->setCallback([settingKey, minVal, maxVal](const std::string& text) {
                if (auto res = numFromString<int>(text)) {
                    int clamped = std::clamp(res.unwrap(), minVal, maxVal);
                    Mod::get()->setSettingValue<int64_t>(settingKey, clamped);
                }
            });
            this->m_mainLayer->addChild(input, 10);
            fields->m_p2LayerNodes.push_back(input);
        };

        float leftColX = -175.f;
        float rightColX = 15.f;

        addToggle("Disable Particles", ParticleBoost::disableParticles, {leftColX, 66.f}, menu_selector(MyGameOptionsLayer::onToggleDisable));
        addToggle("Auto-Hide on Lag", ParticleBoost::autoHideLag, {rightColX, 66.f}, menu_selector(MyGameOptionsLayer::onToggleAutoHide));

        addToggle("Keep Player Particles", ParticleBoost::keepPlayerParticles, {leftColX, 32.f}, menu_selector(MyGameOptionsLayer::onToggleKeepPlayer));

        addToggle("setting in pause button", true, {leftColX, -2.f}, nullptr, true);

        int sizePct = static_cast<int>(std::round(ParticleBoost::particleSizeScale * 100.f));
        int lifePct = static_cast<int>(std::round(ParticleBoost::particleLifeScale * 100.f));

        addNumberInput("Amount (%):", ParticleBoost::particlePercentage, 5, 100, {leftColX, -38.f}, "particle-percentage");
        addNumberInput("Lifetime (%):", lifePct, 20, 100, {rightColX, -38.f}, "particle-lifetime");

        addNumberInput("Size (%):", sizePct, 10, 150, {leftColX, -74.f}, "particle-size");
        addNumberInput("Lag FPS:", ParticleBoost::fpsThreshold, 20, 60, {rightColX, -74.f}, "fps-threshold");

        auto leftSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        leftSpr->setScale(0.75f);
        auto leftBtn = CCMenuItemSpriteExtra::create(leftSpr, this, menu_selector(MyGameOptionsLayer::onPrevPage));
        leftBtn->setPosition({-215.f, 0.f});
        leftBtn->setVisible(false);
        this->m_buttonMenu->addChild(leftBtn);
        fields->m_leftBtn = leftBtn;

        auto rightSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        rightSpr->setFlipX(true);
        rightSpr->setScale(0.75f);
        auto rightBtn = CCMenuItemSpriteExtra::create(rightSpr, this, menu_selector(MyGameOptionsLayer::onNextPage));
        rightBtn->setPosition({215.f, 0.f});
        this->m_buttonMenu->addChild(rightBtn);
        fields->m_rightBtn = rightBtn;
    }

    void switchPage(int page) {
        auto fields = m_fields.self();
        bool isPage1 = (page == 0);

        for (auto* n : fields->m_p1LayerNodes) n->setVisible(isPage1);
        for (auto* n : fields->m_p1MenuItems) n->setVisible(isPage1);

        for (auto* n : fields->m_p2LayerNodes) n->setVisible(!isPage1);
        for (auto* n : fields->m_p2MenuItems) n->setVisible(!isPage1);

        if (fields->m_leftBtn) fields->m_leftBtn->setVisible(!isPage1);
        if (fields->m_rightBtn) fields->m_rightBtn->setVisible(isPage1);
    }

    void onPrevPage(CCObject*) { switchPage(0); }
    void onNextPage(CCObject*) { switchPage(1); }

    void onToggleDisable(CCObject* sender) {
        bool newVal = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
        Mod::get()->setSettingValue<bool>("disable-particles", newVal);
    }

    void onToggleKeepPlayer(CCObject* sender) {
        bool newVal = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
        Mod::get()->setSettingValue<bool>("keep-player-particles", newVal);
    }

    void onToggleAutoHide(CCObject* sender) {
        bool newVal = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
        Mod::get()->setSettingValue<bool>("auto-hide-lag", newVal);
    }
};

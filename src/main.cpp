#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystem.hpp>

using namespace geode::prelude;

namespace ParticleBoost {
    bool disableParticles = false;
    int particlePercentage = 20;
    float particleSizeScale = 1.0f;

    void syncSettings() {
        auto* mod = Mod::get();
        disableParticles = mod->getSettingValue<bool>("disable-particles");
        particlePercentage = static_cast<int>(mod->getSettingValue<int64_t>("particle-percentage"));
        particleSizeScale = std::max(0.05f, mod->getSettingValue<int64_t>("particle-size") / 100.f);
    }
}

$execute {
    ParticleBoost::syncSettings();

    listenForSettingChanges<bool>("disable-particles", [](bool value) {
        ParticleBoost::disableParticles = value;
    });

    listenForSettingChanges<int64_t>("particle-percentage", [](int64_t value) {
        ParticleBoost::particlePercentage = static_cast<int>(value);
    });

    listenForSettingChanges<int64_t>("particle-size", [](int64_t value) {
        ParticleBoost::particleSizeScale = std::max(0.05f, value / 100.f);
    });
}

class $modify(MyParticleSystem, CCParticleSystem) {
    struct Fields {
        float m_appliedScale = 1.0f;
        bool m_hiddenByMod = false;
    };

    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        unsigned int reduced = std::max(1u, (numberOfParticles * static_cast<unsigned int>(ParticleBoost::particlePercentage)) / 100u);
        if (!CCParticleSystem::initWithTotalParticles(reduced, v)) {
            return false;
        }

        if (ParticleBoost::disableParticles) {
            this->setVisible(false);
            m_fields->m_hiddenByMod = true;
        }

        return true;
    }

    void update(float dt) {
        auto fields = m_fields.self();

        // Xử lý bật/tắt mượt mà ngay giữa màn chơi mà không làm hiện nhầm hạt vốn bị game ẩn
        if (ParticleBoost::disableParticles) {
            if (this->isVisible()) {
                this->setVisible(false);
                fields->m_hiddenByMod = true;
            }
            return;
        } else if (fields->m_hiddenByMod) {
            this->setVisible(true);
            fields->m_hiddenByMod = false;
        }

        float targetScale = ParticleBoost::particleSizeScale;
        if (fields->m_appliedScale != targetScale && fields->m_appliedScale > 0.001f) {
            float ratio = targetScale / fields->m_appliedScale;
            this->m_fStartSize *= ratio;
            this->m_fStartSizeVar *= ratio;
            if (this->m_fEndSize != -1.0f) {
                this->m_fEndSize *= ratio;
                this->m_fEndSizeVar *= ratio;
            }
            fields->m_appliedScale = targetScale;
        }

        CCParticleSystem::update(dt);
    }
};

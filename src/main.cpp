#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystem.hpp>

using namespace geode::prelude;

static bool g_disableParticles = false;
static int g_particlePercentage = 20;
static float g_particleSizeScale = 1.0f;

$execute {
    auto* mod = Mod::get();
    g_disableParticles = mod->getSettingValue<bool>("disable-particles");
    g_particlePercentage = mod->getSettingValue<int64_t>("particle-percentage");
    g_particleSizeScale = mod->getSettingValue<int64_t>("particle-size") / 100.f;

    listenForSettingChanges<bool>("disable-particles", [](bool value) {
        g_disableParticles = value;
    });

    listenForSettingChanges<int64_t>("particle-percentage", [](int64_t value) {
        g_particlePercentage = static_cast<int>(value);
    });

    listenForSettingChanges<int64_t>("particle-size", [](int64_t value) {
        g_particleSizeScale = value / 100.f;
    });
}

class $modify(CCParticleSystem) {
    struct Fields {
        float m_appliedScale = 1.0f;
    };

    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        if (g_disableParticles) {
            if (!CCParticleSystem::initWithTotalParticles(1, v)) {
                return false;
            }
            this->setVisible(false);
            return true;
        }

        unsigned int reduced = std::max(1u, (numberOfParticles * static_cast<unsigned int>(g_particlePercentage)) / 100u);
        return CCParticleSystem::initWithTotalParticles(reduced, v);
    }

    void update(float dt) {
        if (g_disableParticles) {
            if (this->isVisible()) {
                this->setVisible(false);
            }
            return;
        }

        auto fields = m_fields.self();
        if (fields->m_appliedScale != g_particleSizeScale) {
            float ratio = g_particleSizeScale / fields->m_appliedScale;
            this->m_fStartSize *= ratio;
            this->m_fStartSizeVar *= ratio;
            if (this->m_fEndSize != -1.0f) {
                this->m_fEndSize *= ratio;
                this->m_fEndSizeVar *= ratio;
            }
            fields->m_appliedScale = g_particleSizeScale;
        }

        CCParticleSystem::update(dt);
    }
};

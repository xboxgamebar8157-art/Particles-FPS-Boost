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
    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        if (g_disableParticles) {
            if (!CCParticleSystem::initWithTotalParticles(1, v)) {
                return false;
            }
            this->setVisible(false);
            return true;
        }

        unsigned int reduced = std::max(1u, (numberOfParticles * static_cast<unsigned int>(g_particlePercentage)) / 100u);
        if (!CCParticleSystem::initWithTotalParticles(reduced, v)) {
            return false;
        }

        if (g_particleSizeScale != 1.0f) {
            this->m_fStartSize *= g_particleSizeScale;
            this->m_fStartSizeVar *= g_particleSizeScale;
            this->m_fEndSize *= g_particleSizeScale;
            this->m_fEndSizeVar *= g_particleSizeScale;
        }

        return true;
    }

    void update(float dt) {
        if (g_disableParticles) {
            if (this->isVisible()) {
                this->setVisible(false);
            }
            return;
        }
        CCParticleSystem::update(dt);
    }
};

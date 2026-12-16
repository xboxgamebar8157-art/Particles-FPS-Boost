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
        return CCParticleSystem::initWithTotalParticles(reduced, v);
    }

    void setTotalParticles(unsigned int tp) {
        if (g_disableParticles) {
            CCParticleSystem::setTotalParticles(1);
            this->setVisible(false);
            return;
        }

        unsigned int reduced = std::max(1u, (tp * static_cast<unsigned int>(g_particlePercentage)) / 100u);
        CCParticleSystem::setTotalParticles(reduced);
    }

    void setVisible(bool visible) {
        if (g_disableParticles) {
            CCParticleSystem::setVisible(false);
            return;
        }
        CCParticleSystem::setVisible(visible);
    }

    void setStartSize(float size) {
        CCParticleSystem::setStartSize(size * g_particleSizeScale);
    }

    void setEndSize(float size) {
        CCParticleSystem::setEndSize(size * g_particleSizeScale);
    }
};

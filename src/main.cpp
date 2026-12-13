#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystem.hpp>

using namespace geode::prelude;

class $modify(CCParticleSystem) {
    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        int percentage = Mod::get()->getSettingValue<int64_t>("particle-percentage");
        unsigned int reduced = std::max(1u, (numberOfParticles * static_cast<unsigned int>(percentage)) / 100u);
        return CCParticleSystem::initWithTotalParticles(reduced, v);
    }

    void setTotalParticles(unsigned int tp) {
        int percentage = Mod::get()->getSettingValue<int64_t>("particle-percentage");
        unsigned int reduced = std::max(1u, (tp * static_cast<unsigned int>(percentage)) / 100u);
        CCParticleSystem::setTotalParticles(reduced);
    }
};

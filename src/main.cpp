#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>

using namespace geode::prelude;

class $modify(CCParticleSystemQuad) {
    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        int percentage = Mod::get()->getSettingValue<int64_t>("particle-percentage");
        unsigned int reduced = std::max(1u, (numberOfParticles * static_cast<unsigned int>(percentage)) / 100u);
        return CCParticleSystemQuad::initWithTotalParticles(reduced, v);
    }
};

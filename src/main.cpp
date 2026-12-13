#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/ParticleGameObject.hpp>

using namespace geode::prelude;

class $modify(CCParticleSystemQuad) {
    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        int percentage = Mod::get()->getSettingValue<int64_t>("particle-percentage");
        unsigned int reduced = std::max(1u, (numberOfParticles * static_cast<unsigned int>(percentage)) / 100u);
        return CCParticleSystemQuad::initWithTotalParticles(reduced, v);
    }
};

class $modify(ParticleGameObject) {
    void updateParticleScale(float scale) {
        ParticleGameObject::updateParticleScale(scale);
        int percentage = Mod::get()->getSettingValue<int64_t>("particle-percentage");
        if (m_particleSystem && percentage < 100) {
            unsigned int currentMax = m_particleSystem->getTotalParticles();
            unsigned int reduced = std::max(1u, (currentMax * static_cast<unsigned int>(percentage)) / 100u);
            m_particleSystem->setTotalParticles(reduced);
        }
    }
};

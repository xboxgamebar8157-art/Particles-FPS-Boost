#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/GameObject.hpp>

using namespace geode::prelude;

class $modify(CCParticleSystemQuad) {
    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        unsigned int reduced = std::max(1u, numberOfParticles / 5);
        return CCParticleSystemQuad::initWithTotalParticles(reduced, v);
    }
};

class $modify(GameObject) {
    void customSetup() {
        GameObject::customSetup();
        this->m_hasNoGlow = true;
    }
};

#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(CCParticleSystemQuad) {
    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        unsigned int reduced = std::max(1u, numberOfParticles / 5);
        return CCParticleSystemQuad::initWithTotalParticles(reduced, v);
    }
};

class $modify(GJBaseGameLayer) {
    void addToSection(GameObject* obj) {
        GJBaseGameLayer::addToSection(obj);
        if (obj && obj->m_isDecoration && (obj->m_objectID % 2 == 0)) {
            obj->setVisible(false);
        }
    }
};

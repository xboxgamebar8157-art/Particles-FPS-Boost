#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/ShaderLayer.hpp>

using namespace geode::prelude;

class $modify(CCParticleSystemQuad) {
    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        unsigned int reduced = std::max(1u, numberOfParticles / 5);
        return CCParticleSystemQuad::initWithTotalParticles(reduced, v);
    }
};

class $modify(ShaderLayer) {
    void preRadialBlurShader() {
        m_state.m_radialBlurValue = 0.f;
        ShaderLayer::preRadialBlurShader();
    }

    void preMotionBlurShader() {
        m_state.m_motionBlurValue = 0.f;
        ShaderLayer::preMotionBlurShader();
    }
};

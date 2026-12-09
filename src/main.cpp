#include <Geode/Geode.hpp>
#include <Geode/modify/ShaderLayer.hpp>

using namespace geode::prelude;

class $modify(ShaderLayer) {
    void prePixelateShader() {
        ShaderLayer::prePixelateShader();

        if (m_renderTexture && m_sprite && !m_state.m_pixelatePixelating) {
            float scale = 0.5f;
            m_renderTexture->updateInternalScale(scale, scale);
        }
    }
};

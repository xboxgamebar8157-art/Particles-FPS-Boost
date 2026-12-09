#include <Geode/Geode.hpp>
#include <Geode/modify/ShaderLayer.hpp>

using namespace geode::prelude;

class $modify(ShaderLayer) {
    void prePixelateShader() {
        ShaderLayer::prePixelateShader();

        if (m_renderTexture && m_shader && !m_state.m_pixelatePixelating) {
            float scale = 0.5f;
            m_state.m_textureScaleX = scale;
            m_state.m_textureScaleY = scale;
            m_renderTexture->updateInternalScale(scale, scale);

            m_shader->use();
            m_shader->setUniformLocationWith2f(m_textureScaleUniform, scale, scale);
            m_shader->setUniformLocationWith2f(m_textureScaleInvUniform, 1.f / scale, 1.f / scale);
        }
    }
};

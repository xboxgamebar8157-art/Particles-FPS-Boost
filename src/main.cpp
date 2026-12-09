#include <Geode/Geode.hpp>
#include <Geode/modify/ShaderLayer.hpp>

using namespace geode::prelude;

class $modify(ShaderLayer) {
    void updateShaderLayer(float dt) {
        ShaderLayer::updateShaderLayer(dt);

        if (m_renderTexture && m_sprite && !m_state.m_pixelatePixelating) {
            float scale = 0.5f; // Giảm 50% độ phân giải shader nhưng giữ nguyên khung hình chuẩn
            m_renderTexture->updateInternalScale(scale, scale);
            m_sprite->setScaleX(1.f / scale);
            m_sprite->setScaleY(1.f / scale);
        }
    }
};

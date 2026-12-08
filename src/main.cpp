#include <Geode/Geode.hpp>
#include <Geode/modify/ShaderLayer.hpp>

using namespace geode::prelude;

class $modify(ShaderLayer) {
    void setupShader(bool shouldReset) {
        ShaderLayer::setupShader(shouldReset);

        if (m_renderTexture && m_sprite) {
            float scale = 0.5f;
            auto size = m_renderTexture->getSprite()->getTexture()->getContentSizeInPixels();

            int newW = std::max(1, (int)(size.width * scale));
            int newH = std::max(1, (int)(size.height * scale));

            m_renderTexture->release();

            auto* director = CCDirector::get();
            float savedScale = director->m_fContentScaleFactor;
            director->m_fContentScaleFactor = 1.f;

            m_renderTexture = CCRenderTexture::create(newW, newH, kCCTexture2DPixelFormat_RGBA8888);

            director->m_fContentScaleFactor = savedScale;
            m_renderTexture->retain();

            m_sprite->setTexture(m_renderTexture->getSprite()->getTexture());
            m_sprite->setTextureRect(CCRect(0.f, 0.f, m_targetTextureSize.width * scale, m_targetTextureSize.height * scale));
            m_sprite->setScale(1.f / scale);
        }
    }
};

#include <Geode/Geode.hpp>
#include <Geode/modify/ShaderLayer.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>

using namespace geode::prelude;

class $modify(ShaderLayer) {
    void visit() {
        if (m_renderTexture) {
            auto* director = CCDirector::get();
            float saved = director->m_fContentScaleFactor;
            director->m_fContentScaleFactor = m_renderTexture->getSprite()->getTexture()->getContentSizeInPixels().height / director->getWinSize().height;
            ShaderLayer::visit();
            director->m_fContentScaleFactor = saved;
        } else {
            ShaderLayer::visit();
        }
    }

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

            m_targetTextureSize = m_targetTextureSize * scale;
            m_textureContentSize = m_textureContentSize * scale;

            m_sprite->setTexture(m_renderTexture->getSprite()->getTexture());
            m_sprite->setTextureRect(CCRect(-1.f, -1.f, m_targetTextureSize.width + 2.f, m_targetTextureSize.height + 2.f));
            m_sprite->setScale(1.f / scale);
        }
    }
};

class $modify(CCParticleSystemQuad) {
    bool initWithTotalParticles(unsigned int numberOfParticles, bool v) {
        unsigned int reduced = std::max(1u, numberOfParticles / 5);
        return CCParticleSystemQuad::initWithTotalParticles(reduced, v);
    }
};

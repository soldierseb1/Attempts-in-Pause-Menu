#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

static int s_sessionAttempts = 0;

class $modify(MyPlayLayer, PlayLayer) {
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        s_sessionAttempts = 1;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        s_sessionAttempts++;
    }
};

class $modify(MyPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto playLayer = PlayLayer::get();
        if (!playLayer || !playLayer->m_level) return;

        int totalAttempts = playLayer->m_level->m_attempts;
        auto text = fmt::format("Session: {} | Total: {}", s_sessionAttempts, totalAttempts);

        auto label = CCLabelBMFont::create(text.c_str(), "goldFont.fnt");
        label->setScale(0.45f);
        label->setPosition({ CCDirector::sharedDirector()->getWinSize().width / 2.f, 28.f });
        this->addChild(label);
    }
};

#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <string>

using namespace geode::prelude;

namespace {
    const char* kModes[] = {"Cubo", "Nave", "Bola", "UFO", "Wave", "Robo", "Spider", "Swing"};
    constexpr int kModeCount = 8;

    const float kSpeeds[] = {0.5f, 0.75f, 1.0f, 1.5f, 2.0f, 3.0f};
    const char* kSpeedNames[] = {"0.5x", "0.75x", "1x", "1.5x", "2x", "3x"};
    constexpr int kSpeedCount = 6;
    constexpr int kSpeedNormal = 2;

    int g_speedIdx = kSpeedNormal;

    int currentMode(PlayerObject* p) {
        if (!p) return 0;
        if (p->m_isShip) return 1;
        if (p->m_isBall) return 2;
        if (p->m_isBird) return 3;
        if (p->m_isDart) return 4;
        if (p->m_isRobot) return 5;
        if (p->m_isSpider) return 6;
        if (p->m_isSwing) return 7;
        return 0;
    }

    void setMode(PlayerObject* p, int mode, bool on) {
        switch (mode) {
            case 1: p->toggleFlyMode(on, false); break;
            case 2: p->toggleRollMode(on, false); break;
            case 3: p->toggleBirdMode(on, false); break;
            case 4: p->toggleDartMode(on, false); break;
            case 5: p->toggleRobotMode(on, false); break;
            case 6: p->toggleSpiderMode(on, false); break;
            case 7: p->toggleSwingMode(on, false); break;
            default: break; // 0 = cubo, nao tem toggle
        }
    }

    void applyMode(PlayerObject* p, int mode) {
        if (!p) return;
        int cur = currentMode(p);
        if (cur == mode) return;
        setMode(p, cur, false);
        setMode(p, mode, true);
    }

    std::string modeLabel(int m) { return std::string("Modo: ") + kModes[m]; }
    std::string speedLabel(int s) { return std::string("Vel: ") + kSpeedNames[s]; }

    void setTimeScale(float v) {
        CCDirector::sharedDirector()->getScheduler()->setTimeScale(v);
    }
}

class $modify(ModosPause, PauseLayer) {
    struct Fields {
        ButtonSprite* modeSpr = nullptr;
        ButtonSprite* speedSpr = nullptr;
        int mode = 0;
    };

    void customSetup() {
        PauseLayer::customSetup();

        auto pl = PlayLayer::get();
        if (!pl) return; // so funciona dentro de fase

        m_fields->mode = currentMode(pl->m_player1);

        CCMenu* menu = nullptr;
        for (auto id : {"right-button-menu", "left-button-menu", "center-button-menu"}) {
            auto node = this->getChildByID(id);
            if (node) menu = typeinfo_cast<CCMenu*>(node);
            if (menu) break;
        }
        if (!menu) {
            auto children = this->getChildren();
            if (children) {
                for (unsigned int i = 0; i < children->count(); i++) {
                    if (auto m = typeinfo_cast<CCMenu*>(children->objectAtIndex(i))) {
                        menu = m;
                        break;
                    }
                }
            }
        }
        if (!menu) {
            log::error("Modos e Velocidade: nao achei nenhum menu na tela de pausa");
            return;
        }

        auto modeSpr = ButtonSprite::create(modeLabel(m_fields->mode).c_str());
        modeSpr->setScale(0.6f);
        m_fields->modeSpr = modeSpr;
        auto modeBtn = CCMenuItemSpriteExtra::create(
            modeSpr, this, menu_selector(ModosPause::onCycleMode)
        );
        modeBtn->setID("cycle-gamemode-button"_spr);

        auto speedSpr = ButtonSprite::create(speedLabel(g_speedIdx).c_str());
        speedSpr->setScale(0.6f);
        m_fields->speedSpr = speedSpr;
        auto speedBtn = CCMenuItemSpriteExtra::create(
            speedSpr, this, menu_selector(ModosPause::onCycleSpeed)
        );
        speedBtn->setID("cycle-speed-button"_spr);

        menu->addChild(modeBtn);
        menu->addChild(speedBtn);

        if (menu->getLayout()) {
            menu->updateLayout();
        } else {
            modeBtn->setPosition({0.f, 0.f});
            speedBtn->setPosition({0.f, -30.f});
        }
    }

    void onCycleMode(CCObject*) {
        auto pl = PlayLayer::get();
        if (!pl) return;
        m_fields->mode = (m_fields->mode + 1) % kModeCount;
        applyMode(pl->m_player1, m_fields->mode);
        applyMode(pl->m_player2, m_fields->mode);
        if (m_fields->modeSpr) {
            m_fields->modeSpr->setString(modeLabel(m_fields->mode).c_str());
        }
    }

    void onCycleSpeed(CCObject*) {
        g_speedIdx = (g_speedIdx + 1) % kSpeedCount;
        setTimeScale(kSpeeds[g_speedIdx]);
        if (m_fields->speedSpr) {
            m_fields->speedSpr->setString(speedLabel(g_speedIdx).c_str());
        }
    }
};

// Sai da fase: volta a velocidade pro normal (senao o menu fica acelerado)
class $modify(ModosPlay, PlayLayer) {
    void onQuit() {
        g_speedIdx = kSpeedNormal;
        setTimeScale(1.0f);
        PlayLayer::onQuit();
    }
};

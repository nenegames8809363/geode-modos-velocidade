#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>

#include <array>
#include <string>

using namespace geode::prelude;

namespace {
    constexpr int kModeCount = 8;
    constexpr int kSpeedCount = 6;
    constexpr int kSpeedNormal = 2;

    constexpr float kPanelWidth = 174.f;
    constexpr float kPanelHeight = 136.f;

    const char* kModeNames[kModeCount] = {
        "Cubo", "Nave", "Bola", "UFO", "Wave", "Robo", "Spider", "Swing"
    };

    // Sprites oficiais do jogo. Caso algum frame não esteja carregado,
    // o mod usa uma abreviação como alternativa.
    const char* kModeSprites[kModeCount] = {
        "player_01_001.png",
        "ship_01_001.png",
        "player_ball_01_001.png",
        "bird_01_001.png",
        "dart_01_001.png",
        "robot_01_001.png",
        "spider_01_001.png",
        "swing_01_001.png"
    };

    const char* kModeFallback[kModeCount] = {
        "C", "N", "B", "U", "W", "R", "SP", "SW"
    };

    constexpr float kSpeeds[kSpeedCount] = {
        0.5f, 0.75f, 1.0f, 1.5f, 2.0f, 3.0f
    };

    const char* kSpeedNames[kSpeedCount] = {
        "0.5x", "0.75x", "1.0x", "1.5x", "2.0x", "3.0x"
    };

    int g_speedIdx = kSpeedNormal;

    int currentMode(PlayerObject* player) {
        if (!player) return 0;
        if (player->m_isShip) return 1;
        if (player->m_isBall) return 2;
        if (player->m_isBird) return 3;
        if (player->m_isDart) return 4;
        if (player->m_isRobot) return 5;
        if (player->m_isSpider) return 6;
        if (player->m_isSwing) return 7;
        return 0;
    }

    void setMode(PlayerObject* player, int mode, bool enabled) {
        if (!player) return;

        switch (mode) {
            case 1: player->toggleFlyMode(enabled, false); break;
            case 2: player->toggleRollMode(enabled, false); break;
            case 3: player->toggleBirdMode(enabled, false); break;
            case 4: player->toggleDartMode(enabled, false); break;
            case 5: player->toggleRobotMode(enabled, false); break;
            case 6: player->toggleSpiderMode(enabled, false); break;
            case 7: player->toggleSwingMode(enabled, false); break;
            default: break; // Cubo: desativar o modo anterior já o restaura.
        }
    }

    void applyMode(PlayerObject* player, int mode) {
        if (!player) return;

        const int oldMode = currentMode(player);
        if (oldMode == mode) return;

        setMode(player, oldMode, false);
        setMode(player, mode, true);
    }

    void setTimeScale(float scale) {
        if (auto director = CCDirector::get()) {
            if (auto scheduler = director->getScheduler()) {
                scheduler->setTimeScale(scale);
            }
        }
    }

    std::string speedLabel() {
        return std::string(kSpeedNames[g_speedIdx]);
    }
}

class $modify(ModosPause, PauseLayer) {
    struct Fields {
        CCNode* panel = nullptr;
        CCLabelBMFont* speedLabel = nullptr;
        std::array<CCMenuItemSpriteExtra*, kModeCount> modeButtons{};
        int mode = 0;
    };

    void customSetup() {
        PauseLayer::customSetup();

        auto playLayer = PlayLayer::get();
        if (!playLayer || !playLayer->m_player1) return;

        m_fields->mode = currentMode(playLayer->m_player1);

        createPanel();
        createCornerButton();
        updateModeHighlight();
    }

    void createCornerButton() {
        auto label = CCLabelBMFont::create("M", "bigFont.fnt");
        if (!label) return;

        auto sprite = CircleButtonSprite::create(
            label, CircleBaseColor::Pink, CircleBaseSize::Small
        );
        if (!sprite) return;

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(ModosPause::onTogglePanel)
        );
        if (!button) return;

        button->setID("modos-velocidade-open-button"_spr);

        // O right-button-menu é o local usado pelos botões da pausa do GD.
        // Não procuramos mais um CCMenu aleatório na árvore inteira.
        if (auto menu = typeinfo_cast<CCMenu*>(this->getChildByID("right-button-menu"))) {
            menu->addChild(button);
            menu->updateLayout();
        } else {
            // Fallback para versões/layouts que não expõem esse menu.
            // Não reutilizar o nome "menu": a variável do if-init também
            // permanece no escopo do bloco else em C++.
            auto fallbackMenu = CCMenu::create();
            if (!fallbackMenu) return;

            fallbackMenu->setID("modos-velocidade-fallback-menu"_spr);
            fallbackMenu->addChild(button);

            auto winSize = CCDirector::get()->getWinSize();
            fallbackMenu->setPosition({winSize.width - 36.f, winSize.height - 36.f});
            this->addChild(fallbackMenu, 50);
        }
    }

    void createPanel() {
        auto winSize = CCDirector::get()->getWinSize();

        auto panel = CCNode::create();
        if (!panel) return;

        panel->setID("modos-velocidade-panel"_spr);
        panel->setContentSize({kPanelWidth, kPanelHeight});
        panel->setAnchorPoint({0.f, 0.f});
        panel->setPosition({
            winSize.width - kPanelWidth - 12.f,
            winSize.height - kPanelHeight - 52.f
        });

        auto background = CCLayerColor::create(
            ccColor4B{18, 22, 32, 232}, kPanelWidth, kPanelHeight
        );
        if (background) {
            background->setAnchorPoint({0.f, 0.f});
            background->setPosition({0.f, 0.f});
            panel->addChild(background, 0);
        }

        auto title = CCLabelBMFont::create("MODOS", "bigFont.fnt");
        if (title) {
            title->setScale(0.42f);
            title->setPosition({kPanelWidth / 2.f, 122.f});
            panel->addChild(title, 2);
        }

        auto itemMenu = CCMenu::create();
        if (!itemMenu) return;
        itemMenu->setAnchorPoint({0.f, 0.f});
        itemMenu->setPosition({0.f, 0.f});
        itemMenu->setContentSize({kPanelWidth, kPanelHeight});
        panel->addChild(itemMenu, 1);

        // Grade 4 x 2: os ícones ficam agrupados dentro do próprio painel.
        constexpr float modeX[4] = {24.f, 66.f, 108.f, 150.f};
        constexpr float modeY[2] = {91.f, 61.f};

        for (int i = 0; i < kModeCount; ++i) {
            auto icon = CCSprite::createWithSpriteFrameName(kModeSprites[i]);
            CCSprite* circle = nullptr;

            if (icon) {
                icon->setScale(0.48f);
                circle = CircleButtonSprite::create(icon);
            } else {
                auto fallback = CCLabelBMFont::create(kModeFallback[i], "bigFont.fnt");
                if (!fallback) continue;
                fallback->setScale(0.65f);
                circle = CircleButtonSprite::create(
                    fallback, CircleBaseColor::Pink, CircleBaseSize::Small
                );
            }

            if (!circle) continue;

            auto button = CCMenuItemSpriteExtra::create(
                circle, this, menu_selector(ModosPause::onSelectMode)
            );
            if (!button) continue;

            button->setTag(i);
            button->setID((std::string("mode-") + kModeNames[i]).c_str());
            button->setPosition({modeX[i % 4], modeY[i / 4]});

            itemMenu->addChild(button);
            m_fields->modeButtons[i] = button;
        }

        auto speedTitle = CCLabelBMFont::create("VELOCIDADE", "bigFont.fnt");
        if (speedTitle) {
            speedTitle->setScale(0.34f);
            speedTitle->setPosition({kPanelWidth / 2.f, 39.f});
            panel->addChild(speedTitle, 2);
        }

        auto makeSpeedButton = [this, itemMenu](const char* text, SEL_MenuHandler selector,
                                                 const char* id, float x) {
            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            if (!label) return;

            auto sprite = CircleButtonSprite::create(
                label, CircleBaseColor::Pink, CircleBaseSize::Small
            );
            if (!sprite) return;

            auto button = CCMenuItemSpriteExtra::create(sprite, this, selector);
            if (!button) return;

            button->setID(id);
            button->setPosition({x, 17.f});
            itemMenu->addChild(button);
        };

        makeSpeedButton("-", menu_selector(ModosPause::onSpeedDown),
                        "speed-down-button", 48.f);
        makeSpeedButton("+", menu_selector(ModosPause::onSpeedUp),
                        "speed-up-button", 126.f);

        m_fields->speedLabel = CCLabelBMFont::create(speedLabel().c_str(), "bigFont.fnt");
        if (m_fields->speedLabel) {
            m_fields->speedLabel->setScale(0.48f);
            m_fields->speedLabel->setPosition({kPanelWidth / 2.f, 17.f});
            panel->addChild(m_fields->speedLabel, 2);
        }

        panel->setVisible(false);
        this->addChild(panel, 60);
        m_fields->panel = panel;
    }

    void updateModeHighlight() {
        for (int i = 0; i < kModeCount; ++i) {
            auto button = m_fields->modeButtons[i];
            if (!button) continue;
            button->setOpacity(i == m_fields->mode ? 255 : 145);
        }
    }

    void updateSpeedLabel() {
        if (m_fields->speedLabel) {
            m_fields->speedLabel->setString(speedLabel().c_str());
        }
    }

    void onTogglePanel(CCObject*) {
        if (m_fields->panel) {
            m_fields->panel->setVisible(!m_fields->panel->isVisible());
        }
    }

    void onSelectMode(CCObject* sender) {
        auto playLayer = PlayLayer::get();
        if (!playLayer || !sender) return;

        auto button = typeinfo_cast<CCMenuItemSpriteExtra*>(sender);
        if (!button) return;

        const int selectedMode = button->getTag();
        if (selectedMode < 0 || selectedMode >= kModeCount) return;

        m_fields->mode = selectedMode;
        applyMode(playLayer->m_player1, selectedMode);
        applyMode(playLayer->m_player2, selectedMode);
        updateModeHighlight();
    }

    void onSpeedDown(CCObject*) {
        changeSpeed(-1);
    }

    void onSpeedUp(CCObject*) {
        changeSpeed(1);
    }

    void changeSpeed(int direction) {
        g_speedIdx += direction;
        if (g_speedIdx < 0) g_speedIdx = 0;
        if (g_speedIdx >= kSpeedCount) g_speedIdx = kSpeedCount - 1;

        setTimeScale(kSpeeds[g_speedIdx]);
        updateSpeedLabel();
    }
};

// Ao sair da fase, evita deixar o jogo inteiro acelerado no menu.
class $modify(ModosPlay, PlayLayer) {
    void onQuit() {
        g_speedIdx = kSpeedNormal;
        setTimeScale(1.0f);
        PlayLayer::onQuit();
    }
};

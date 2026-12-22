#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// ChatGPT Tools: botón flotante dentro de las partidas.
class $modify(ChatGPTToolsPlayLayer, PlayLayer) {
    void onEnter() override {
        PlayLayer::onEnter();

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition(CCPointZero);

        auto label = CCLabelBMFont::create("AI", "bigFont.fnt");
        if (!label) return;

        auto button = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(ChatGPTToolsPlayLayer::onChatGPTToolsMenu)
        );
        if (!button) return;

        button->setScale(0.55f);
        button->setPosition({winSize.width - 32.f, winSize.height * 0.62f});
        menu->addChild(button);
        this->addChild(menu, 1000);
    }

    void onChatGPTToolsMenu(CCObject*) {
        bool noDeath = Mod::get()->getSettingValue<bool>("noclipEnabled");
        bool speed = Mod::get()->getSettingValue<bool>("speedhackEnabled");
        bool hitboxes = Mod::get()->getSettingValue<bool>("hitboxViewerEnabled");
        bool fps = Mod::get()->getSettingValue<bool>("fpsCounterEnabled");

        auto message = fmt::format(
            "No Death: {}\nSpeedhack: {}\nHitbox Viewer: {}\nFPS Counter: {}\n\n"
            "Puedes cambiar las opciones en Geode > Mods > ChatGPT Tools.",
            noDeath ? "ON" : "OFF",
            speed ? "ON" : "OFF",
            hitboxes ? "ON" : "OFF",
            fps ? "ON" : "OFF"
        );

        FLAlertLayer::create("ChatGPT Tools", message, "Cerrar")->show();
    }

    void destroyPlayer(PlayerObject* player, GameObject* cause) {
        if (Mod::get()->getSettingValue<bool>("noclipEnabled")) {
            log::info("ChatGPT Tools: se evitó una muerte.");
            return;
        }

        PlayLayer::destroyPlayer(player, cause);
    }
};

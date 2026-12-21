#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// ChatGPT Tools 1.0.0
// Nota: esta primera versión evita la rutina de muerte cuando está activada.
// No es todavía un bypass completo de colisiones: algunos objetos seguirán
// interactuando con el jugador de la forma habitual.

class $modify(ChatGPTToolsPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* cause) {
        if (Mod::get()->getSettingValue<bool>("noclipEnabled")) {
            log::info("ChatGPT Tools: se evitó una muerte.");
            return;
        }

        PlayLayer::destroyPlayer(player, cause);
    }
};

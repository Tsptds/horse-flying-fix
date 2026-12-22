#include "GameEventHandler.h"
#include "Hooks.h"
#include "ModSettings.h"

namespace this_plugin {
    void GameEventHandler::onLoad(std::string_view pluginName) {
        INFO("onLoad()");
        Hooks::install();
        plugin_name = pluginName;
    }

    void GameEventHandler::onPostLoad() {
        INFO("onPostLoad()");
    }

    void GameEventHandler::onPostPostLoad() {
        INFO("onPostPostLoad()");
        ModSettings::ReadINI(plugin_name);
    }

    void GameEventHandler::onInputLoaded() {
        INFO("onInputLoaded()");
    }

    void GameEventHandler::onDataLoaded() {
        INFO("onDataLoaded()");
    }

    void GameEventHandler::onNewGame() {
        INFO("onNewGame()");
    }

    void GameEventHandler::onPreLoadGame() {
        INFO("onPreLoadGame()");
    }

    void GameEventHandler::onPostLoadGame() {
        INFO("onPostLoadGame()");
    }

    void GameEventHandler::onSaveGame() {
        INFO("onSaveGame()");
    }

    void GameEventHandler::onDeleteGame() {
        INFO("onDeleteGame()");
    }
}
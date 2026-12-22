#include "Plugin.h"
#include "LogSetup.h"

#include "GameEventHandler.h"
#include "Util.h"

extern "C" DLLEXPORT bool SKSEPlugin_Load(const SKSE::LoadInterface *skse)
{
    LogSetup::initializeLogging();

    // Configure the plugin information in CMakeLists.txt
    INFO("'{} {}' by {} / Skyrim '{}'", Plugin::Name, Plugin::VersionString, Plugin::Author, REL::Module::get().version().string());
    // Logging is set up by LogSetup above. Raise trampolineSize if you add more hooks.
    SKSE::Init(skse, {.log = false, .trampoline = true, .trampolineSize = 64});

    this_plugin::GameEventHandler::getInstance().onLoad(Plugin::Name);
    INFO("{} loaded.", Plugin::Name);
    return true;
}
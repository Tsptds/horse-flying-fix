#pragma once

namespace ModSettings
{
    // Settings register themselves with REX::FIniSettingStore when constructed.
    inline REX::TIniSetting<bool> BoolSetting{"Settings", "bBoolSetting", true};

    inline void ReadINI(std::string_view pluginName)
    {
        INFO("Reading INI");

        // FSettingStore keeps string_views of these paths, so they must outlive the store.
        static const std::string baseIni = std::format("Data/SKSE/Plugins/{}.ini", pluginName);
        static const std::string userIni = std::format("Data/SKSE/Plugins/{}Custom.ini", pluginName);

        const auto ini = REX::FIniSettingStore::GetSingleton();
        ini->Init(baseIni.c_str(), userIni.c_str());
        ini->Load();
    }
}

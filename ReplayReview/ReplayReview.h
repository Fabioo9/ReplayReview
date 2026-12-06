#pragma once

#include "bakkesmod/plugin/bakkesmodplugin.h"
#include "bakkesmod/plugin/pluginwindow.h"
#include "bakkesmod/plugin/PluginSettingsWindow.h"
#include "HUD.h"

constexpr auto plugin_version = "0.3.0";

class ReplayReview: public BakkesMod::Plugin::BakkesModPlugin, public BakkesMod::Plugin::PluginSettingsWindow
{
    virtual void onLoad();
    virtual void onUnload();
    void Render(CanvasWrapper canvas);
    std::string menuTitle_ = "Replay Review Plugin";

public:
    void RenderSettings() override;
    std::string GetPluginName() override;
    void SetImGuiContext(uintptr_t ctx) override;
};
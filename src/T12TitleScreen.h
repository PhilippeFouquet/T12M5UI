#pragma once
#include "T12Screen.h"

class T12M5UI;

class T12TitleScreen : public T12Screen
{
public:
    T12TitleScreen(T12M5UI &ui, const String &appName, const String &version, const String &subtitle = "");
    const char *title() const override { return _appName.c_str(); }

    void setTargets(const String &startScreenId, const String &setupScreenId)
    {
        _startId = startScreenId;
        _setupId = setupScreenId;
    }

    void onDraw(T12App &app, LovyanGFX &gfx) override;
    void onTouch(T12App &app, int x, int y) override;
    void onAction(T12App &app, T12InputAction action) override;

private:
    T12M5UI &_ui;
    String _appName;
    String _version;
    String _subtitle;
    String _startId = "app";
    String _setupId = "setup";
};

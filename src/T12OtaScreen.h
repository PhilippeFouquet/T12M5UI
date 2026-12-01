#pragma once
#include "T12Screen.h"

class T12M5UI;

class T12OtaScreen : public T12Screen
{
public:
    T12OtaScreen(T12M5UI &ui, const String &nextScreenId = "title")
        : _ui(ui), _nextScreenId(nextScreenId) {}

    const char *title() const override { return "Firmware Update"; }

    void setReleaseInfo(const T12ReleaseInfo &info)
    {
        _info = info;
        _installing = false;
        _progress = -1;
        _statusText = "";
        requestRedraw();
    }

    void setNextScreen(const String &nextScreenId) { _nextScreenId = nextScreenId; }

    void onDraw(T12App &app, LovyanGFX &gfx) override;
    void onTouch(T12App &app, int x, int y) override;
    void onAction(T12App &app, T12InputAction action) override;

private:
    void triggerUpgrade(T12App &app);
    void drawProgress(LovyanGFX &gfx, const String &status, int pct);

    T12M5UI &_ui;
    String _nextScreenId;
    T12ReleaseInfo _info;
    bool _installing = false;
    int _progress = -1;
    String _statusText;
};

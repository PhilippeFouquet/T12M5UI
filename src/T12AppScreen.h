#pragma once
#include "T12Screen.h"

class T12M5UI;

class T12AppScreen : public T12Screen
{
public:
    T12AppScreen(T12M5UI &ui, const String &screenTitle = "Monitor")
        : _ui(ui), _title(screenTitle) {}

    const char *title() const override { return _title.c_str(); }

    void setNavTargets(const String &leftId, const String &leftLabel,
                       const String &rightId, const String &rightLabel)
    {
        _leftId = leftId;
        _leftLabel = leftLabel;
        _rightId = rightId;
        _rightLabel = rightLabel;
    }

    void onDraw(T12App &app, LovyanGFX &gfx) override;
    void onTouch(T12App &app, int x, int y) override;
    void onAction(T12App &app, T12InputAction action) override;

protected:
    virtual void drawBody(T12App &app, LovyanGFX &gfx) {}
    T12M5UI &ui() { return _ui; }

private:
    T12M5UI &_ui;
    String _title;
    String _leftId = "setup";
    String _leftLabel = "Setup";
    String _rightId = "custom";
    String _rightLabel = "Sensors";
};

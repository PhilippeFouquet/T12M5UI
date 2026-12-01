#pragma once
#include "T12Screen.h"

class T12M5UI;

class T12CustomScreen : public T12Screen
{
public:
    T12CustomScreen(T12M5UI &ui, const String &screenTitle, const String &backScreenId = "app")
        : _ui(ui), _title(screenTitle), _backId(backScreenId) {}

    const char *title() const override { return _title.c_str(); }

    void onDraw(T12App &app, LovyanGFX &gfx) override;
    void onTouch(T12App &app, int x, int y) override;
    void onAction(T12App &app, T12InputAction action) override;

protected:
    virtual void drawCustom(T12App &app, LovyanGFX &gfx) {}
    T12M5UI &ui() { return _ui; }

private:
    T12M5UI &_ui;
    String _title;
    String _backId;
};

#pragma once
#include <Arduino.h>
#include <M5Unified.h>
#include <T12Iot.h>

enum class T12InputAction
{
    None,
    Left,   // BtnA / Left softkey
    Select, // BtnB / Center softkey
    Right   // BtnC / Right softkey
};

class T12Screen
{
public:
    virtual ~T12Screen() = default;
    virtual const char *title() const = 0;
    virtual void onEnter(T12App &app) {}
    virtual void onDraw(T12App &app, LovyanGFX &gfx) = 0;
    virtual void onUpdate(T12App &app) {}
    virtual void onTouch(T12App &app, int x, int y) {}
    virtual void onAction(T12App &app, T12InputAction action) {}

    void requestRedraw() { _dirty = true; }
    bool isDirty() const { return _dirty; }
    void clearDirty() { _dirty = false; }

protected:
    // Proportional footer button geometry that adapts to Core2 (320x240), StickC (240x135), Tab5, etc.
    int footerBtnH(LovyanGFX &gfx) const { return (gfx.height() >= 200) ? 38 : 26; }
    int footerBtnY(LovyanGFX &gfx) const { return gfx.height() - footerBtnH(gfx) - 6; }
    uint8_t titleTextSize(LovyanGFX &gfx) const { return (gfx.width() >= 300) ? 2 : 1; }

private:
    bool _dirty = true;
};

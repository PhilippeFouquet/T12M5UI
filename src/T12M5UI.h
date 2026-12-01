#pragma once
#include <Arduino.h>
#include <M5Unified.h>
#include <T12Iot.h>
#include <vector>

#include "T12AppScreen.h"
#include "T12CustomScreen.h"
#include "T12OtaScreen.h"
#include "T12Screen.h"
#include "T12SetupScreen.h"
#include "T12TitleScreen.h"

#ifndef T12M5UI_VERSION
#define T12M5UI_VERSION "0.0.0"
#endif

class T12M5UI
{
public:
    void begin();
    void registerScreen(const String &id, T12Screen *screen);
    bool setScreen(const String &id, T12App &app);
    void update(T12App &app);
    void drawStatusBar(T12App &app);

    int contentTop() const { return _barHeight + 2; }
    int contentHeight() const { return M5.Display.height() - contentTop(); }
    String uiVersion() const { return String(T12M5UI_VERSION); }

private:
    void ensureCanvas();

    struct Entry
    {
        String id;
        T12Screen *screen;
    };
    std::vector<Entry> _screens;
    T12Screen *_current = nullptr;
    unsigned long _lastBarDraw = 0;

    int _barHeight = 24;
    M5Canvas _canvas{&M5.Display};
    M5Canvas _barCanvas{&M5.Display};
    bool _canvasReady = false;
    bool _useSprite = false;
};

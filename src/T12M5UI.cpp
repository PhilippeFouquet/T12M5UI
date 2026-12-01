#include "T12M5UI.h"

void T12M5UI::ensureCanvas()
{
    if (_canvasReady)
        return;

    // Auto-orient landscape on tiny portrait boards like StickC Plus (135x240 -> 240x135)
    if (M5.Display.width() < M5.Display.height())
    {
        M5.Display.setRotation(1);
    }

    int w = M5.Display.width();
    int h = M5.Display.height();
    _barHeight = (h >= 200) ? 24 : 18;
    int bodyH = h - (_barHeight + 2);

    _barCanvas.setPsram(psramFound());
    _barCanvas.setColorDepth(16);
    bool barOk = _barCanvas.createSprite(w, _barHeight);

    _canvas.setPsram(psramFound());
    _canvas.setColorDepth(16);
    bool bodyOk = _canvas.createSprite(w, bodyH);

    _useSprite = (barOk && bodyOk);
    _canvasReady = true;
}

void T12M5UI::begin()
{
    ensureCanvas();
}

void T12M5UI::registerScreen(const String &id, T12Screen *screen)
{
    _screens.push_back({id, screen});
}

bool T12M5UI::setScreen(const String &id, T12App &app)
{
    ensureCanvas();
    for (auto &entry : _screens)
    {
        if (entry.id == id)
        {
            _current = entry.screen;
            _current->onEnter(app);
            _current->requestRedraw();
            drawStatusBar(app);
            return true;
        }
    }
    return false;
}

void T12M5UI::drawStatusBar(T12App &app)
{
    ensureCanvas();
    int w = M5.Display.width();
    LovyanGFX &gfx = _useSprite ? static_cast<LovyanGFX &>(_barCanvas) : static_cast<LovyanGFX &>(M5.Display);

    gfx.fillRect(0, 0, w, _barHeight, TFT_NAVY);
    gfx.setTextSize(1);
    gfx.setTextColor(TFT_WHITE, TFT_NAVY);

    int textY = (_barHeight - 8) / 2;
    gfx.setCursor(6, textY);
    gfx.print(_current ? _current->title() : "T12Iot");

    int bat = M5.Power.getBatteryLevel();
    String status = (w >= 280)
                        ? (String(app.storage.isMounted() ? "SD " : "-- ") +
                           String(app.net.isConnected() ? "WiFi " : "Off  ") +
                           String(bat) + "% " + app.net.shortTimeString())
                        : (String(app.net.isConnected() ? "W " : "- ") + String(bat) + "%");

    gfx.setTextDatum(TR_DATUM);
    gfx.drawString(status, w - 6, textY);
    gfx.setTextDatum(TL_DATUM);

    if (_useSprite)
    {
        _barCanvas.pushSprite(0, 0);
    }
    _lastBarDraw = millis();
}

void T12M5UI::update(T12App &app)
{
    ensureCanvas();
    if (millis() - _lastBarDraw > 5000)
    {
        drawStatusBar(app);
    }

    if (!_current)
        return;

    // 1. Touch input (Core2, CoreS3, Tough, Tab5)
    if (M5.Touch.isEnabled())
    {
        auto t = M5.Touch.getDetail();
        if (t.wasPressed())
        {
            int localY = t.y - contentTop();
            if (localY >= 0)
            {
                _current->onTouch(app, t.x, localY);
            }
        }
    }

    // 2. Physical button input (Basic, Gray, Fire, StickC Plus, Cardputer, or Core2 BtnA/B/C)
    if (M5.BtnA.wasPressed())
        _current->onAction(app, T12InputAction::Left);
    if (M5.BtnB.wasPressed())
        _current->onAction(app, T12InputAction::Select);
    if (M5.BtnC.wasPressed())
        _current->onAction(app, T12InputAction::Right);

    _current->onUpdate(app);

    if (_current->isDirty())
    {
        if (_useSprite)
        {
            _current->onDraw(app, _canvas);
            _canvas.pushSprite(0, contentTop());
        }
        else
        {
            M5.Display.setClipRect(0, contentTop(), M5.Display.width(), contentHeight());
            _current->onDraw(app, M5.Display);
            M5.Display.clearClipRect();
        }
        _current->clearDirty();
    }
}

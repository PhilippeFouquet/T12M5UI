#include "T12TitleScreen.h"
#include "T12M5UI.h"

T12TitleScreen::T12TitleScreen(T12M5UI &ui, const String &appName, const String &version, const String &subtitle)
    : _ui(ui), _appName(appName), _version(version), _subtitle(subtitle)
{
    if (_version.startsWith("v") || _version.startsWith("V"))
    {
        _version.remove(0, 1);
    }
}

void T12TitleScreen::onDraw(T12App &app, LovyanGFX &gfx)
{
    int w = gfx.width();
    int h = gfx.height();
    int btnH = footerBtnH(gfx);
    int btnY = footerBtnY(gfx);
    uint8_t txtSz = titleTextSize(gfx);

    gfx.fillRect(0, 0, w, h, TFT_BLACK);

    gfx.setTextDatum(MC_DATUM);
    gfx.setTextColor(TFT_CYAN, TFT_BLACK);
    gfx.setTextSize((w >= 300) ? 3 : 2);
    gfx.drawString(_appName, w / 2, h * 0.24);

    gfx.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    gfx.setTextSize(txtSz);
    gfx.drawString("v" + _version, w / 2, h * 0.44);

    if (!_subtitle.isEmpty())
    {
        gfx.setTextSize(1);
        gfx.drawString(_subtitle, w / 2, h * 0.58);
    }

    int halfW = (w - 30) / 2;
    gfx.fillRoundRect(10, btnY, halfW, btnH, 6, TFT_DARKGREEN);
    gfx.drawRoundRect(10, btnY, halfW, btnH, 6, TFT_WHITE);
    gfx.setTextColor(TFT_WHITE, TFT_DARKGREEN);
    gfx.setTextSize(txtSz);
    gfx.drawString("Start", 10 + halfW / 2, btnY + btnH / 2);

    gfx.fillRoundRect(w - 10 - halfW, btnY, halfW, btnH, 6, TFT_NAVY);
    gfx.drawRoundRect(w - 10 - halfW, btnY, halfW, btnH, 6, TFT_WHITE);
    gfx.setTextColor(TFT_WHITE, TFT_NAVY);
    gfx.drawString("Setup", w - 10 - halfW / 2, btnY + btnH / 2);
    gfx.setTextDatum(TL_DATUM);
}

void T12TitleScreen::onTouch(T12App &app, int x, int y)
{
    if (y < footerBtnY(M5.Display))
        return;
    if (x < M5.Display.width() / 2)
        _ui.setScreen(_startId, app);
    else
        _ui.setScreen(_setupId, app);
}

void T12TitleScreen::onAction(T12App &app, T12InputAction action)
{
    if (action == T12InputAction::Left || action == T12InputAction::Select)
    {
        _ui.setScreen(_startId, app);
    }
    else if (action == T12InputAction::Right)
    {
        _ui.setScreen(_setupId, app);
    }
}

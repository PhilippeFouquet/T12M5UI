#include "T12AppScreen.h"
#include "T12M5UI.h"

void T12AppScreen::onDraw(T12App &app, LovyanGFX &gfx)
{
    int w = gfx.width();
    int h = gfx.height();
    int btnH = footerBtnH(gfx);
    int btnY = footerBtnY(gfx);
    uint8_t txtSz = titleTextSize(gfx);

    gfx.fillRect(0, 0, w, h, TFT_BLACK);
    drawBody(app, gfx);

    int halfW = (w - 30) / 2;
    gfx.fillRoundRect(10, btnY, halfW, btnH, 6, TFT_NAVY);
    gfx.drawRoundRect(10, btnY, halfW, btnH, 6, TFT_WHITE);
    gfx.fillRoundRect(w - 10 - halfW, btnY, halfW, btnH, 6, TFT_DARKCYAN);
    gfx.drawRoundRect(w - 10 - halfW, btnY, halfW, btnH, 6, TFT_WHITE);

    gfx.setTextDatum(MC_DATUM);
    gfx.setTextSize(txtSz);
    gfx.setTextColor(TFT_WHITE, TFT_NAVY);
    gfx.drawString(_leftLabel, 10 + halfW / 2, btnY + btnH / 2);
    gfx.setTextColor(TFT_WHITE, TFT_DARKCYAN);
    gfx.drawString(_rightLabel, w - 10 - halfW / 2, btnY + btnH / 2);
    gfx.setTextDatum(TL_DATUM);
}

void T12AppScreen::onTouch(T12App &app, int x, int y)
{
    if (y < footerBtnY(M5.Display))
        return;
    if (x < M5.Display.width() / 2 && !_leftId.isEmpty())
    {
        _ui.setScreen(_leftId, app);
    }
    else if (x >= M5.Display.width() / 2 && !_rightId.isEmpty())
    {
        _ui.setScreen(_rightId, app);
    }
}

void T12AppScreen::onAction(T12App &app, T12InputAction action)
{
    if (action == T12InputAction::Left && !_leftId.isEmpty())
    {
        _ui.setScreen(_leftId, app);
    }
    else if (action == T12InputAction::Right && !_rightId.isEmpty())
    {
        _ui.setScreen(_rightId, app);
    }
}

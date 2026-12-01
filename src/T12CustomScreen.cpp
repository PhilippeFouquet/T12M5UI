#include "T12CustomScreen.h"
#include "T12M5UI.h"

void T12CustomScreen::onDraw(T12App &app, LovyanGFX &gfx)
{
    int w = gfx.width();
    int h = gfx.height();
    int btnH = footerBtnH(gfx);
    int btnY = footerBtnY(gfx);

    gfx.fillRect(0, 0, w, h, TFT_BLACK);
    drawCustom(app, gfx);

    int btnW = w / 3;
    int btnX = (w - btnW) / 2;
    gfx.fillRoundRect(btnX, btnY, btnW, btnH, 6, TFT_DARKGREY);
    gfx.drawRoundRect(btnX, btnY, btnW, btnH, 6, TFT_WHITE);
    gfx.setTextDatum(MC_DATUM);
    gfx.setTextSize(titleTextSize(gfx));
    gfx.setTextColor(TFT_WHITE, TFT_DARKGREY);
    gfx.drawString("Back", w / 2, btnY + btnH / 2);
    gfx.setTextDatum(TL_DATUM);
}

void T12CustomScreen::onTouch(T12App &app, int x, int y)
{
    if (y >= footerBtnY(M5.Display))
    {
        _ui.setScreen(_backId, app);
    }
}

void T12CustomScreen::onAction(T12App &app, T12InputAction action)
{
    if (action != T12InputAction::None)
    {
        _ui.setScreen(_backId, app);
    }
}

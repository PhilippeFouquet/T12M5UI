#include "T12OtaScreen.h"
#include "T12M5UI.h"

void T12OtaScreen::drawProgress(LovyanGFX &gfx, const String &status, int pct)
{
    int w = gfx.width();
    int h = gfx.height();
    gfx.fillRect(0, 0, w, h, TFT_BLACK);

    gfx.setTextColor(TFT_CYAN, TFT_BLACK);
    gfx.setTextSize(titleTextSize(gfx));
    gfx.setCursor(10, 12);
    gfx.printf("Upgrading %s", _info.latestTag.c_str());

    gfx.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    gfx.setTextSize(1);
    gfx.setCursor(10, 38);
    gfx.println(status);

    if (pct >= 0)
    {
        int barX = 10, barY = h / 2 - 12, barW = w - 20, barH = 22;
        gfx.drawRect(barX, barY, barW, barH, TFT_WHITE);
        int fillW = ((barW - 4) * pct) / 100;
        gfx.fillRect(barX + 2, barY + 2, fillW, barH - 4, TFT_GREEN);

        gfx.setTextSize(titleTextSize(gfx));
        gfx.setTextColor(TFT_WHITE, TFT_BLACK);
        gfx.setCursor(10, barY + barH + 10);
        gfx.printf("%d%%", pct);
    }
}

void T12OtaScreen::onDraw(T12App &app, LovyanGFX &gfx)
{
    if (_installing)
    {
        drawProgress(gfx, _statusText, _progress);
        return;
    }

    int w = gfx.width();
    int h = gfx.height();
    int btnH = footerBtnH(gfx);
    int btnY = footerBtnY(gfx);
    uint8_t txtSz = titleTextSize(gfx);

    gfx.fillRect(0, 0, w, h, TFT_BLACK);

    gfx.setTextColor(TFT_CYAN, TFT_BLACK);
    gfx.setTextSize(txtSz);
    gfx.setCursor(10, 10);
    gfx.println(_info.updateAvailable ? "New Firmware!" : "Firmware Status");

    gfx.setTextColor(TFT_WHITE, TFT_BLACK);
    gfx.setTextSize(1);
    gfx.setCursor(10, 36);
    gfx.printf("Installed: v%s", _info.currentVersion.c_str());

    gfx.setCursor(10, 54);
    if (_info.checkSucceeded)
    {
        gfx.printf("Available: %s (%d dl)", _info.latestTag.c_str(), _info.downloadCount);
    }
    else
    {
        gfx.setTextColor(TFT_ORANGE, TFT_BLACK);
        gfx.printf("%s", _info.errorMessage.c_str());
    }

    gfx.setTextDatum(MC_DATUM);
    gfx.setTextSize(txtSz);

    if (_info.updateAvailable)
    {
        int halfW = (w - 30) / 2;
        gfx.fillRoundRect(10, btnY, halfW, btnH, 6, TFT_DARKGREEN);
        gfx.drawRoundRect(10, btnY, halfW, btnH, 6, TFT_WHITE);
        gfx.setTextColor(TFT_WHITE, TFT_DARKGREEN);
        gfx.drawString("Upgrade", 10 + halfW / 2, btnY + btnH / 2);

        gfx.fillRoundRect(w - 10 - halfW, btnY, halfW, btnH, 6, TFT_DARKGREY);
        gfx.drawRoundRect(w - 10 - halfW, btnY, halfW, btnH, 6, TFT_WHITE);
        gfx.setTextColor(TFT_WHITE, TFT_DARKGREY);
        gfx.drawString("Skip", w - 10 - halfW / 2, btnY + btnH / 2);
    }
    else
    {
        int btnW = w / 2;
        int btnX = (w - btnW) / 2;
        gfx.fillRoundRect(btnX, btnY, btnW, btnH, 6, TFT_NAVY);
        gfx.drawRoundRect(btnX, btnY, btnW, btnH, 6, TFT_WHITE);
        gfx.setTextColor(TFT_WHITE, TFT_NAVY);
        gfx.drawString("Continue", w / 2, btnY + btnH / 2);
    }
    gfx.setTextDatum(TL_DATUM);
}

void T12OtaScreen::triggerUpgrade(T12App &app)
{
    if (_installing || !_info.updateAvailable)
        return;

    _installing = true;
    M5.Power.setVibration(128);
    delay(80);
    M5.Power.setVibration(0);

    app.storage.log("INFO", "Starting OTA upgrade to " + _info.latestTag, app.net.nowString());

    String err;
    bool ok = T12OTA::installUpdate(
        _info.downloadUrl,
        [this, &app](int pct)
        {
            _progress = pct;
            requestRedraw();
            _ui.update(app);
        },
        [this, &app](const String &status)
        {
            _statusText = status;
            requestRedraw();
            _ui.update(app);
        },
        &err);

    if (!ok)
    {
        _installing = false;
        _info.updateAvailable = false;
        _info.checkSucceeded = false;
        _info.errorMessage = "Failed: " + err;
        app.storage.log("ERROR", _info.errorMessage, app.net.nowString());
        requestRedraw();
    }
}

void T12OtaScreen::onTouch(T12App &app, int x, int y)
{
    if (_installing)
        return;
    int w = M5.Display.width();
    int btnY = footerBtnY(M5.Display);
    if (y < btnY)
        return;

    if (_info.updateAvailable)
    {
        if (x < w / 2)
            triggerUpgrade(app);
        else
            _ui.setScreen(_nextScreenId, app);
    }
    else
    {
        _ui.setScreen(_nextScreenId, app);
    }
}

void T12OtaScreen::onAction(T12App &app, T12InputAction action)
{
    if (_installing)
        return;
    if (_info.updateAvailable)
    {
        if (action == T12InputAction::Left)
            triggerUpgrade(app);
        else if (action == T12InputAction::Right)
            _ui.setScreen(_nextScreenId, app);
    }
    else if (action != T12InputAction::None)
    {
        _ui.setScreen(_nextScreenId, app);
    }
}

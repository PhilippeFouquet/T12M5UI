#include "T12SetupScreen.h"
#include "T12M5UI.h"

void T12SetupScreen::addToggle(const String &label, const String &section, const String &key)
{
    T12SetupItem item;
    item.type = T12SetupItem::Toggle;
    item.label = label;
    item.section = section;
    item.key = key;
    _items.push_back(item);
}

void T12SetupScreen::addStepper(const String &label, const String &section, const String &key,
                                int step, int minVal, int maxVal)
{
    T12SetupItem item;
    item.type = T12SetupItem::IntStepper;
    item.label = label;
    item.section = section;
    item.key = key;
    item.step = step;
    item.minVal = minVal;
    item.maxVal = maxVal;
    _items.push_back(item);
}

void T12SetupScreen::addAction(const String &label, std::function<void(T12App &)> callback)
{
    T12SetupItem item;
    item.type = T12SetupItem::Action;
    item.label = label;
    item.onAction = callback;
    _items.push_back(item);
}

void T12SetupScreen::applyItemDelta(T12App &app, size_t idx, int dir)
{
    if (idx >= _items.size())
        return;
    auto &it = _items[idx];
    auto sec = app.config.section(it.section.c_str());

    if (it.type == T12SetupItem::Toggle)
    {
        sec.setBool(it.key.c_str(), !sec.getBool(it.key.c_str(), false));
    }
    else if (it.type == T12SetupItem::IntStepper)
    {
        int cur = sec.getInt(it.key.c_str(), it.minVal);
        int next = constrain(cur + dir * it.step, it.minVal, it.maxVal);
        sec.setInt(it.key.c_str(), next);
    }
    else if (it.type == T12SetupItem::Action && it.onAction)
    {
        it.onAction(app);
    }
    requestRedraw();
}

void T12SetupScreen::onDraw(T12App &app, LovyanGFX &gfx)
{
    int w = gfx.width();
    int h = gfx.height();
    int btnH = footerBtnH(gfx);
    int btnY = footerBtnY(gfx);
    int rowH = (h >= 200) ? 34 : 22;
    int rowGap = rowH + 4;

    gfx.fillRect(0, 0, w, h, TFT_BLACK);
    gfx.setTextSize(1);

    int y = 4;
    for (size_t i = 0; i < _items.size() && (y + rowH) < btnY; ++i)
    {
        auto &it = _items[i];
        uint16_t border = (i == _selectedIdx) ? TFT_CYAN : TFT_DARKGREY;
        gfx.drawRoundRect(6, y, w - 12, rowH, 5, border);
        gfx.setTextColor(TFT_WHITE, TFT_BLACK);
        gfx.setCursor(12, y + (rowH - 8) / 2);
        gfx.print(it.label);

        int ctrlW = (w >= 300) ? 68 : 48;
        int rightX = w - 10 - ctrlW;

        if (it.type == T12SetupItem::Toggle)
        {
            bool val = app.config.section(it.section.c_str()).getBool(it.key.c_str(), false);
            uint16_t col = val ? TFT_DARKGREEN : TFT_MAROON;
            gfx.fillRoundRect(rightX, y + 3, ctrlW, rowH - 6, 4, col);
            gfx.setTextDatum(MC_DATUM);
            gfx.setTextColor(TFT_WHITE, col);
            gfx.drawString(val ? "ON" : "OFF", rightX + ctrlW / 2, y + rowH / 2);
            gfx.setTextDatum(TL_DATUM);
        }
        else if (it.type == T12SetupItem::IntStepper)
        {
            int val = app.config.section(it.section.c_str()).getInt(it.key.c_str(), it.minVal);
            int bW = (w >= 300) ? 28 : 20;
            int minusX = w - 10 - (bW * 2 + 38);
            int plusX = w - 10 - bW;
            gfx.fillRoundRect(minusX, y + 3, bW, rowH - 6, 4, TFT_DARKGREY);
            gfx.fillRoundRect(plusX, y + 3, bW, rowH - 6, 4, TFT_DARKGREY);
            gfx.setTextDatum(MC_DATUM);
            gfx.setTextColor(TFT_WHITE, TFT_DARKGREY);
            gfx.drawString("-", minusX + bW / 2, y + rowH / 2);
            gfx.drawString("+", plusX + bW / 2, y + rowH / 2);
            gfx.setTextColor(TFT_CYAN, TFT_BLACK);
            gfx.drawString(String(val), minusX + bW + 19, y + rowH / 2);
            gfx.setTextDatum(TL_DATUM);
        }
        else if (it.type == T12SetupItem::Action)
        {
            gfx.fillRoundRect(rightX, y + 3, ctrlW, rowH - 6, 4, TFT_NAVY);
            gfx.setTextDatum(MC_DATUM);
            gfx.setTextColor(TFT_WHITE, TFT_NAVY);
            gfx.drawString("Run", rightX + ctrlW / 2, y + rowH / 2);
            gfx.setTextDatum(TL_DATUM);
        }
        y += rowGap;
    }

    int saveW = w / 2;
    gfx.fillRoundRect((w - saveW) / 2, btnY, saveW, btnH, 6, TFT_DARKGREEN);
    gfx.drawRoundRect((w - saveW) / 2, btnY, saveW, btnH, 6, TFT_WHITE);
    gfx.setTextDatum(MC_DATUM);
    gfx.setTextSize(titleTextSize(gfx));
    gfx.setTextColor(TFT_WHITE, TFT_DARKGREEN);
    gfx.drawString("Save & Back", w / 2, btnY + btnH / 2);
    gfx.setTextDatum(TL_DATUM);
}

void T12SetupScreen::onTouch(T12App &app, int x, int y)
{
    int w = M5.Display.width();
    int h = M5.Display.height();
    int rowH = (h >= 200) ? 34 : 22;
    int rowGap = rowH + 4;

    int rowY = 4;
    for (size_t i = 0; i < _items.size(); ++i)
    {
        if (y >= rowY && y <= rowY + rowH)
        {
            _selectedIdx = i;
            int dir = (x < w - 55) ? -1 : 1;
            applyItemDelta(app, i, dir);
            return;
        }
        rowY += rowGap;
    }

    if (y >= footerBtnY(M5.Display))
    {
        app.config.save();
        _ui.setScreen(_backId, app);
    }
}

void T12SetupScreen::onAction(T12App &app, T12InputAction action)
{
    if (_items.empty())
    {
        if (action != T12InputAction::None)
        {
            app.config.save();
            _ui.setScreen(_backId, app);
        }
        return;
    }

    if (action == T12InputAction::Select)
    {
        _selectedIdx = (_selectedIdx + 1) % (_items.size() + 1);
        requestRedraw();
    }
    else if (action == T12InputAction::Left || action == T12InputAction::Right)
    {
        if (_selectedIdx == _items.size())
        {
            app.config.save();
            _ui.setScreen(_backId, app);
        }
        else
        {
            applyItemDelta(app, _selectedIdx, (action == T12InputAction::Right) ? 1 : -1);
        }
    }
}

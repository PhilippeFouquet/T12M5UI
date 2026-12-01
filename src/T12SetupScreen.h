#pragma once
#include <functional>
#include <vector>
#include "T12Screen.h"

class T12M5UI;

struct T12SetupItem
{
    enum Type
    {
        Toggle,
        IntStepper,
        Action
    };
    Type type;
    String label;
    String section;
    String key;
    int step = 1;
    int minVal = 1;
    int maxVal = 3600;
    std::function<void(T12App &)> onAction;
};

class T12SetupScreen : public T12Screen
{
public:
    T12SetupScreen(T12M5UI &ui, const String &backScreenId = "app")
        : _ui(ui), _backId(backScreenId) {}

    const char *title() const override { return "Setup"; }

    void addToggle(const String &label, const String &section, const String &key);
    void addStepper(const String &label, const String &section, const String &key,
                    int step = 1, int minVal = 1, int maxVal = 3600);
    void addAction(const String &label, std::function<void(T12App &)> callback);

    void onDraw(T12App &app, LovyanGFX &gfx) override;
    void onTouch(T12App &app, int x, int y) override;
    void onAction(T12App &app, T12InputAction action) override;

private:
    void applyItemDelta(T12App &app, size_t idx, int dir);

    T12M5UI &_ui;
    String _backId;
    std::vector<T12SetupItem> _items;
    size_t _selectedIdx = 0;
};

#ifndef _UI_STATS_DISPLAY_H
#define _UI_STATS_DISPLAY_H

#include "UIElement.h"

class UIStatsDisplay : public UIElement {
public:
    UIStatsDisplay(float x, float y, sf::Font, bool overall, bool showDiscriminatingLabel = false);

    void update();
    void draw(sf::RenderTexture& surface);

    void controllerButtonReleased(GAMEPAD_BUTTON button);
    void controllerButtonPressed(GAMEPAD_BUTTON button);

    void mouseButtonPressed(const int mx, const int my, const int button);
    void mouseButtonReleased(const int mx, const int my, const int button);
    void mouseMoved(const int mx, const int my);
    void mouseWheelScrolled(sf::Event::MouseWheelScrollEvent mouseWheelScroll);
    void textEntered(const sf::Uint32 character);

    void show();
    void hide();

    void setBannerText(std::string text);

protected:
    sf::Vector2f _mousePos;

    sf::RectangleShape _background;
    sf::RectangleShape _headerBg;

    sf::Text _tooltipText;
    sf::RectangleShape _tooltipBg;

    const float _originalY;

    int _gamepadSelectedItemIndex = -1;
    int _gamepadUnfilteredSelectedItemIndex = -1;
    bool _gamepadShowTooltip = true;

    long long _lastDPadPressTime = 0LL;

    bool _userIsDraggingScrollbar = false;
    float _mouseYWhenClickedInScrollbar = 0.f;
    float _scrollBarPosY = 0.f;
    bool _mousedOverScrollbar = false;

    sf::RenderTexture _scrollBarRTexture;

    bool _itemsOutsideWindow = false;

    void gamepadScrollDown();
    void gamepadScrollUp();
    void unfilterGamepadIndex();

private:
    bool _overall = false;
};

#endif
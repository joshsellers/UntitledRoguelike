#ifndef _SHOP_ATM_H
#define _SHOP_ATM_H

#include "Entity.h"
#include "../../core/gamepad/GamePad.h"

class ShopATM : public Entity, public GamePadListener {
public:
    ShopATM (sf::Vector2f pos, std::shared_ptr<sf::Texture> spriteSheet);

    virtual void update();
    virtual void draw(sf::RenderTexture& surface);

    virtual void loadSprite(std::shared_ptr<sf::Texture> spriteSheet);

    virtual void controllerButtonReleased(GAMEPAD_BUTTON button);
    virtual void controllerButtonPressed(GAMEPAD_BUTTON button);

    virtual void gamepadDisconnected();
    virtual void gamepadConnected();

private:
    sf::Font _font;
    sf::RectangleShape _buttonSprite;
    void drawControlsDisplay();

    static const unsigned int _numDigits = 3;
    sf::Sprite _digitSprites[_numDigits];

    unsigned int _lastATMValue = 0;

    void setDigits();

    long long _interactPressTime = 0LL;
    long long _lastWithdrawTime = 0LL;
    bool _interactReleased = true;

    void withdraw();

    long long _lastDepositTime = 0LL;
    static const long long _defaultDepositInterval = 125LL;
    long long _depositIntervalMillis = _defaultDepositInterval;
};

#endif
#ifndef _SHOP_CASINO_H
#define _SHOP_CASINO_H

#include "Entity.h"
#include "../../core/gamepad/GamePad.h"

enum CASINO_SCORE : int {
    SMILE   =  41,
    FROWN   = 123,
    SEVEN   = 204,
    SQUARE  = 352,
    CIRCLE  = 415,
    TWO     = 530
};

class ShopCasino : public Entity, public GamePadListener {
public:
    ShopCasino(sf::Vector2f pos, std::shared_ptr<sf::Texture> spriteSheet);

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

    sf::Sprite _signSprite;
    sf::Sprite _leverSprite;

    static const unsigned int _numSlots = 3;
    static const unsigned int _numFaces = 6;
    int _slotIndices[_numSlots] = {0, 0, 0};
    sf::Sprite _slotSprites[_numSlots];

    static const unsigned int _numDigits = 5;
    sf::Sprite _digitSprites[_numDigits];

    unsigned int _balance = 0;
    unsigned int _buyIn = 0;

    void setDigits();

    bool _isRolling = false;
    int _ticksRolled = 0;

    void score();

    int _lastSignOn = 0; 
    int _signAnimCounter = 0;
    bool _signOn = false;

    long long _lastDepositTime = 0LL;
    static const long long _defaultDepositInterval = 125LL;
    long long _depositIntervalMillis = _defaultDepositInterval;

    void cashOut(bool playSound = true);
};

#endif
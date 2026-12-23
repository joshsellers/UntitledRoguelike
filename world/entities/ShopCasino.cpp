#include "ShopCasino.h"
#include "../World.h"
#include "../../core/InputBindings.h"
#include "DroppedItem.h"
#include "../../core/SoundManager.h"
#include "../../statistics/StatManager.h"
#include "../../ui/UIHandler.h"
#include "../../ui/UIControlsDisplay.h"
#include "../../statistics/AchievementManager.h"
#include "../../inventory/ConditionalUnlockManager.h"
#include "../../inventory/abilities/AbilityManager.h"
#include "../../inventory/abilities/Ability.h"


constexpr int DIGITS_X = 928;
constexpr int DIGITS_Y = 128;
constexpr int DIGITS_WIDTH = 4;
constexpr int DIGITS_HEIGHT = 5;

constexpr int SLOTS_X = 40 * TILE_SIZE;
constexpr int SLOTS_Y = 8 * TILE_SIZE;
constexpr int SLOTS_WIDTH = 8;
constexpr int SLOTS_HEIGHT = 12;

ShopCasino::ShopCasino(sf::Vector2f pos, std::shared_ptr<sf::Texture> spriteSheet) : Entity(NO_SAVE, pos, 0, 32, 48, false) {
    loadSprite(spriteSheet);

    _entityType = "shopcasino";

    _hitBox.left = _pos.x - 8;
    _hitBox.top = _pos.y;
    _hitBox.width = 48;
    _hitBox.height = 96;

    setMaxHitPoints(1000000000);
    heal(getMaxHitPoints());

    setDigits();

    for (int i = 0; i < _numSlots; i++) {
        _slotIndices[i] = randomInt(0, _numFaces - 1);
    }
}

void ShopCasino::update() {
    if (!getWorld()->playerIsInShop()) {
        cashOut(false);
        GamePad::removeListener(this);
        deactivate();
        return;
    }

    if (GamePad::isButtonPressed(GAMEPAD_BUTTON::B) && currentTimeMillis() - _lastDepositTime >= _depositIntervalMillis 
        && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        const unsigned int maxBalance = std::pow(10, _numDigits) - 1;

        const unsigned int incrementAmount = _depositIntervalMillis > 0 ? 1 : _balance / 1000 + 1;
        if (_balance + incrementAmount <= maxBalance && !_isRolling) {
            Inventory& pInv = getWorld()->getPlayer()->getInventory();
            if (pInv.hasItem(Item::PENNY.getId())
                && pInv.getItemAmountAt(pInv.findItem(Item::PENNY.getId())) >= incrementAmount) {
                pInv.removeItem(Item::PENNY.getId(), incrementAmount);
                _balance += incrementAmount;
                _buyIn += incrementAmount;
                if (_depositIntervalMillis > 25LL) SoundManager::playSound("atmdeposit");
                setDigits();

                _lastDepositTime = currentTimeMillis();

                if (_depositIntervalMillis > 0) _depositIntervalMillis--;
            }
        } else if (_balance + incrementAmount > maxBalance) _depositIntervalMillis = _defaultDepositInterval;
    }

    constexpr int rollTimeSeconds = 4;
    constexpr int rollTimeTicks = 60 * rollTimeSeconds;
    if (_isRolling && _ticksRolled < rollTimeTicks) {
        if ((_ticksRolled & (_ticksRolled / 60)) == 0) {
            for (int i = 0; i < _numSlots; i++) {
                _slotIndices[i]++;
                if (_slotIndices[i] >= _numFaces) {
                    _slotIndices[i] = 0;
                }
            }

            SoundManager::playSound("slotspin");
        }

        _ticksRolled++;
    } else if (_isRolling && _ticksRolled >= rollTimeTicks) {
        _isRolling = false;
        _ticksRolled = 0;

        score();
    }


    constexpr int signTime = 30;
    if (_signAnimCounter - _lastSignOn >= signTime) {
        _signOn = !_signOn;
        _lastSignOn = _signAnimCounter;
    }
    _signAnimCounter++;
}

void ShopCasino::score() {
    constexpr int SCORE_COUNT = 6;
    const int scores[SCORE_COUNT] = { SMILE, FROWN, SEVEN, SQUARE, CIRCLE, TWO };
    int score = scores[randomInt(0, SCORE_COUNT - 1)];

    bool noDice = false;
    float chance = 0.5f;
    if (AbilityManager::playerHasAbility(Ability::LUCK.getId())) {
        chance += AbilityManager::getParameter(Ability::LUCK.getId(), "chance");
    }

    if (!randomChance(chance)) {
        score = randomInt(0, 5) * 111;
        noDice = true;
    }

    unsigned int digits[_numSlots]{};
    unsigned int scoreBuf = score;
    int index = _numSlots - 1;
    while (scoreBuf && index >= 0) {
        digits[index] = scoreBuf % 10;
        scoreBuf /= 10;
        index--;
    }

    for (int i = 0; i < _numSlots; i++) {
        _slotIndices[i] = digits[i];
    }

    if (noDice) _balance = 0;
    else {
        switch (score) {
            case SMILE:
                _balance *= 1.5f;
                break;
            case FROWN:
                _balance = 0;
                break;
            case SEVEN:
                _balance *= 2.5f;
                break;
            case SQUARE:
                _balance = _balance * _balance;
                break;
            case CIRCLE:
                _balance += 100;
                break;
            case TWO:
                _balance *= 2;
                break;
        }
    }

    if (_balance == 0) {
        if (!getWorld()->getPlayer()->getInventory().hasItem(Item::PENNY.getId())) {
            AchievementManager::unlock(CLEANED_OUT);
            ConditionalUnlockManager::increaseUnlockProgress("Club Card", 1.f);
        }

        _buyIn = 0;
    } else if (_balance - _buyIn >= 1000000) {
        AchievementManager::unlock(LUCKY);
        ConditionalUnlockManager::increaseUnlockProgress("Lucky Clover", 1.f);
    }

    setDigits();
}

void ShopCasino::draw(sf::RenderTexture& surface) {
    surface.draw(_sprite);

    for (const auto& sprite : _digitSprites) {
        surface.draw(sprite);
    }

    for (int i = 0; i < _numSlots; i++) {
        const int index = _slotIndices[i];

        _slotSprites[i].setTextureRect(sf::IntRect(
            SLOTS_X + i * SLOTS_WIDTH, SLOTS_Y + index * SLOTS_HEIGHT, SLOTS_WIDTH, SLOTS_HEIGHT
        ));

        surface.draw(_slotSprites[i]);
    }

    if (_isRolling) {
        _leverSprite.setTextureRect(sf::IntRect(
            708, 157, 4, 16
        ));
    } else {
        _leverSprite.setTextureRect(sf::IntRect(
            704, 157, 4, 16
        ));
    }
    surface.draw(_leverSprite);

    if (!_signOn) {
        surface.draw(_signSprite);
    }

    if (getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) drawControlsDisplay();
}

void ShopCasino::loadSprite(std::shared_ptr<sf::Texture> spriteSheet) {
    _sprite.setTexture(*spriteSheet);
    _sprite.setTextureRect(
        sf::IntRect(42 * TILE_SIZE, 9 * TILE_SIZE, 32, 48)
    );
    _sprite.setPosition(getPosition());

    for (int i = 0; i < _numDigits; i++) {
        _digitSprites[i].setTexture(*spriteSheet);
        _digitSprites[i].setPosition(getPosition().x + 4 + i * 5, getPosition().y + 35);
    }

    for (int i = 0; i < _numSlots; i++) {
        _slotSprites[i].setTexture(*spriteSheet);
        _slotSprites[i].setPosition(getPosition().x + 4 + i * 8, getPosition().y + 19);
    }

    _leverSprite.setTexture(*spriteSheet);
    _leverSprite.setTextureRect(sf::IntRect(
        704, 157, 4, 16
    ));
    _leverSprite.setPosition(getPosition().x + 31, getPosition().y + 13);

    _signSprite.setTexture(*spriteSheet);
    _signSprite.setTextureRect(sf::IntRect(
        674, 130, 28, 10
    ));
    _signSprite.setPosition(getPosition().x + 2, getPosition().y + 7);


    _buttonSprite.setTexture(UIHandler::getUISpriteSheet().get());
    _buttonSprite.setSize(sf::Vector2f(UIElement::getRelativeHeight(4.f), UIElement::getRelativeHeight(4.f)));
    _font.loadFromFile("res/font.ttf");
}

void ShopCasino::setDigits() {
    unsigned int digits[_numDigits]{};
    unsigned int balance = _balance;

    int index = _numDigits - 1;
    while (balance && index >= 0) {
        digits[index] = balance % 10;
        balance /= 10;
        index--;
    }

    for (int i = 0; i < _numDigits; i++) {
        _digitSprites[i].setTextureRect(sf::IntRect(
            DIGITS_X + digits[i] * 4, DIGITS_Y, DIGITS_WIDTH, DIGITS_HEIGHT
        ));
    }
}

void ShopCasino::cashOut(bool playSound) {
    if (_balance != 0) {
        getWorld()->getPlayer()->getInventory().addItem(Item::PENNY.getId(), _balance);

        if (_balance > _buyIn) {
            StatManager::increaseStat(PENNIES_COLLECTED, _balance - _buyIn);
        }

        _balance = 0;
        _buyIn = 0;
        setDigits();
        if (playSound) SoundManager::playSound("coinpickup");
    }
}

void ShopCasino::controllerButtonReleased(GAMEPAD_BUTTON button) {
    if (_balance != 0 && !_isRolling && button == InputBindingManager::getGamepadBinding(InputBindingManager::BINDABLE_ACTION::INTERACT) 
        && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        _isRolling = true;
    }
    
    if (_balance != 0 && !_isRolling && button == GAMEPAD_BUTTON::A && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        cashOut();
    }

    if (button == GAMEPAD_BUTTON::B) {
        _depositIntervalMillis = _defaultDepositInterval;
    }
}

void ShopCasino::controllerButtonPressed(GAMEPAD_BUTTON button) {
    
}

void ShopCasino::gamepadDisconnected() {

}

void ShopCasino::gamepadConnected() {

}

void ShopCasino::drawControlsDisplay() {
    if (GamePad::isConnected()) {
        sf::Text controlLabel;
        controlLabel.setFont(_font);
        controlLabel.setCharacterSize(UIElement::getRelativeWidth(1.25f));
        const float x = 0.5f;
        const float xTextPadding = 3.5f;
        const float y = 0.5f;
        const float ySpacing = 4.f;

        sf::RenderTexture* uiSurface = UIHandler::getUISurface();

        _buttonSprite.setTextureRect(UIControlsDisplay::getButtonIcon(GAMEPAD_BUTTON::B));
        _buttonSprite.setPosition(UIElement::getRelativePos(x, y + ySpacing * 0));
        uiSurface->draw(_buttonSprite);

        controlLabel.setString("place a bet");
        controlLabel.setPosition(UIElement::getRelativePos(x + xTextPadding, y + ySpacing * 0 + 0.5f));
        uiSurface->draw(controlLabel);

        _buttonSprite.setTextureRect(UIControlsDisplay::getButtonIcon(InputBindingManager::getGamepadBinding(InputBindingManager::BINDABLE_ACTION::INTERACT)));
        _buttonSprite.setPosition(UIElement::getRelativePos(x, y + ySpacing * 1));
        uiSurface->draw(_buttonSprite);

        controlLabel.setString("spin");
        controlLabel.setPosition(UIElement::getRelativePos(x + xTextPadding, y + ySpacing * 1 + 0.5f));
        uiSurface->draw(controlLabel);

        _buttonSprite.setTextureRect(UIControlsDisplay::getButtonIcon(GAMEPAD_BUTTON::A));
        _buttonSprite.setPosition(UIElement::getRelativePos(x, y + ySpacing * 2));
        uiSurface->draw(_buttonSprite);

        controlLabel.setString("cash out");
        controlLabel.setPosition(UIElement::getRelativePos(x + xTextPadding, y + ySpacing * 2 + 0.5f));
        uiSurface->draw(controlLabel);
    }
}

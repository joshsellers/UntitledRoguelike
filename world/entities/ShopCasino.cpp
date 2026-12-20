#include "ShopCasino.h"
#include "../World.h"
#include "../../core/InputBindings.h"
#include "DroppedItem.h"
#include "../../core/SoundManager.h"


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
        getWorld()->getPlayer()->getInventory().addItem(Item::PENNY.getId(), _balance);
        _balance = 0;
        GamePad::removeListener(this);
        deactivate();
        return;
    }

    for (const auto& entity : getWorld()->getEntities()) {
        if (entity->getSaveId() == DROPPED_ITEM && entity->isActive() && entity->getSprite().getGlobalBounds().intersects(getHitBox())) {
            DroppedItem* droppedItem = dynamic_cast<DroppedItem*>(entity.get());
            if (droppedItem->getItemId() == Item::PENNY.getId()) {
                const unsigned int droppedAmount = droppedItem->getAmount();
                const unsigned int maxValue = std::pow(10, _numDigits) - 1;
                if ((unsigned int)_balance + droppedAmount > maxValue) {
                    const unsigned int addAmount = maxValue - _balance;
                    const unsigned int returnAmount = droppedAmount - addAmount;

                    _balance += addAmount;
                    getWorld()->getPlayer()->getInventory().addItem(Item::PENNY.getId(), returnAmount);

                    if (addAmount > 0) SoundManager::playSound("atmdeposit");
                } else {
                    _balance += droppedAmount;
                    SoundManager::playSound("atmdeposit");
                }

                setDigits();

                droppedItem->deactivate();
            }
        }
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
    if (randomChance(0.5f)) {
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

void ShopCasino::controllerButtonReleased(GAMEPAD_BUTTON button) {
    if (_balance != 0 && !_isRolling && button == InputBindingManager::getGamepadBinding(InputBindingManager::BINDABLE_ACTION::INTERACT) 
        && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        _isRolling = true;
    }
    
    if (_balance != 0 && !_isRolling && button == GAMEPAD_BUTTON::A && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        getWorld()->getPlayer()->getInventory().addItem(Item::PENNY.getId(), _balance);
        _balance = 0;
        setDigits();
        SoundManager::playSound("coinpickup");
    }
}

void ShopCasino::controllerButtonPressed(GAMEPAD_BUTTON button) {

}

void ShopCasino::gamepadDisconnected() {

}

void ShopCasino::gamepadConnected() {

}
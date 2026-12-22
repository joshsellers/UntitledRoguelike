#include "ShopATM.h"
#include "../World.h"
#include "DroppedItem.h"
#include "../../core/InputBindings.h"
#include "../../core/SoundManager.h"
#include "../../statistics/StatManager.h"

constexpr int DIGITS_X = 928;
constexpr int DIGITS_Y = 128;
constexpr int DIGITS_WIDTH = 4;
constexpr int DIGITS_HEIGHT = 5;

ShopATM::ShopATM(sf::Vector2f pos, std::shared_ptr<sf::Texture> spriteSheet) : Entity(NO_SAVE, pos, 0, 32, 48, false) {
    _lastATMValue = StatManager::getOverallStat(ATM_AMOUNT);
    loadSprite(spriteSheet);

    _entityType = "shopatm";

    _hitBox.left = _pos.x - 8;
    _hitBox.top = _pos.y;
    _hitBox.width = 48;
    _hitBox.height = 96;

    setMaxHitPoints(1000000000);
    heal(getMaxHitPoints());

    setDigits();
}

void ShopATM::update() {
    if (!getWorld()->playerIsInShop()) {
        GamePad::removeListener(this);
        deactivate();
        return;
    }

    if (GamePad::isButtonPressed(GAMEPAD_BUTTON::B) && currentTimeMillis() - _lastDepositTime >= _depositIntervalMillis 
        && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        const unsigned int maxValue = std::pow(10, _numDigits) - 1;

        const unsigned int currentValue = StatManager::getOverallStat(ATM_AMOUNT);
        const unsigned int incrementAmount = _depositIntervalMillis > 0 ? 1 : currentValue / 100 + 1;
        if (currentValue + incrementAmount <= maxValue) {
            Inventory& pInv = getWorld()->getPlayer()->getInventory();
            if (pInv.hasItem(Item::PENNY.getId())
                && pInv.getItemAmountAt(pInv.findItem(Item::PENNY.getId())) >= incrementAmount) {
                pInv.removeItem(Item::PENNY.getId(), incrementAmount);
                StatManager::increaseStat(ATM_AMOUNT, incrementAmount);
                if (_depositIntervalMillis > 25LL) SoundManager::playSound("atmdeposit");

                _lastDepositTime = currentTimeMillis();

                if (_depositIntervalMillis > 0) _depositIntervalMillis--;
            }
        } else if (currentValue + incrementAmount > maxValue) _depositIntervalMillis = _defaultDepositInterval;
    }

    constexpr long long withdrawInterval = 75LL;
    constexpr long long interactHoldTime = 500LL;
    if (!_interactReleased && currentTimeMillis() - _lastWithdrawTime >= withdrawInterval && currentTimeMillis() - _interactPressTime >= interactHoldTime) {
        if (getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
            withdraw();
            _lastWithdrawTime = currentTimeMillis();
        }
    }

    if ((unsigned int)StatManager::getOverallStat(ATM_AMOUNT) != _lastATMValue) {
        setDigits();
        _lastATMValue = StatManager::getOverallStat(ATM_AMOUNT);
    }

    constexpr long long tipCooldown = 30000LL;
    if (currentTimeMillis() - _lastTouchTime >= tipCooldown && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        const std::string withdrawButtonName =
            GamePad::isConnected() ?
            InputBindingManager::getGamepadButtonName(InputBindingManager::getGamepadBinding(InputBindingManager::BINDABLE_ACTION::INTERACT))
            : InputBindingManager::getKeyName(InputBindingManager::getKeyboardBinding(InputBindingManager::BINDABLE_ACTION::INTERACT));

        const std::string depositButtonName =
            GamePad::isConnected() ?
            InputBindingManager::getGamepadButtonName(GAMEPAD_BUTTON::B)
            : "[IF YOU'RE SEEING THIS THE DEVELOPER FORGOT TO DO SOMETHING IMPORTANT]";

        MessageManager::displayMessage("Press/hold " + depositButtonName + " to deposit.\nPress/hold " + withdrawButtonName + " to withdraw.", 10, NORMAL, "NONE");
        _lastTouchTime = currentTimeMillis();
    }
}

void ShopATM::draw(sf::RenderTexture& surface) {
    surface.draw(_sprite);
    
    for (const auto& sprite : _digitSprites) {
        surface.draw(sprite);
    }
}

void ShopATM::loadSprite(std::shared_ptr<sf::Texture> spriteSheet) {
    _sprite.setTexture(*spriteSheet);
    _sprite.setTextureRect(
        sf::IntRect(58 * TILE_SIZE, 9 * TILE_SIZE, 32, 48)
    );
    _sprite.setPosition(getPosition());

    for (int i = 0; i < _numDigits; i++) {
        _digitSprites[i].setTexture(*spriteSheet);
        _digitSprites[i].setPosition(getPosition().x + 9 + i * 5, getPosition().y + 26);
    }
}

void ShopATM::setDigits() {
    unsigned int digits[_numDigits]{};
    unsigned int atm = StatManager::getOverallStat(ATM_AMOUNT);

    int index = _numDigits - 1;
    while (atm && index >= 0) {
        digits[index] = atm % 10;
        atm /= 10;
        index--;
    }

    for (int i = 0; i < _numDigits; i++) {
        _digitSprites[i].setTextureRect(sf::IntRect(
            DIGITS_X + digits[i] * 4, DIGITS_Y, DIGITS_WIDTH, DIGITS_HEIGHT
        ));
    }
}

void ShopATM::withdraw() {
    if ((unsigned int)StatManager::getOverallStat(ATM_AMOUNT) > 0) {
        StatManager::setOverallStat(ATM_AMOUNT, (unsigned int)StatManager::getOverallStat(ATM_AMOUNT) - 1);
        getWorld()->getPlayer()->getInventory().addItem(Item::PENNY.getId(), 1);
        SoundManager::playSound("coinpickup");
    }
}

void ShopATM::controllerButtonReleased(GAMEPAD_BUTTON button) {
    if (button == InputBindingManager::getGamepadBinding(InputBindingManager::BINDABLE_ACTION::INTERACT) && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        _interactReleased = true;
        withdraw();
    }

    if (button == GAMEPAD_BUTTON::B) {
        _depositIntervalMillis = _defaultDepositInterval;
    }
}

void ShopATM::controllerButtonPressed(GAMEPAD_BUTTON button) {
    if (button == InputBindingManager::getGamepadBinding(InputBindingManager::BINDABLE_ACTION::INTERACT) && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        _interactPressTime = currentTimeMillis();
        _interactReleased = false;
    }
}

void ShopATM::gamepadDisconnected() {

}

void ShopATM::gamepadConnected() {

}
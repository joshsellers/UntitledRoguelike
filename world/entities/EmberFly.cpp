#include "EmberFly.h"
#include "../World.h"

EmberFly::EmberFly(sf::Vector2f pos) : Entity(EMBER_FLY, pos, 5.5, TILE_SIZE, TILE_SIZE, false) {
    setMaxHitPoints(5);
    heal(getMaxHitPoints());

    _hitBoxXOffset = -2;
    _hitBoxYOffset = 7;
    _hitBox.width = 4;
    _hitBox.height = 4;

    _hitBox.left = getPosition().x + _hitBoxXOffset;
    _hitBox.top = getPosition().y + _hitBoxYOffset;

    _canPickUpItems = false;
    _isMob = true;
    _isEnemy = true;

    _entityType = "emberfly";

    srand(currentTimeNano());
    unsigned int pennyAmount = randomInt(0, 3);
    if (pennyAmount > 0) getInventory().addItem(Item::PENNY.getId(), pennyAmount);

    if (HARD_MODE_ENABLED) _baseSpeed = 8;
}

void EmberFly::update() {
    sf::Vector2f feetPos = getPosition();
    feetPos.y += TILE_SIZE;

    if (getWorld()->getPlayer()->isActive() && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        getWorld()->getPlayer()->takeDamage(8);
    }

    sf::Vector2f goalPos((int)_world->getPlayer()->getPosition().x + PLAYER_WIDTH / 2, (int)_world->getPlayer()->getPosition().y + PLAYER_WIDTH * 2);
    sf::Vector2f cLoc(((int)getPosition().x), ((int)getPosition().y) + TILE_SIZE);

    float xa = 0.f, ya = 0.f;
    if (goalPos.y < cLoc.y) {
        ya--;
    } else if (goalPos.y > cLoc.y) {
        ya++;
    }

    if (goalPos.x < cLoc.x) {
        xa--;
    } else if (goalPos.x > cLoc.x) {
        xa++;
    }

    if (xa && ya) {
        xa *= 0.785398;
        ya *= 0.785398;
    }

    hoardMove(xa, ya, true, 8.f);

    _sprite.setPosition(getPosition());

    _hitBox.left = getPosition().x + _hitBoxXOffset;
    _hitBox.top = getPosition().y + _hitBoxYOffset;

    _animCounter++;
}

void EmberFly::draw(sf::RenderTexture& surface) {
    const sf::Vector2i textureCoords(116 << SPRITE_SHEET_SHIFT, 12 << SPRITE_SHEET_SHIFT);
    constexpr int ticksPerFrame = 2;
    constexpr int frameCount = 4;
    int xOffset = ((_animCounter / ticksPerFrame) % frameCount) * TILE_SIZE;

    _sprite.setTextureRect(sf::IntRect(
        textureCoords.x + xOffset,
        textureCoords.y,
        TILE_SIZE,
        TILE_SIZE
    ));

    surface.draw(_sprite);
}

void EmberFly::loadSprite(std::shared_ptr<sf::Texture> spriteSheet) {
    _sprite.setTexture(*spriteSheet);
    _sprite.setTextureRect(sf::IntRect(116 * TILE_SIZE, 12 * TILE_SIZE, TILE_SIZE, TILE_SIZE));
    _sprite.setPosition(getPosition());
    _sprite.setOrigin(TILE_SIZE / 2, 0);
}

void EmberFly::damage(int damage) {
    _hitPoints -= damage;
    if (_hitPoints <= 0) {
        _isActive = false;
        for (int i = 0; i < getInventory().getCurrentSize(); i++) {
            getInventory().dropItem(getInventory().getItemIdAt(i), getInventory().getItemAmountAt(i));
        }
    }
}
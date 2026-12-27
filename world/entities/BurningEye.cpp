#include "BurningEye.h"
#include "../World.h"

BurningEye::BurningEye(sf::Vector2f pos) : Entity(BURNING_EYE, pos, 6, TILE_SIZE * 2, TILE_SIZE * 2, false) {
    setMaxHitPoints(150);
    heal(getMaxHitPoints());

    _hitBoxXOffset = -TILE_SIZE + 8;
    _hitBoxYOffset = 8;
    _hitBox.width = 18;
    _hitBox.height = 18;

    _hitBox.left = getPosition().x + _hitBoxXOffset;
    _hitBox.top = getPosition().y + _hitBoxYOffset;

    _canPickUpItems = false;
    _isMob = true;
    _isEnemy = true;

    _entityType = "burningeye";

    srand(currentTimeNano());
    unsigned int pennyAmount = randomInt(0, 10);
    if (pennyAmount > 0) getInventory().addItem(Item::PENNY.getId(), pennyAmount);

    _lastFireTime = currentTimeMillis() + randomInt(0, 5000);
}

void BurningEye::update() {
    sf::Vector2f playerPos((int)_world->getPlayer()->getPosition().x + PLAYER_WIDTH / 2, (int)_world->getPlayer()->getPosition().y + PLAYER_WIDTH * 2);
    sf::Vector2f cLoc(((int)getPosition().x), ((int)getPosition().y) + (float)TILE_SIZE * 2.f);

    const float dist = std::pow(cLoc.x - playerPos.x, 2) + std::pow(cLoc.y - playerPos.y, 2);
    constexpr float desiredDist = 128.f * 128.f;
    const float distanceRatio = desiredDist / dist;

    sf::Vector2f goalPos((1.f - distanceRatio) * playerPos.x + distanceRatio * cLoc.x, (1.f - distanceRatio) * playerPos.y + distanceRatio * cLoc.y);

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

    hoardMove(xa, ya, true);

    _sprite.setPosition(getPosition());

    _hitBox.left = getPosition().x + _hitBoxXOffset;
    _hitBox.top = getPosition().y + _hitBoxYOffset;


    constexpr long long fireRate = 2000LL;
    if (currentTimeMillis() - _lastFireTime >= fireRate) {
        constexpr int projCount = 6;
        constexpr float space = 360.f / projCount;
        for (int i = 0; i < projCount; i++) {
            const float angle = degToRads(space * i);
            fireTargetedProjectile(angle, ProjectileDataManager::getData("_PROJECTILE_FIRE"), "NONE", true, false, { 0, 0 }, false);
        }
        _lastFireTime = currentTimeMillis();
    }

    if (getWorld()->getPlayer()->isActive() && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        getWorld()->getPlayer()->takeDamage(15);
    }

    _animCounter++;
}

void BurningEye::draw(sf::RenderTexture& surface) {
    const sf::Vector2i textureCoords(120 << SPRITE_SHEET_SHIFT, 11 << SPRITE_SHEET_SHIFT);
    constexpr int ticksPerFrame = 5;
    constexpr int frameCount = 5;
    int xOffset = ((_animCounter / ticksPerFrame) % frameCount) * TILE_SIZE * 2;

    _sprite.setTextureRect(sf::IntRect(
        textureCoords.x + xOffset,
        textureCoords.y,
        TILE_SIZE * 2,
        TILE_SIZE * 2
    ));

    surface.draw(_sprite);
}

void BurningEye::loadSprite(std::shared_ptr<sf::Texture> spriteSheet) {
    _sprite.setTexture(*spriteSheet);
    _sprite.setTextureRect(sf::IntRect(120 * TILE_SIZE, 11 * TILE_SIZE, TILE_SIZE * 2, TILE_SIZE * 3));
    _sprite.setPosition(getPosition());
    _sprite.setOrigin((float)TILE_SIZE * 2.f / 2.f, 0);
}

void BurningEye::damage(int damage) {
    _hitPoints -= damage;
    if (_hitPoints <= 0) {
        _isActive = false;
        for (int i = 0; i < getInventory().getCurrentSize(); i++) {
            getInventory().dropItem(getInventory().getItemIdAt(i), getInventory().getItemAmountAt(i));
        }
    }
}

#include "RockMonster.h"
#include "../World.h"

RockMonster::RockMonster(sf::Vector2f pos) : Entity(ROCK_MONSTER, pos, 2.5, TILE_SIZE * 2, TILE_SIZE * 2, false) {
    setMaxHitPoints(175);
    heal(getMaxHitPoints());

    _hitBoxXOffset = -TILE_SIZE;
    _hitBoxYOffset = 3;
    _hitBox.width = TILE_SIZE * 2;
    _hitBox.height = 29;

    _hitBox.left = getPosition().x + _hitBoxXOffset;
    _hitBox.top = getPosition().y + _hitBoxYOffset;

    _canPickUpItems = false;
    _isMob = true;
    _isEnemy = true;

    _entityType = "rockmonster";

    srand(currentTimeNano());
    unsigned int pennyAmount = randomInt(5, 10);
    if (pennyAmount > 0) getInventory().addItem(Item::PENNY.getId(), pennyAmount);

    _lastFireTime = currentTimeMillis() + randomInt(0, 5000);
}

void RockMonster::update() {
    sf::Vector2f playerPos((int)_world->getPlayer()->getPosition().x + PLAYER_WIDTH / 2, (int)_world->getPlayer()->getPosition().y + PLAYER_WIDTH * 2);
    sf::Vector2f cLoc(((int)getPosition().x), ((int)getPosition().y) + (float)TILE_SIZE * 2.f);

    float dist = std::pow(cLoc.x - playerPos.x, 2) + std::pow(cLoc.y - playerPos.y, 2);
    float desiredDist = 128.f * 128.f;
    float distanceRatio = desiredDist / dist;

    sf::Vector2f goalPos = playerPos;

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


    constexpr long long fireRate = 1000LL;
    if (currentTimeMillis() - _lastFireTime >= fireRate) {
        /*constexpr int projCount = 6;
        constexpr float space = 360.f / projCount;
        for (int i = 0; i < projCount; i++) {
            const float angle = degToRads(space * i);
            fireTargetedProjectile(angle, ProjectileDataManager::getData("_PROJECTILE_ROCK"), "NONE", true, false, { 0, -9 });
        }*/

        fireTargetedProjectile(playerPos, ProjectileDataManager::getData("_PROJECTILE_ROCK"), "NONE", true, false, { 0, -9 });
        _lastFireTime = currentTimeMillis();
    }

    if (getWorld()->getPlayer()->isActive() && getWorld()->getPlayer()->getHitBox().intersects(getHitBox())) {
        getWorld()->getPlayer()->takeDamage(10);
        getWorld()->getPlayer()->knockBack(15.f, getMovingDir());
    }
}

void RockMonster::draw(sf::RenderTexture& surface) {
    sf::Vector2f feetPos = getPosition();
    feetPos.y += TILE_SIZE * 3;
    TERRAIN_TYPE terrainType = _world->getTerrainDataAt(
        feetPos
    );
    _isSwimming = terrainType == TERRAIN_TYPE::WATER;

    int xOffset = getMovingDir() == UP ? TILE_SIZE * 2 : 0;
    int yOffset = isMoving() ? ((_numSteps >> _animSpeed) & 3) * TILE_SIZE * 2 : 0;

    _sprite.setTextureRect(sf::IntRect(
        115 * TILE_SIZE + xOffset, 15 * TILE_SIZE + yOffset, TILE_SIZE * 2, TILE_SIZE * 2
    ));

    surface.draw(_sprite);
}

void RockMonster::loadSprite(std::shared_ptr<sf::Texture> spriteSheet) {
    _sprite.setTexture(*spriteSheet);
    _sprite.setTextureRect(sf::IntRect(115 * TILE_SIZE, 15 * TILE_SIZE, TILE_SIZE * 2, TILE_SIZE * 3));
    _sprite.setPosition(getPosition());
    _sprite.setOrigin((float)TILE_SIZE * 2.f / 2.f, 0);
}

void RockMonster::damage(int damage) {
    _hitPoints -= damage;
    if (_hitPoints <= 0) {
        _isActive = false;
        for (int i = 0; i < getInventory().getCurrentSize(); i++) {
            getInventory().dropItem(getInventory().getItemIdAt(i), getInventory().getItemAmountAt(i));
        }
    }
}

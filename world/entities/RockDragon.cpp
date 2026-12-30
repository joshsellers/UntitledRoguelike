#include "RockDragon.h"

#include "../World.h"
#include "../../core/ShaderManager.h"

RockDragon::RockDragon(sf::Vector2f pos) : Boss(ROCK_DRAGON, pos, 8, TILE_SIZE * 9, TILE_SIZE * 7,
    {
        BossState(BEHAVIOR_STATE::HOARD, 4000LL, 8000LL),
        BossState(BEHAVIOR_STATE::SWING, 5000LL, 12000LL)
    }) {
    setMaxHitPoints(2000);
    heal(getMaxHitPoints());

    _hitBoxXOffset = -70;
    _hitBoxYOffset = 50;
    _hitBox.width = 118;
    _hitBox.height = 40;

    _hitBox.left = getPosition().x + _hitBoxXOffset;
    _hitBox.top = getPosition().y + _hitBoxYOffset;

    _canPickUpItems = false;

    _entityType = "rockdragon";

    srand(currentTimeNano());
    unsigned int pennyAmount = randomInt(100, 1000);
    if (pennyAmount > 0) getInventory().addItem(Item::PENNY.getId(), pennyAmount);

    deactivateBossMode();

    _lastSpewTime = currentTimeMillis() + randomInt(0, 5000);
}

void RockDragon::subUpdate() {
    if (getMovingDir() == RIGHT) {
        _sprite.setScale(-1, 1);
        _headSprite.setScale(-1, 1);
        _hitBoxXOffset = -55;
    } else if (getMovingDir() == LEFT) {
        _sprite.setScale(1, 1);
        _headSprite.setScale(1, 1);
        _hitBoxXOffset = -70;
    }

    _animCounter++;
}

void RockDragon::draw(sf::RenderTexture& surface) {
    const sf::Vector2i textureCoords(192 << SPRITE_SHEET_SHIFT, 12 << SPRITE_SHEET_SHIFT);
    constexpr int ticksPerFrame = 4;
    constexpr int frameCount = 22;
    int yOffset = ((_animCounter / ticksPerFrame) % frameCount) * TILE_SIZE * 7;

    _sprite.setTextureRect(sf::IntRect(
        textureCoords.x,
        textureCoords.y + yOffset,
        TILE_SIZE * 9,
        TILE_SIZE * 7
    ));

    _headSprite.setTextureRect(sf::IntRect((_isFiring ? 133 : 131) << SPRITE_SHEET_SHIFT, 10 << SPRITE_SHEET_SHIFT, TILE_SIZE * 2, TILE_SIZE * 3));

    surface.draw(_sprite);
    surface.draw(_headSprite, isTakingDamage() ? ShaderManager::getShader("damage_frag") : sf::RenderStates::Default);
}

void RockDragon::onStateChange(const BossState previousState, const BossState newState) {
    switch (newState.stateId) {
        case BEHAVIOR_STATE::HOARD:
            _isFiring = false;
            _hoardTarget = randomChance(0.5f);
            break;
        case BEHAVIOR_STATE::SWING:
            resetChaseTarget();
            _isSpewing = false;
            _isFiring = true;
            break;
    }
}

void RockDragon::runCurrentState() {
    const sf::Vector2f playerPos((int)_world->getPlayer()->getPosition().x + PLAYER_WIDTH / 2, (int)_world->getPlayer()->getPosition().y + PLAYER_WIDTH);
    const sf::Vector2f cLoc(((int)getPosition().x), ((int)getPosition().y) + TILE_SIZE * 7 / 2.f);
    sf::Vector2f goalPos(getPosition().x, getPosition().y);

    constexpr long long projRate = 15LL;
    switch (_currentState.stateId) {
        case HOARD:
        {
            constexpr float desiredDist = 175.f;

            goalPos = _hoardTarget ? sf::Vector2f(playerPos.x - desiredDist, playerPos.y - desiredDist + PLAYER_HEIGHT) 
                : sf::Vector2f(playerPos.x + desiredDist, playerPos.y - desiredDist + PLAYER_HEIGHT);

            constexpr long long spewRateMillis = 2000LL;
            constexpr float spewChance = 0.50f;
            if (!_isSpewing && !_isFiring && currentTimeMillis() - _lastSpewTime >= spewRateMillis) {
                if (randomChance(spewChance)) _isSpewing = true;
                else _lastSpewTime = currentTimeMillis();
            } else if (_isSpewing) {
                _isSpewing = false;
                _isFiring = true;
                _fireStartTime = currentTimeMillis();
                _fireDuration = (long long)randomInt(2000, 3000);
            } else if (_isFiring && currentTimeMillis() - _fireStartTime <= _fireDuration && currentTimeMillis() - _lastProjTime >= projRate) {
                constexpr int cone = 5;
                const float angle = degToRads(45.f + (_movingDir == LEFT ? 90.f : 0.f) + (float)randomInt(-cone, cone));
                fireTargetedProjectile(angle, ProjectileDataManager::getData("_PROJECTILE_DRAGON"), "NONE", true, false,
                    { (_movingDir == LEFT ? -58.f : 66.f), 30.f}
                );

                _lastProjTime = currentTimeMillis();
            } else if (_isFiring && currentTimeMillis() - _fireStartTime > _fireDuration) {
                _isFiring = false;

                _lastSpewTime = currentTimeMillis();
            }
            break;
        }
        case SWING:
        {
            const float dist = std::sqrt(std::pow(_chaseTarget.x - cLoc.x, 2) + std::pow(_chaseTarget.y - cLoc.y, 2));
            const float targetDist = _baseSpeed;
            const float distRat = targetDist / dist;

            const sf::Vector2f lastPos = getPosition();
            _pos = sf::Vector2f(((1 - distRat) * cLoc.x + distRat * _chaseTarget.x), ((1 - distRat) * cLoc.y + distRat * _chaseTarget.y) - TILE_SIZE * 7 / 2);

            _velocity.x = _pos.x - lastPos.x;
            _velocity.y = _pos.y - lastPos.y;

            if (_world->getPlayer()->getHitBox().intersects(getHitBox())) {
                _world->getPlayer()->takeDamage(15);
                _world->getPlayer()->knockBack(15, _velocity.x > 0 ? RIGHT : LEFT);
            }

            if (distRat > 1.f) resetChaseTarget();

            if (currentTimeMillis() - _lastProjTime >= projRate) {
                constexpr int cone = 5;
                const float angle = degToRads(45.f + (_movingDir == LEFT ? 90.f : 0.f) + (float)randomInt(-cone, cone));
                fireTargetedProjectile(angle, ProjectileDataManager::getData("_PROJECTILE_DRAGON"), "NONE", true, false,
                    { (_movingDir == LEFT ? -58.f : 66.f), 30.f }
                );

                _lastProjTime = currentTimeMillis();
            }
            break;
        }
    }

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

    if (_currentState.stateId == HOARD) hoardMove(xa, ya, true, 64.f);

    if (_currentState.stateId == HOARD) {
        if (playerPos.x > getPosition().x) _movingDir = RIGHT;
        else _movingDir = LEFT;
    }

    _sprite.setPosition(getPosition());
    _headSprite.setPosition(getPosition());

    _hitBox.left = getPosition().x + _hitBoxXOffset;
    _hitBox.top = getPosition().y + _hitBoxYOffset;
}

void RockDragon::resetChaseTarget() {
    const sf::Vector2f playerPos((int)_world->getPlayer()->getPosition().x + PLAYER_WIDTH / 2, (int)_world->getPlayer()->getPosition().y - 100);
    const sf::Vector2f cLoc(((int)getPosition().x), ((int)getPosition().y) + TILE_SIZE * 7 / 2.f);

    const float dist = std::sqrt(std::pow(cLoc.x - playerPos.x, 2) + std::pow(cLoc.y - playerPos.y, 2));
    const float targetDist = dist + 300.f;
    const float distRat = targetDist / dist;

    _chaseTarget = sf::Vector2f(((1 - distRat) * cLoc.x + distRat * playerPos.x), ((1 - distRat) * cLoc.y + distRat * playerPos.y));

    if (_chaseTarget.x > cLoc.x) _movingDir = RIGHT;
    else _movingDir = LEFT;
}

void RockDragon::loadSprite(std::shared_ptr<sf::Texture> spriteSheet) {
    _sprite.setTexture(*spriteSheet);
    _sprite.setTextureRect(sf::IntRect(192 << SPRITE_SHEET_SHIFT, 12 << SPRITE_SHEET_SHIFT, TILE_SIZE * 9, TILE_SIZE * 7));
    _sprite.setOrigin((float)TILE_SIZE * 9.f / 2.f, 0);
    _sprite.setPosition(getPosition());

    _headSprite.setTexture(*spriteSheet);
    _headSprite.setTextureRect(sf::IntRect(131 << SPRITE_SHEET_SHIFT, 10 << SPRITE_SHEET_SHIFT, TILE_SIZE * 2, TILE_SIZE * 3));
    _headSprite.setOrigin((float)TILE_SIZE * 9.f / 2.f, -(float)TILE_SIZE * 7.f / 2.f + (float)TILE_SIZE / 2.f);
    _headSprite.setPosition(getPosition());
}

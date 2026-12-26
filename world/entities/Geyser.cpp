#include "Geyser.h"
#include "../../core/Util.h"
#include "../World.h"

Geyser::Geyser(sf::Vector2f pos, std::shared_ptr<sf::Texture> spriteSheet) : Entity(NO_SAVE, pos, 0, 3, 2, true) {
    loadSprite(spriteSheet);

    setMaxHitPoints(100000000);
    heal(getMaxHitPoints());

    _hitBoxXOffset = 0;
    _hitBoxYOffset = 0;
    _hitBox.width = TILE_SIZE * 3;
    _hitBox.height = TILE_SIZE * 2;

    _hitBox.left = getPosition().x + _hitBoxXOffset;
    _hitBox.top = getPosition().y + _hitBoxYOffset;

    srand(currentTimeNano());
}

void Geyser::update() {
    constexpr long long projRate = 15LL;

    constexpr long long spewRateMillis = 5000LL;
    constexpr float spewChance = 0.25f;
    if (!_isSpewing && !_isFiring && currentTimeMillis() - _lastSpewTime >= spewRateMillis) {
        if (randomChance(spewChance)) _isSpewing = true;
        else _lastSpewTime = currentTimeMillis();
    } else if (_isSpewing && !_isFiring && _animXOffset < 6) {
        _animCounter++;
    } else if (_isSpewing) {
        _isSpewing = false;
        _isFiring = true;
        _fireStartTime = currentTimeMillis();
        _fireDuration = (long long)randomInt(2000, 6000);
    } else if (_isFiring && currentTimeMillis() - _fireStartTime <= _fireDuration && currentTimeMillis() - _lastProjTime >= projRate) {
        constexpr int cone = 15;
        const float angle = degToRads(270.f + (float)randomInt(-cone, cone));
        fireTargetedProjectile(angle, ProjectileDataManager::getData("_PROJECTILE_GEYSER"), "NONE", true, false, 
            {(float)TILE_SIZE * 3.f / 2.f + ((float)TILE_SIZE / 2.f) + 2.f, 8.f}
        );

        constexpr float strayChance = 0.05f;
        if (randomChance(strayChance)) {
            const float strayAngle = degToRads((float)randomInt(0, 360));
            fireTargetedProjectile(strayAngle, ProjectileDataManager::getData("_PROJECTILE_GEYSER"), "NONE", true, false,
                { (float)TILE_SIZE * 3.f / 2.f + ((float)TILE_SIZE / 2.f) + 2.f, 8.f }
            );
        }

        _lastProjTime = currentTimeMillis();
    } else if (_isFiring && currentTimeMillis() - _fireStartTime > _fireDuration) {
        _isFiring = false;

        _lastSpewTime = currentTimeMillis();
        _animXOffset = 0;
        _animCounter = 0;
    }
}

void Geyser::draw(sf::RenderTexture& surface) {
    if (_isSpewing && !_isFiring) {
        const sf::Vector2i textureCoords(115 << SPRITE_SHEET_SHIFT, 13 << SPRITE_SHEET_SHIFT);
        constexpr int ticksPerFrame = 10;
        constexpr int frameCount = 7;
        _animXOffset = ((_animCounter / ticksPerFrame) % frameCount);

        _sprite.setTextureRect(sf::IntRect(
            textureCoords.x + _animXOffset * TILE_SIZE * 3,
            textureCoords.y,
            TILE_SIZE * 3,
            TILE_SIZE * 2
        ));
    } else if (_isFiring) {
        _sprite.setTextureRect(sf::IntRect(
            133 << SPRITE_SHEET_SHIFT,
            13 << SPRITE_SHEET_SHIFT,
            TILE_SIZE * 3,
            TILE_SIZE * 2
        ));
    } else {
        _sprite.setTextureRect(sf::IntRect(
            115 << SPRITE_SHEET_SHIFT,
            13 << SPRITE_SHEET_SHIFT,
            TILE_SIZE * 3,
            TILE_SIZE * 2
        ));
    }

    surface.draw(_sprite);
}

void Geyser::damage(int damage) {
    _hitPoints -= damage;
    if (_hitPoints <= 0) {
        _isActive = false;
        getWorld()->propDestroyedAt(sf::Vector2f(_pos.x + (_spriteWidth * TILE_SIZE) / 2, _pos.y + (_spriteHeight * TILE_SIZE)));
        for (int i = 0; i < getInventory().getCurrentSize(); i++) {
            getInventory().dropItem(getInventory().getItemIdAt(i), getInventory().getItemAmountAt(i));
        }
    }
}

void Geyser::loadSprite(std::shared_ptr<sf::Texture> spriteSheet) {
    _sprite.setTexture(*spriteSheet);
    _sprite.setTextureRect(
        sf::IntRect(GEYSER_SPRITE_POS_X * TILE_SIZE, GEYSER_SPRITE_POS_Y * TILE_SIZE, TILE_SIZE * 3, TILE_SIZE * 2)
    );
    _sprite.setPosition(getPosition());
}

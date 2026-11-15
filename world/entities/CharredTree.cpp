#include "CharredTree.h"
#include "../World.h"

CharredTree::CharredTree(sf::Vector2f pos, std::shared_ptr<sf::Texture> spriteSheet) : Entity(NO_SAVE, pos, 0, 3, 3, true) {
    loadSprite(spriteSheet);

    setMaxHitPoints(20);
    heal(getMaxHitPoints());

    _hitBoxXOffset = 0;
    _hitBoxYOffset = 0;
    _hitBox.width = TILE_SIZE * 3;
    _hitBox.height = TILE_SIZE * 3;

    _hitBox.left = getPosition().x + _hitBoxXOffset;
    _hitBox.top = getPosition().y + _hitBoxYOffset;

    srand(currentTimeNano());

    unsigned int woodAmount = 1;
    getInventory().addItem(Item::WOOD.getId(), woodAmount);
}

void CharredTree::update() {}

void CharredTree::draw(sf::RenderTexture& surface) {
    surface.draw(_sprite);
}

void CharredTree::damage(int damage) {
    _hitPoints -= damage;
    if (_hitPoints <= 0) {
        _isActive = false;
        getWorld()->propDestroyedAt(sf::Vector2f(_pos.x + (_spriteWidth * TILE_SIZE) / 2, _pos.y + (_spriteHeight * TILE_SIZE)));
        for (int i = 0; i < getInventory().getCurrentSize(); i++) {
            getInventory().dropItem(getInventory().getItemIdAt(i), getInventory().getItemAmountAt(i));
        }
    }
}

void CharredTree::loadSprite(std::shared_ptr<sf::Texture> spriteSheet) {
    _sprite.setTexture(*spriteSheet);
    _sprite.setTextureRect(
        sf::IntRect((CTREE_SPRITE_POS_X + (randomInt(0, 1) * 3)) * TILE_SIZE, CTREE_SPRITE_POS_Y * TILE_SIZE, TILE_SIZE * 3, TILE_SIZE * 3)
    );
    _sprite.setPosition(getPosition());
}

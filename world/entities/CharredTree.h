#ifndef _CHARRED_TREE_H
#define _CHARRED_TREE_H

#include "Entity.h"

constexpr int CTREE_SPRITE_POS_X = 32;
constexpr int CTREE_SPRITE_POS_Y = 6;

class CharredTree : public Entity {
public:
    CharredTree(sf::Vector2f pos, std::shared_ptr<sf::Texture> spriteSheet);

    virtual void update();
    virtual void draw(sf::RenderTexture& surface);

    virtual void loadSprite(std::shared_ptr<sf::Texture> spriteSheet);
protected:
    virtual void damage(int damage);
};

#endif
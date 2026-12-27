#ifndef _ROCK_MONSTER_H
#define _ROCK_MONSTER_H

#include "Entity.h"

class RockMonster : public Entity {
public:
    RockMonster(sf::Vector2f pos);

    void update();

    void draw(sf::RenderTexture& surface);

    void loadSprite(std::shared_ptr<sf::Texture> spriteSheet);
protected:
    virtual void damage(int damage);
private:

    long long _lastFireTime = 0;
};

#endif
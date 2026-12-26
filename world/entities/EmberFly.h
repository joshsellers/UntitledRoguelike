#ifndef _EMBER_FLY_H
#define _EMBER_FLY_H

#include "Entity.h"

class EmberFly : public Entity {
public:
    EmberFly(sf::Vector2f pos);

    void update();

    void draw(sf::RenderTexture& surface);

    void loadSprite(std::shared_ptr<sf::Texture> spriteSheet);
protected:
    virtual void damage(int damage);
private:
    unsigned int _animCounter = 0;
};

#endif
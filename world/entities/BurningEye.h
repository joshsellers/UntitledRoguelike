#ifndef _BURNING_EYE_H
#define _BURNING_EYE_H

#include "Entity.h"

class BurningEye : public Entity {
public:
    BurningEye(sf::Vector2f pos);

    void update();

    void draw(sf::RenderTexture& surface);

    void loadSprite(std::shared_ptr<sf::Texture> spriteSheet);
protected:
    virtual void damage(int damage);
private:
    unsigned int _animCounter = 0;

    long long _lastFireTime = 0;
};

#endif
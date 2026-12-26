#ifndef _GEYSER_H
#define _GEYSER_H

#include "Entity.h"

constexpr int GEYSER_SPRITE_POS_X = 115;
constexpr int GEYSER_SPRITE_POS_Y = 13;

class Geyser : public Entity {
public:
    Geyser(sf::Vector2f pos, std::shared_ptr<sf::Texture> spriteSheet);

    virtual void update();
    virtual void draw(sf::RenderTexture& surface);

    virtual void loadSprite(std::shared_ptr<sf::Texture> spriteSheet);
protected:
    virtual void damage(int damage);

private:
    unsigned int _animCounter = 0;
    int _animXOffset = 0;

    bool _isSpewing = false;
    bool _isFiring = false;
    
    long long _fireStartTime = 0;
    long long _fireDuration = 0;

    long long _lastProjTime = 0;

    long long _lastSpewTime = 0;
};

#endif
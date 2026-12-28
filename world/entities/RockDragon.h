#ifndef _ROCK_DRAGON_H
#define _ROCK_DRAGON_H

#include "Boss.h"

class RockDragon : public Boss {
public:
    RockDragon(sf::Vector2f pos);

    void draw(sf::RenderTexture& surface);

    void loadSprite(std::shared_ptr<sf::Texture> spriteSheet);
protected:
    void subUpdate();
    void onStateChange(const BossState previousState, const BossState newState);
    void runCurrentState();

    enum BEHAVIOR_STATE {
        HOARD,
        SWING
    };
private:
    sf::Sprite _headSprite;

    bool _isSpewing = false;
    bool _isFiring = false;

    long long _fireStartTime = 0;
    long long _fireDuration = 0;

    long long _lastProjTime = 0;

    long long _lastSpewTime = 0;

    void resetChaseTarget();
    sf::Vector2f _chaseTarget;

    bool _hoardTarget = false;

    unsigned int _animCounter = 0;
};

#endif
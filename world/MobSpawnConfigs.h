#ifndef _MOB_SPAWN_CONFIGS_H
#define _MOB_SPAWN_CONFIGS_H

#include "MobSpawnData.h"

constexpr int THIEF_CHANCE = 1000;
const BiomeMobSpawnData MOB_SPAWN_DATA[13] = {
    BiomeMobSpawnData(TERRAIN_TYPE::WATER, {
        //MobSpawnData(MOB_TYPE::SHARK, 10, 1, 2)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::GRASS, {
        MobSpawnData(MOB_TYPE::TURTLE, 1, 1, 1, 0),
        MobSpawnData(MOB_TYPE::FROG, 5, 1, 3, 0),
        MobSpawnData(MOB_TYPE::DOG, 100, 1, 1, 0),
        MobSpawnData(MOB_TYPE::THIEF, THIEF_CHANCE, 1, 1, 1)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::TUNDRA, {
        MobSpawnData(MOB_TYPE::PENGUIN, 0, 4, 15, 0),
        MobSpawnData(MOB_TYPE::THIEF, THIEF_CHANCE, 1, 1, 1)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::DESERT, {
        MobSpawnData(MOB_TYPE::CACTOID, 10, 1, 1, 0),
        MobSpawnData(MOB_TYPE::THIEF, THIEF_CHANCE, 1, 1, 1)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::SAVANNA, {
        MobSpawnData(MOB_TYPE::THIEF, THIEF_CHANCE, 1, 1, 1)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::FLESH, {
        MobSpawnData(MOB_TYPE::THIEF, THIEF_CHANCE, 1, 1, 1)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::GRASS_FOREST, {
        MobSpawnData(MOB_TYPE::FROG, 6, 2, 4, 0),
        MobSpawnData(MOB_TYPE::THIEF, THIEF_CHANCE, 1, 1, 1)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::RIVER, {}),

    BiomeMobSpawnData(TERRAIN_TYPE::FUNGUS, {
        MobSpawnData(MOB_TYPE::MUSHROID, 12, 1, 1, 0),
        MobSpawnData(MOB_TYPE::THIEF, THIEF_CHANCE, 1, 1, 1)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::VOLCANO, {}),
    BiomeMobSpawnData(TERRAIN_TYPE::LAVA, {}),
    BiomeMobSpawnData(TERRAIN_TYPE::BLACK_SAND, {}),
    BiomeMobSpawnData(TERRAIN_TYPE::WARM_MOUNTAIN_HIGH, {})
};

constexpr int CHEESE_BOSS_CHANCE = 18;
constexpr int PROJ_ENEMIES_WAVE = 10;
constexpr int BOMB_BOY_WAVE = 20;
constexpr int MEGA_BOMB_BOY_WAVE = 32;
constexpr int BOMB_ENEMY_CHANCE = 16;
constexpr int BLINKER_CHANCE = 55;
constexpr int BLINKER_WAVE = 5;

const BiomeMobSpawnData ENEMY_SPAWN_DATA[13] = {
    BiomeMobSpawnData(TERRAIN_TYPE::WATER, {}),

    BiomeMobSpawnData(TERRAIN_TYPE::GRASS, {
        MobSpawnData(MOB_TYPE::PLANT_MAN, 0, 2, 8, 0),
        //MobSpawnData(MOB_TYPE::CHEESE_BOSS, CHEESE_BOSS_CHANCE, 1, 1, 50),
        MobSpawnData(MOB_TYPE::TULIP_MONSTER, 3, 1, 2, PROJ_ENEMIES_WAVE),
        MobSpawnData(MOB_TYPE::BOMB_BOY, BOMB_ENEMY_CHANCE, 4, 8, BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::MEGA_BOMB_BOY, BOMB_ENEMY_CHANCE, 1, 4, MEGA_BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::BLINKER, BLINKER_CHANCE, 5, 6, BLINKER_WAVE)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::TUNDRA, {
        //MobSpawnData(MOB_TYPE::SNOW_MAN, 0, 2, 6, 36),
        MobSpawnData(MOB_TYPE::BIG_SNOW_MAN, 3, 1, 2, PROJ_ENEMIES_WAVE),
        MobSpawnData(MOB_TYPE::YETI, 1, 4, 8, 0),
        //MobSpawnData(MOB_TYPE::CHEESE_BOSS, CHEESE_BOSS_CHANCE, 1, 1, 50),
        MobSpawnData(MOB_TYPE::BOMB_BOY, BOMB_ENEMY_CHANCE, 4, 8, BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::MEGA_BOMB_BOY, BOMB_ENEMY_CHANCE, 1, 4, MEGA_BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::BLINKER, BLINKER_CHANCE, 5, 6, BLINKER_WAVE)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::DESERT, {
        MobSpawnData(MOB_TYPE::SKELETON, 0, 5, 12, 0),
        //MobSpawnData(MOB_TYPE::CHEESE_BOSS, CHEESE_BOSS_CHANCE, 1, 1, 50),
        MobSpawnData(MOB_TYPE::BOULDER_BEAST, 3, 1, 2, PROJ_ENEMIES_WAVE),
        MobSpawnData(MOB_TYPE::BOMB_BOY, BOMB_ENEMY_CHANCE, 4, 8, BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::MEGA_BOMB_BOY, BOMB_ENEMY_CHANCE, 1, 4, MEGA_BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::BLINKER, BLINKER_CHANCE, 5, 6, BLINKER_WAVE)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::SAVANNA, {
        MobSpawnData(MOB_TYPE::PLANT_MAN, 0, 4, 10, 0),
        //MobSpawnData(MOB_TYPE::CHEESE_BOSS, CHEESE_BOSS_CHANCE, 1, 1, 50),
        MobSpawnData(MOB_TYPE::LOG_MONSTER, 3, 1, 2, PROJ_ENEMIES_WAVE),
        MobSpawnData(MOB_TYPE::BOMB_BOY, BOMB_ENEMY_CHANCE, 4, 8, BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::MEGA_BOMB_BOY, BOMB_ENEMY_CHANCE, 1, 4, MEGA_BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::BLINKER, BLINKER_CHANCE, 5, 6, BLINKER_WAVE)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::FLESH, {
        MobSpawnData(MOB_TYPE::CYCLOPS, 3, 4, 5, 8),
        MobSpawnData(MOB_TYPE::FLESH_CHICKEN, 0, 2, 5, 0),
        //MobSpawnData(MOB_TYPE::CHEESE_BOSS, CHEESE_BOSS_CHANCE, 1, 1, 50),
        MobSpawnData(MOB_TYPE::BOMB_BOY, BOMB_ENEMY_CHANCE, 4, 8, BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::MEGA_BOMB_BOY, BOMB_ENEMY_CHANCE, 1, 4, MEGA_BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::BLINKER, BLINKER_CHANCE, 5, 6, BLINKER_WAVE)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::GRASS_FOREST, {
        MobSpawnData(MOB_TYPE::SKELETON, 2, 3, 6, 0),
        MobSpawnData(MOB_TYPE::PLANT_MAN, 0, 5, 10, 0),
        //MobSpawnData(MOB_TYPE::CHEESE_BOSS, CHEESE_BOSS_CHANCE, 1, 1, 50),
        MobSpawnData(MOB_TYPE::LOG_MONSTER, 3, 1, 2, PROJ_ENEMIES_WAVE),
        MobSpawnData(MOB_TYPE::BOMB_BOY, BOMB_ENEMY_CHANCE, 4, 8, BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::MEGA_BOMB_BOY, BOMB_ENEMY_CHANCE, 1, 4, MEGA_BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::BLINKER, BLINKER_CHANCE, 5, 6, BLINKER_WAVE)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::RIVER, {}),

    BiomeMobSpawnData(TERRAIN_TYPE::FUNGUS, {
        MobSpawnData(MOB_TYPE::FUNGUY, 0, 4, 10, 0),
        MobSpawnData(MOB_TYPE::FUNGUS_MAN, 3, 1, 2, PROJ_ENEMIES_WAVE),
        MobSpawnData(MOB_TYPE::BOMB_BOY, BOMB_ENEMY_CHANCE, 4, 8, BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::MEGA_BOMB_BOY, BOMB_ENEMY_CHANCE, 1, 4, MEGA_BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::BLINKER, BLINKER_CHANCE, 5, 6, BLINKER_WAVE)
    }),

    BiomeMobSpawnData(TERRAIN_TYPE::VOLCANO, {
        MobSpawnData(MOB_TYPE::EMBER_FLY, 0, 10, 30, 0),
        MobSpawnData(MOB_TYPE::ROCK_MONSTER, 4, 1, 4, PROJ_ENEMIES_WAVE),
        MobSpawnData(MOB_TYPE::BURNING_EYE, 4, 8, 10, 15),
        MobSpawnData(MOB_TYPE::ROCK_DRAGON, 8, 1, 1, 10, 2),
        MobSpawnData(MOB_TYPE::BOMB_BOY, BOMB_ENEMY_CHANCE, 4, 8, BOMB_BOY_WAVE),
        MobSpawnData(MOB_TYPE::MEGA_BOMB_BOY, BOMB_ENEMY_CHANCE, 1, 4, MEGA_BOMB_BOY_WAVE),
    }),
    BiomeMobSpawnData(TERRAIN_TYPE::LAVA, {}),
    BiomeMobSpawnData(TERRAIN_TYPE::BLACK_SAND, {}),
    BiomeMobSpawnData(TERRAIN_TYPE::WARM_MOUNTAIN_HIGH, {})
};

#endif
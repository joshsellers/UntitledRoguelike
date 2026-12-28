#ifndef _UI_COMMAND_PROMPT_H
#define _UI_COMMAND_PROMPT_H

#include "UIElement.h"
#include "../world/World.h"
#include "../world/Entities/Turtle.h"
#include "../world/Entities/Penguin.h"
#include "../world/Entities/PlantMan.h"
#include "../world/Entities/Cactoid.h"
#include <regex>
#include <boost/algorithm/string.hpp>
#include "../world/Entities/ShopInterior.h"
#include "../world/Entities/ShopExterior.h"
#include "../world/Entities/ShopCounter.h"
#include "../world/Entities/Frog.h"
#include "../world/Entities/SnowMan.h"
#include "../world/Entities/Yeti.h"
#include "../world/entities/Dog.h"
#include "../world/entities/Skeleton.h"
#include "../world/entities/Shark.h"
#include "../world/entities/BarberExterior.h"
#include "../world/entities/Cyclops.h"
#include "../world/entities/CheeseBoss.h"
#include "../world/entities/orbiters/Orbiter.h"
#include "../world/entities/FleshChicken.h"
#include "../world/entities/CannonBoss.h"
#include "../statistics/AchievementManager.h"
#include "../inventory/abilities/Ability.h"
#include "../inventory/abilities/AbilityManager.h"
#include "../world/entities/LogMonster.h"
#include "../core/Viewport.h"
#include "../world/entities/BoulderBeast.h"
#include "../world/entities/TulipMonster.h"
#include "../inventory/effect/PlayerVisualEffectManager.h"
#include "../world/entities/TreeBoss.h"
#include "../world/entities/CreamBoss.h"
#include "../world/entities/Altar.h"
#include "../world/entities/Lightning.h"
#include "../world/entities/ChefBoss.h"
#include "../world/entities/BurgerBeast.h"
#include "../world/entities/Explosion.h"
#include "../world/entities/BombBoy.h"
#include "../world/entities/MegaBombBoy.h"
#include "../mod/byrgo/Bygro.h"
#include "../mod/ModManager.h"
#include "../world/entities/FallingNuke.h"
#include "../world/entities/Soldier.h"
#include "../world/entities/BabyBoss.h"
#include "../world/entities/BigSnowMan.h"
#include "../statistics/StatManager.h"
#include "../world/entities/TeethBoss.h"
#include "../inventory/ConditionalUnlockManager.h"
#include "../world/entities/MushroomBoss.h"
#include "../world/entities/SwellingShroom.h"
#include "../world/entities/Blinker.h"
#include "../world/entities/Mushroid.h"
#include "../world/entities/FungusMan.h"
#include "../world/entities/Funguy.h"
#include "../world/entities/FrogBoss.h"
#include "../world/entities/FallingBomb.h"
#include "../world/entities/Thief.h"
#include "../world/entities/OctopusBoss.h"
#include "../world/entities/Scythe.h"
#include "../core/EndGameSequence.h"
#include "../core/FileIntegrityManager.h"
#include "../world/entities/PenguinBoss.h"
#include "../world/entities/HypnoPenguin.h"
#include "../world/entities/DevBoss.h"
#include "../mod/Interpreter.h"
#include "../mod/ScriptExtensions.h"
#include "../world/entities/EmberFly.h"
#include "../world/entities/RockMonster.h"
#include "../world/entities/BurningEye.h"
#include "../world/entities/RockDragon.h"

const bool LOCK_CMD_PROMPT = !DEBUG_MODE;
constexpr const char UNLOCK_HASH[11] = "2636727673";

struct Command {
    Command(const std::string description, const std::function<std::string(std::vector<std::string>&)> command)
        : description(description), command(command)
    {}
    const std::function<std::string(std::vector<std::string>&)> command;
    const std::string description;
};

class UICommandPrompt : public UIElement {
public:
    UICommandPrompt(World* world, sf::Font font);

    void update();
    void draw(sf::RenderTexture& surface);

    void mouseButtonPressed(const int mx, const int my, const int button);
    void mouseButtonReleased(const int mx, const int my, const int button);
    void mouseMoved(const int mx, const int my);
    void mouseWheelScrolled(sf::Event::MouseWheelScrollEvent mouseWheelScroll);
    void keyReleased(sf::Keyboard::Key& key);
    void textEntered(const sf::Uint32 character);

    std::string processCommand(sf::String command);

    void unlock();
    void lock();
private:

    World* _world;

    sf::RectangleShape _bg;

    sf::Uint32 _historyIndex = 0;
    std::vector<sf::String> _history;
    
    sf::Text _hiddenText;
    bool _unlocked = !LOCK_CMD_PROMPT;

    std::map<std::string, Command> _commands = {
        {
            "give",
            Command("Give the player an item or items",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    if (parsedCommand.at(1) == "tux") {
                        for (int id = Item::TOP_HAT.getId(); id < Item::DRESS_SHOES.getId() + 1; id++)
                            _world->getPlayer()->getInventory().addItem(id, 1);
                        return "Player given tuxedo";
                    } else if (parsedCommand.at(1) == "nottux") {
                        processCommand("give:" + std::to_string(Item::SOMBRERO.getId()));
                        processCommand("give:" + std::to_string(Item::WIFE_BEATER.getId()));
                        processCommand("give:" + std::to_string(Item::JORTS.getId()));
                        processCommand("give:" + std::to_string(Item::WHITE_TENNIS_SHOES.getId()));
                        return "Player given Spencer's outfit";
                    } else if (parsedCommand.at(1) == "matmura") {
                        processCommand("give:" + std::to_string(Item::MATMURA_HELMET.getId()));
                        processCommand("give:" + std::to_string(Item::MATMURA_CHESTPLATE.getId()));
                        processCommand("give:" + std::to_string(Item::MATMURA_LEGGINGS.getId()));
                        processCommand("give:" + std::to_string(Item::MATMURA_BOOTS.getId()));
                        return "Player given Matmura armor";
                    } else if (!std::regex_match(parsedCommand.at(1), std::regex("^[0-9]+$"))) {
                        std::shared_ptr<const Item> item = nullptr;
                        for (int i = 0; i < Item::ITEMS.size(); i++) {
                            std::string itemName = Item::ITEMS[i]->getName();
                            boost::to_lower(itemName);
                            if (parsedCommand.at(1) == itemName) {
                                try {
                                    item = Item::ITEMS[i];
                                    int amount = 1;
                                    if (parsedCommand.size() == 3)
                                        amount = stoi(parsedCommand.at(2));

                                    _world->getPlayer()->getInventory().addItem(i, amount);
                                    return "Player given " + std::to_string(amount) + " " + Item::ITEMS[i]->getName() + (amount > 1 ? "s" : "");
                                } catch (std::exception ex) {
                                    return ex.what();
                                }
                            }
                        }
                        return parsedCommand.at(1) + " is not a valid item";
                    } else {
                        try {
                            int itemId = stoi(parsedCommand.at(1));
                            if (itemId >= Item::ITEMS.size()) return "Invalid item ID: " + std::to_string(itemId);

                            int amount = 1;
                            if (parsedCommand.size() == 3)
                                amount = stoi(parsedCommand.at(2));

                            _world->getPlayer()->getInventory().addItem(itemId, amount);
                            return "Player given " + std::to_string(amount) + " " + Item::ITEMS[itemId]->getName() + (amount > 1 ? "s" : "");
                        } catch (std::exception ex) {
                            return ex.what();
                        }
                    }
                } else {
                    return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "tgm",
            Command("Toggle god mode",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                _world->getPlayer()->freeMove = !_world->getPlayer()->freeMove;
                if (_world->getPlayer()->freeMove) _world->getPlayer()->setBaseSpeed(8);
                else _world->getPlayer()->setBaseSpeed(BASE_PLAYER_SPEED);
                return "Godmode set to " + (std::string)(_world->getPlayer()->freeMove ? "true" : "false");
            })
        },

        {
            "addhp",
            Command("Add or remove hp from the player",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    try {
                        int dHp = stoi(parsedCommand.at(1));
                        _world->getPlayer()->heal(dHp);
                        return "Player's HP set to " + std::to_string(_world->getPlayer()->getHitPoints());
                    } catch (std::exception ex) {
                        return ex.what();
                    }
                } else {
                    return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "setmaxhp",
            Command("Set the player's max hp",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    try {
                        int mhp = stoi(parsedCommand.at(1));
                        _world->getPlayer()->setMaxHitPoints(mhp);
                        return "Player's max HP set to " + std::to_string(_world->getPlayer()->getMaxHitPoints());
                    } catch (std::exception ex) {
                        return ex.what();
                    }
                } else {
                    return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "killall",
            Command("Remove all entities except the player",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                for (auto& entity : _world->getEntities()) {
                    entity->deactivate();
                }
                _world->getPlayer()->activate();
                return "Set all entities to inactive";
            })
        },

        {
            "reseed",
            Command("Change the world seed",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    try {
                        unsigned int seed = stoul(parsedCommand.at(1));
                        _world->reseed(seed);
                        return "World seed set to " + std::to_string(_world->getSeed());
                    } catch (std::exception ex) {
                    return ex.what();
                    }
                } else {
                    return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "summon",
            Command("Spawn an entity",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    const std::string entityName = parsedCommand.at(1);
                    const sf::Vector2f playerPos = _world->getPlayer()->getPosition();

                    int amt = 1;
                    if (parsedCommand.size() > 2) {
                        try {
                            amt = stoi(parsedCommand.at(2));
                        } catch (std::exception ex) {
                            return ex.what();
                        }
                    }

                    int distanceMultiplier = 1;
                    if (parsedCommand.size() > 3) {
                        try {
                            distanceMultiplier = stoi(parsedCommand.at(3));
                        } catch (std::exception ex) {
                            return ex.what();
                        }
                    }

                    for (int i = 0; i < amt; i++) {
                        const int offsetX = randomInt(16, 32) * distanceMultiplier;
                        const int offsetY = randomInt(16, 32) * distanceMultiplier;
                        const int signX = randomInt(-1, 0);
                        const int signY = randomInt(-1, 0);
                        const sf::Vector2f pos(playerPos.x + (offsetX * (signX == 0 ? 1 : signX)), playerPos.y + (offsetY * (signY == 0 ? 1 : signY)));

                        std::shared_ptr<Entity> entity = nullptr;
                        if (entityName == "plantman") {
                            entity = std::shared_ptr<PlantMan>(new PlantMan(pos));
                        } else if (entityName == "turtle") {
                            entity = std::shared_ptr<Turtle>(new Turtle(pos));
                        } else if (entityName == "penguin") {
                            entity = std::shared_ptr<Penguin>(new Penguin(pos));
                        } else if (entityName == "cactoid") {
                            entity = std::shared_ptr<Cactoid>(new Cactoid(pos));
                        } else if (entityName == "shopext") {
                            entity = std::shared_ptr<ShopExterior>(new ShopExterior(pos, _world->getSpriteSheet()));
                        } else if (entityName == "shopcounter") {
                            entity = std::shared_ptr<ShopCounter>(new ShopCounter(pos, _world->getSpriteSheet()));
                        } else if (entityName == "frog") {
                            entity = std::shared_ptr<Frog>(new Frog(pos));
                        } else if (entityName == "snowman") {
                            entity = std::shared_ptr<SnowMan>(new SnowMan(pos));
                        } else if (entityName == "yeti") {
                            entity = std::shared_ptr<Yeti>(new Yeti(pos));
                        } else if (entityName == "dog") {
                            entity = std::shared_ptr<Dog>(new Dog(pos));
                        } else if (entityName == "skeleton") {
                            entity = std::shared_ptr<Skeleton>(new Skeleton(pos));
                        } else if (entityName == "shark") {
                            entity = std::shared_ptr<Shark>(new Shark(pos));
                        } else if (entityName == "barberext") {
                            entity = std::shared_ptr<BarberExterior>(new BarberExterior(pos, _world->getSpriteSheet()));
                        } else if (entityName == "cyclops") {
                            entity = std::shared_ptr<Cyclops>(new Cyclops(pos));
                        } else if (entityName == "cheeseboss") {
                            entity = std::shared_ptr<CheeseBoss>(new CheeseBoss(pos));
                        } else if (entityName == "fleshchicken") {
                            entity = std::shared_ptr<FleshChicken>(new FleshChicken(pos));
                        } else if (entityName == "cannonboss") {
                            entity = std::shared_ptr<CannonBoss>(new CannonBoss(pos));
                        } else if (entityName == "logmonster") {
                            entity = std::shared_ptr<LogMonster>(new LogMonster(pos));
                        } else if (entityName == "boulderbeast") {
                            entity = std::shared_ptr<BoulderBeast>(new BoulderBeast(pos));
                        } else if (entityName == "tulipmonster") {
                            entity = std::shared_ptr<TulipMonster>(new TulipMonster(pos));
                        } else if (entityName == "treeboss") {
                            entity = std::shared_ptr<TreeBoss>(new TreeBoss(pos));
                        } else if (entityName == "creamboss") {
                            entity = std::shared_ptr<CreamBoss>(new CreamBoss(pos));
                        } else if (entityName == "altar") {
                            entity = std::shared_ptr<Altar>(new Altar(pos, false, _world->getSpriteSheet()));
                        } else if (entityName == "lightning") {
                            entity = std::shared_ptr<Lightning>(new Lightning(pos));
                        } else if (entityName == "chefboss") {
                            entity = std::shared_ptr<ChefBoss>(new ChefBoss(pos));
                        } else if (entityName == "burgerbeast") {
                            entity = std::shared_ptr<BurgerBeast>(new BurgerBeast(pos));
                        } else if (entityName == "explosion") {
                            entity = std::shared_ptr<Explosion>(new Explosion(pos));
                        } else if (entityName == "bombboy") {
                            entity = std::shared_ptr<BombBoy>(new BombBoy(pos));
                        } else if (entityName == "megabombboy") {
                            entity = std::shared_ptr<MegaBombBoy>(new MegaBombBoy(pos));
                        } else if (entityName == "fallingnuke") {
                            entity = std::shared_ptr<FallingNuke>(new FallingNuke(playerPos));
                        } else if (entityName == "soldier") {
                            entity = std::shared_ptr<Soldier>(new Soldier(pos));
                        } else if (entityName == "babyboss") {
                            entity = std::shared_ptr<BabyBoss>(new BabyBoss(pos));
                        } else if (entityName == "bigsnowman") {
                            entity = std::shared_ptr<BigSnowMan>(new BigSnowMan(pos));
                        } else if (entityName == "teethboss") {
                            entity = std::shared_ptr<TeethBoss>(new TeethBoss(pos));
                        } else if (entityName == "shroomboss") {
                            entity = std::shared_ptr<MushroomBoss>(new MushroomBoss(pos));
                        } else if (entityName == "swellingshroom") {
                            entity = std::shared_ptr<SwellingShroom>(new SwellingShroom(pos));
                        } else if (entityName == "blinker") {
                            entity = std::shared_ptr<Blinker>(new Blinker(pos));
                        } else if (entityName == "mushroid") {
                            entity = std::shared_ptr<Mushroid>(new Mushroid(pos));
                        } else if (entityName == "fungusman") {
                            entity = std::shared_ptr<FungusMan>(new FungusMan(pos));
                        } else if (entityName == "funguy") {
                            entity = std::shared_ptr<Funguy>(new Funguy(pos));
                        } else if (entityName == "frogboss") {
                            entity = std::shared_ptr<FrogBoss>(new FrogBoss(pos));
                        } else if (entityName == "fallingbomb") {
                            entity = std::shared_ptr<FallingBomb>(new FallingBomb(pos));
                        } else if (entityName == "thief") {
                            entity = std::shared_ptr<Thief>(new Thief(pos, true));
                        } else if (entityName == "octopusboss") {
                            entity = std::shared_ptr<OctopusBoss>(new OctopusBoss(pos));
                        } else if (entityName == "scythe") {
                            entity = std::shared_ptr<Scythe>(new Scythe(pos));
                        } else if (entityName == "penguinboss") {
                            entity = std::shared_ptr<PenguinBoss>(new PenguinBoss(pos));
                        } else if (entityName == "hypnopenguin") {
                            entity = std::shared_ptr<HypnoPenguin>(new HypnoPenguin(pos));
                        } else if (entityName == "devboss") {
                            entity = std::shared_ptr<DevBoss>(new DevBoss(pos));
                        } else if (entityName == "emberfly") {
                            entity = std::shared_ptr<EmberFly>(new EmberFly(pos));
                        } else if (entityName == "rockmonster") {
                            entity = std::shared_ptr<RockMonster>(new RockMonster(pos));
                        } else if (entityName == "burningeye") {
                            entity = std::shared_ptr<BurningEye>(new BurningEye(pos));
                        } else if (entityName == "rockdragon") {
                            entity = std::shared_ptr<RockDragon>(new RockDragon(pos));
                        } else {
                            return entityName + " is not a valid entity name";
                        }

                        entity->loadSprite(_world->getSpriteSheet());
                        entity->setWorld(_world);
                        _world->addEntity(entity);
                    }
                    return "Spawned " + std::to_string(amt) + " " + entityName + (amt > 1 ? "s" : "");
                } else {
                    return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "respawn",
            Command("Respawn the player",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                for (auto& entity : _world->getEntities()) {
                    if (entity->compare(_world->getPlayer().get())) {
                        return "Did not respawn because player has not been despawned";
                    }
                }

                processCommand("addhp:" + std::to_string(_world->getPlayer()->getMaxHitPoints()));
                _world->getPlayer()->activate();
                _world->addEntity(_world->getPlayer());
                return "Player respawned at full health";
            })
        },

        {
            "vibrate",
            Command("Cause the gamepad to vibrate",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (GamePad::isConnected()) {
                    if (parsedCommand.size() > 2) {
                        try {
                            int vibrationAmount = std::stoi(parsedCommand[1]);
                            long long time = std::stoll(parsedCommand[2]);

                            GamePad::vibrate(std::min(1.f, (float)vibrationAmount / 100.f) * (float)MAX_CONTROLLER_VIBRATION, time);
                            return "Controller vibrating at strength " + std::to_string(vibrationAmount) + " for " + std::to_string(time) + " milliseconds";
                        } catch (std::exception ex) {
                            return ex.what();
                        }
                    } else return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
                } else {
                    return "No gamepad connected";
                }
            })
        },

        {
            "clear inventory",
            Command("Clear the player's inventory",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                while (_world->getPlayer()->getInventory().getCurrentSize() != 0) {
                    _world->getPlayer()->getInventory().removeItemAt(0, _world->getPlayer()->getInventory().getItemAmountAt(0));
                }
                return "Removed all items from player's inventory";
            })
        },

        {
            "tco",
            Command("Toggle chunk outlines",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                _world->drawChunkOutline = !_world->drawChunkOutline;
                return "drawChunkOutline set to " + (_world->drawChunkOutline ? (std::string)"true" : "false");
            })
        },

        {
            "tp",
            Command("Teleport the player",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() == 3) {
                    try {
                        float x = std::stof(parsedCommand[1]);
                        float y = std::stof(parsedCommand[2]);
                        sf::Vector2f currentPos = _world->getPlayer()->getPosition();
                        _world->getPlayer()->move(x - currentPos.x, y - currentPos.y);

                        return "Player teleported to " + std::to_string(x) + ", " + std::to_string(y);
                    } catch (std::exception ex) {
                        return ex.what();
                    }
                } else return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
            })
        },

        {
            "hash-djb2",
            Command("Create a djb2 hash of a string",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() == 2) {
                    std::string text = parsedCommand[1];
                    unsigned int hash = 0;
                    for (int i = 0; i < text.length(); i++) {
                        hash = ((hash << 5) + hash) + (unsigned int)text.at(i);
                    }
                    return std::to_string(hash);
                } else return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
            })
        },

        {
            "hash",
            Command("Create a FNV-1a hash of a string",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() == 2) {
                    std::string text = parsedCommand[1];
                    unsigned int hash = 0x811c9dc5u;
                    for (int i = 0; i < text.length(); i++) {
                        hash = (hash ^ (unsigned int)text.at(i)) * 0x1000193u;
                    }
                    hash = (hash ^ (hash >> 16)) * 0x7feb352du;
                    hash = (hash ^ (hash >> 15)) * 0x846ca68bu;

                    return std::to_string(hash ^ (hash >> 16));
                } else return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
            })
        },

        {
            "lock",
            Command("Lock the command prompt",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                lock();
                return "Command prompt has been locked";
            })
        },

        {
            "tcbm",
            Command("Toggle terrain gen benchmark",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                BENCHMARK_TERRAIN_AND_BIOME_GEN = !BENCHMARK_TERRAIN_AND_BIOME_GEN;
                return (BENCHMARK_TERRAIN_AND_BIOME_GEN ? "Activated" : "Deactivated") + (std::string)" terrain generation benchmark";
            })
        },

        {
            "tms",
            Command("Toggle mob spawns",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                _world->disableMobSpawning = !_world->disableMobSpawning;
                return (_world->disableMobSpawning ? "Disabled" : "Enabled") + (std::string)" mob spawns";
            })
        },

        {
            "tes",
            Command("Toggle enemy spawns",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                _world->disableEnemySpawning = !_world->disableEnemySpawning;
                return (_world->disableEnemySpawning ? "Disabled" : "Enabled") + (std::string)" enemy spawns";
            })
        },

        {
            "help",
            Command("List all commands with descriptions",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                std::string output = "";
                for (auto& command : _commands) {
                    output += command.first + " - " + command.second.description + "\n";
                }
                return output;
            })
        },

        {
            "msg",
            Command("Display a message on the screen",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                int timeout = 5;
                int messageType = NORMAL;
                if (parsedCommand.size() >= 3) {
                    try {
                        timeout = stoi(parsedCommand[2]);
                    } catch (std::exception ex) {
                        return ex.what();
                    }
                }

                if (parsedCommand.size() == 4) {
                    auto messageTypeStr = parsedCommand[3];
                    if (messageTypeStr == "warn") messageType = WARN;
                    else if (messageTypeStr == "err") messageType = ERR;
                    else if (messageTypeStr == "debug") messageType = DEBUG;
                    else if (messageTypeStr != "normal") return "\"" + messageTypeStr + "\" is not a valid message type";
                }

                MessageManager::displayMessage(parsedCommand[1], timeout, messageType);
                return "";
            })
        },

        {
            "timestamp",
            Command("Display the current UNIX timestamp in milliseconds",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                return std::to_string(currentTimeMillis());
            })
        },

        {
            "loadchunksaroundplayer",
            Command("Force loadChunksAroundPlayer()",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                _world->loadChunksAroundPlayer();
                return "Called loadChunksAroundPlayer()";
            })
        },

        {
            "tpg",
            Command("Toggle prop generation",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                _world->disablePropGeneration = !_world->disablePropGeneration;
                return "disablePropGeneration set to " + (std::string)(_world->disablePropGeneration ? "true" : "false");
            })
        },

        {
            "toggledebug",
            Command("Toggle debug mode",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                DISPLAY_DEBUG_MESSAGES = !DISPLAY_DEBUG_MESSAGES;
                DEBUG_MODE = !DEBUG_MODE;
                return "DEBUG_MODE set to " + (std::string)(DEBUG_MODE ? "true" : "false");
            })
        },

        {
            "endenemycooldown",
            Command("End enemy spawn cooldown",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                _world->resetEnemySpawnCooldown();
                return "Ended enemy spawn cooldown";
            })
        },

        {
            "setscore",
            Command("Set the player's score",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                try {
                    if (parsedCommand.size() < 2) return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
                    PLAYER_SCORE = std::stof(parsedCommand[1]);
                    return "Score set to " + parsedCommand[1];
                } catch (std::exception ex) {
                    return ex.what();
                }
            })
        },

        {
            "removedroppeditems",
            Command("Remove all dropped items",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                int count = 0;
                for (const auto& entity : _world->getEntities()) {
                    if (entity->getEntityType() == "droppeditem") {
                        entity->deactivate();
                        count++;
                    }
                }

                return "Deactivated " + std::to_string(count) + " entities";
            })
        },

        {
            "setwavenumber",
            Command("Set the displayed wave number",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                try {
                    if (parsedCommand.size() < 2) return "Not enough parameters for command: " + (std::string)("\"") + parsedCommand[0] + "\"";
                    _world->setDisplayedWaveNumber(std::stoi(parsedCommand[1]));
                    return "Wave number set to " + parsedCommand[1];
                } catch (std::exception ex) {
                    return ex.what();
                }
            })
        },

        {
            "killenemies",
            Command("Remove all enemies",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                int count = 0;
                for (const auto& enemy : _world->getEnemies()) {
                    enemy->deactivate();
                    count++;
                }

                return "Deactivated " + std::to_string(count) + " entities";
            })
        },

        {
            "tdm",
            Command("Toggle diagonal movement",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                DIAGONAL_MOVEMENT_ENABLED = !DIAGONAL_MOVEMENT_ENABLED;
                return (DIAGONAL_MOVEMENT_ENABLED ? "Enabled" : "Disabled") + (std::string)" diagonal movement";
            })
        },

        {
            "tas",
            Command("Toggle autosave",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                AUTOSAVE_ENABLED = !AUTOSAVE_ENABLED;
                return (AUTOSAVE_ENABLED ? "Enabled" : "Disabled" + (std::string)" autosave");
            })
        },

        {
            "giveorbiter",
            Command("Give the player an orbiter",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    unsigned int orbiterId;
                    bool foundOrbiter = false;
                    std::string inputName = parsedCommand[1];
                    boost::to_lower(inputName);
                    for (auto& orbiterType : OrbiterType::ORBITER_TYPES) {
                        std::string orbiterName = orbiterType->getName();
                        boost::to_lower(orbiterName);
                        if (orbiterName == inputName) {
                            orbiterId = orbiterType->getId();
                            foundOrbiter = true;
                            break;
                        }
                    }

                    if (foundOrbiter) {
                        Entity* player = _world->getPlayer().get();
                        std::shared_ptr<Orbiter> orbiter = std::shared_ptr<Orbiter>(new Orbiter(90.f, orbiterId, player));
                        orbiter->loadSprite(_world->getSpriteSheet());
                        orbiter->setWorld(_world);
                        _world->addEntity(orbiter);
                        return "Player given orbiter \"" + parsedCommand[1] + "\"";
                    } else {
                        return "No orbiter named " + parsedCommand[1];
                    }
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "bighp",
            Command("Give the player a bunch of HP",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                processCommand("setmaxhp:100000000");
                processCommand("addhp:100000000");
                return "Player given 100000000 hit points";
            })
        },

        {
            "toggleplayer",
            Command("Toggle player visibility",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                _world->getPlayer()->toggleVisible();
                return "Toggled player visibility";
            })
        },

        {
            "resetach",
            Command("Reset all achivements",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                AchievementManager::resetAchievements();
                return "Attempted achievement reset";
            })
        },

        {
            "giveability",
            Command("Give the player an ability",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() == 2) {
                    for (const auto& ability : Ability::ABILITIES) {
                        std::string abilityName = ability->getName();
                        boost::to_lower(abilityName);
                        if (abilityName == parsedCommand[1]) {
                            AbilityManager::givePlayerAbility(ability->getId());
                            return "Player given ability \"" + parsedCommand[1] + "\"";
                        }
                    }

                    return "No ability named " + parsedCommand[1];
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "sap",
            Command("Set a parameter for an ability",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() == 4) {
                    for (const auto& ability : Ability::ABILITIES) {
                        std::string abilityName = ability->getName();
                        boost::to_lower(abilityName);
                        if (abilityName == parsedCommand[1]) {
                            for (const auto& parameter : ability->getParameters()) {
                                std::string parameterName = parameter.first;
                                //boost::to_lower(parameterName);
                                if (parameterName == parsedCommand[2]) {
                                    float value = 0.f;
                                    try {
                                        value = std::stof(parsedCommand[3]);
                                        if (AbilityManager::setParameter(ability->getId(), parameterName, value)) {
                                            return "Parameter \"" + parameterName + "\" set to " + std::to_string(value) + " for ability \"" + ability->getName() + "\"";
                                        } else {
                                            return "Player does not have ability \"" + ability->getName() + "\"";
                                        }
                                    } catch (std::exception ex) {
                                        return ex.what();
                                    }
                                }
                            }

                            return "No parameter named " + parsedCommand[2] + " for ability " + parsedCommand[1];
                        }
                    }

                    return "No ability named " + parsedCommand[1];
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "toggleculling",
            Command("Toggle frustum culling",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                Viewport::setCullingEnabled(!Viewport::isCullingEnabled());
                return (Viewport::isCullingEnabled() ? "Enabled" : "Disabled") + (std::string)" culling";
            })
        },

        {
            "addeffect",
            Command("Add an effect to the player",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() == 2) {
                    const std::string effectName = parsedCommand[1];
                    PlayerVisualEffectManager::addEffectToPlayer(effectName);
                    return "Player given effect \"" + effectName + "\"";
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "killplayer",
            Command("Kill the player",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                _world->getPlayer()->takeDamage(_world->getPlayer()->getHitPoints());
                return "";
            })
        },

        {
            "tbu",
            Command("Toggle save file backups",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                BACKUP_ENABLED = !BACKUP_ENABLED;
                return (BACKUP_ENABLED ? "Enabled" : "Disabled") + (std::string)" save backups";
            })
        },

        {
            "clearaltars",
            Command("Reset all altars",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                _world->_activatedAltars.clear();
                return "Cleared altar states";
            })
        },

        {
            "setspeed",
            Command("Set the player's speed",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() == 2) {
                    const float newSpeed = std::stof(parsedCommand[1]);
                    _world->getPlayer()->setBaseSpeed(newSpeed);
                    return "Set the player's speed to " + std::to_string(newSpeed);
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "gettags",
            Command("List all the tags that an item has",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    if (!std::regex_match(parsedCommand.at(1), std::regex("^[0-9]+$"))) {
                        std::shared_ptr<const Item> item = nullptr;
                        for (int i = 0; i < Item::ITEMS.size(); i++) {
                            std::string itemName = Item::ITEMS[i]->getName();
                            boost::to_lower(itemName);
                            if (parsedCommand.at(1) == itemName) {
                                item = Item::ITEMS[i];
                                std::string tagsString = "";
                                int tagsThisLine = 0;
                                for (const auto& tag : item->getTags()) {
                                    tagsThisLine++;
                                    
                                    tagsString += tag + ", ";

                                    if (tagsThisLine == 5) {
                                        tagsThisLine = 0;
                                        tagsString += "\n";
                                    }
                                }

                                if (tagsString.at(tagsString.size() - 1) == '\n') tagsString.pop_back();
                                if (stringEndsWith(tagsString, ", ")) {
                                    tagsString.pop_back();
                                    tagsString.pop_back();
                                }

                                return tagsString;
                            }
                        }
                        return parsedCommand.at(1) + " is not a valid item";
                    } else {
                        try {
                            int itemId = stoi(parsedCommand.at(1));
                            if (itemId >= Item::ITEMS.size()) return "Invalid item ID: " + std::to_string(itemId);

                            std::shared_ptr<const Item> item = Item::ITEMS[itemId];
                            std::string tagsString = "";
                            int tagsThisLine = 0;
                            for (const auto& tag : item->getTags()) {
                                tagsThisLine++;

                                tagsString += tag + ",";

                                if (tagsThisLine == 5) {
                                    tagsThisLine = 0;
                                    tagsString += "\n";
                                }
                            }

                            if (tagsString.at(tagsString.size() - 1) == '\n') tagsString.pop_back();
                            if (stringEndsWith(tagsString, ", ")) {
                                tagsString.pop_back();
                                tagsString.pop_back();
                            }

                            return tagsString;
                        } catch (std::exception ex) {
                            return ex.what();
                        }
                    }
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "bygro",
            Command("Compile a script",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    const bool debug = parsedCommand.size() == 3;

                    Bygro bygro;
                    bygro.loadAndCompile("data/functions/" + parsedCommand[1] + ".rois", debug);

                    ModManager::reloadFunctions();
                    return "Reloaded scripts";
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "resetstats",
            Command("Reset overall player stats. Only run this function from the main menu.",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                for (const auto& statEntry : STAT_NAMES) {
                    const auto& stat = statEntry.first;
                    StatManager::increaseStat(stat, -StatManager::getOverallStat(stat));
                }

                StatManager::saveOverallStats();
                return "Reset player stats.\nAlways restart the game after running this function.";
            })
        },

        {
            "resetunlocks",
            Command("Reset all conditional item unlocks",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                ConditionalUnlockManager::hardResetUnlocks();
                return "Reset item unlocks";
            })
        },

        {
            "toggleach",
            Command("Toggle achievements",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                DISABLE_ACHIEVEMENTS = !DISABLE_ACHIEVEMENTS;
                return (std::string)(DISABLE_ACHIEVEMENTS ? "Disabled" : "Enabled") + " achievements";
            })
        }, 

        {
            "togglestats",
            Command("Toggle stats",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                DISABLE_STATS = !DISABLE_STATS;
                return (std::string)(DISABLE_STATS ? "Disabled" : "Enabled") + " stats";
            })
        },

        {
            "toggleunlocks",
            Command("Toggle unlocks",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                DISABLE_UNLOCKS = !DISABLE_UNLOCKS;
                return (std::string)(DISABLE_UNLOCKS ? "Disabled" : "Enabled") + " unlocks";
            })
        },

        {
            "disableprog",
            Command("Disable progress persistence (achievements, stats, and item unlocks)",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                DISABLE_ACHIEVEMENTS = true;
                DISABLE_STATS = true;
                DISABLE_UNLOCKS = true;
                return "Disabled progress persistence";
            })
        },

        {
            "enableprog",
            Command("Enable progress persistence (achievements, stats, and item unlocks)",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                DISABLE_ACHIEVEMENTS = false;
                DISABLE_STATS = false;
                DISABLE_UNLOCKS = false;
                return "Enabled progress persistence";
            })
        },

        {
            "randitems",
            Command("Give the play a bunch of random items",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    try {
                        const int itemAmount = std::stoi(parsedCommand.at(1));
                        for (int i = 0; i < itemAmount; i++) {
                            const unsigned int itemId = randomInt(0, Item::ITEMS.size() - 1);
                            if (stringStartsWith(Item::ITEMS.at(itemId)->getName(), "_")) {
                                i--;
                                continue;
                            }
                            _world->getPlayer()->getInventory().addItem(itemId, 1);
                        }

                        return "Gave player " + std::to_string(itemAmount) + " items";
                    } catch (std::exception ex) {
                        return ex.what();
                    }
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "rollcredits",
            Command("Start the end game sequence",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                EndGameSequence::start();
                return "Started the end game sequence";
            })
        },

        {
            "sign",
            Command("Sign a file",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    const std::string path = parsedCommand[1];
                    FileIntegrityManager::signFile(path);
                    return "Attempted to sign " + path;
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "verify",
            Command("Verify a file",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    const std::string path = parsedCommand[1];
                    const bool verified = FileIntegrityManager::verifyFile(path);
                    return (verified ? "Verified " : "Failed to verify ") + path;
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "signall",
            Command("Sign all game files",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                FileIntegrityManager::signFiles();
                return "Attempted to sign all game files";
            })
        },

        {
            "verifyall",
            Command("Verify all game files",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                FileIntegrityManager::verifyFiles();
                return "Verified all game files";
            })
        },

        {
            "tmra",
            Command("Toggle MOVEMENT_RESETS_AIM",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                MOVEMENT_RESETS_AIM = !MOVEMENT_RESETS_AIM;
                return "MOVEMENT_RESETS_AIM set to " + (std::string)(MOVEMENT_RESETS_AIM ? "true" : "false");
            })
        },

        {
            "tar",
            Command("Toggle auto-reload",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                AUTO_RELOAD_ENABLED = !AUTO_RELOAD_ENABLED;
                return "Automatic reload " + (std::string)(AUTO_RELOAD_ENABLED ? "enabled" : "disabled");
            })
        },

        {
            "setdamage",
            Command("Set the player's damage multiplier",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    try {
                        const float multiplier = std::stof(parsedCommand.at(1));
                        _world->getPlayer()->setDamageMultiplier(multiplier);
                        return "Damage multiplier set to " + std::to_string(multiplier);
                    } catch (std::exception ex) {
                        return ex.what();
                    }
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        },

        {
            "nextitemid",
            Command("Get the next item id",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                return std::to_string(Item::ITEMS.size());
            })
        },

        {
            "nexteffectid",
            Command("Get the next effect id",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                return std::to_string(PlayerVisualEffectManager::getEffectCount());
            })
        },

        {
            "tua",
            Command("Toggle all items unlocked",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                UNLOCK_ALL_ITEMS = !UNLOCK_ALL_ITEMS;
                return "UNLOCK_ALL_ITMES set to " + std::string(UNLOCK_ALL_ITEMS ? "true" : "false");
            })
        },

        {
            "runse",
            Command("Run a Bygro script extension function",
            [this](std::vector<std::string>& parsedCommand)->std::string {
                if (parsedCommand.size() > 1) {
                    const std::string functionName = parsedCommand.at(1);
                    Interpreter interpreter;
                    const bool result = ScriptExtensions::execute(functionName, _world->getPlayer().get(), &interpreter);
                    return functionName + " returned " + std::string(result ? "true" : "false");
                } else {
                    return "Not enough parameters for commmand: " + (std::string)("\"") + parsedCommand[0] + "\"";
                }
            })
        }
    };
};

#endif
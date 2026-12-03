#pragma once

#include "raylib.h"
#include <cstddef>

class Dungeon;
class Room;
class Player;
class Combat;
class Enemy;

struct AutoCommand
{
    Vector2 movement{};
    Vector2 aim{};
    bool attack = false;
    bool switchWeapon = false;
    bool interact = false;
    bool reload = false;
};

// Decide entradas; nao altera o mundo, atributos ou regras de combate.
class AutoPlayer
{
public:
    AutoCommand decide(const Dungeon& dungeon, const Player& player, const Combat& combat, bool recruited);
    const char* getAction() const { return action; }

private:
    std::size_t destination = 0;
    const char* action = "Preparando exploracao";
    static Vector2 navigate(const Room& room, Vector2 start, Vector2 goal);
    static Vector2 evade(const Room& room, const Player& player, const Enemy& target);
};

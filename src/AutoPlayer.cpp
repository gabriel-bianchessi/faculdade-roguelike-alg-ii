#include "AutoPlayer.h"

#include "Dungeon.h"
#include "Player.h"
#include "Combat.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
#include <queue>

Vector2 AutoPlayer::navigate(const Room& room, Vector2 start, Vector2 goal)
{
    if (room.lineClear(start, goal, Config::playerHalfSize+1)) return Vector2Subtract(goal,start);
    // Um alvo encostado no obstaculo pode ocupar uma celula cuja grade larga
    // nao e transitavel. Aproxima pelo centro livre mais proximo com visada.
    Vector2 pathGoal = goal;
    if (!room.isWalkable(static_cast<int>(goal.x/Config::cellSize),static_cast<int>(goal.y/Config::cellSize)))
    {
        float best = 1e20f;
        for (int row=0;row<room.getRows();++row)
            for (int column=0;column<room.getColumns();++column)
            {
                const Vector2 center{(column+0.5f)*Config::cellSize,(row+0.5f)*Config::cellSize};
                const float distance = Vector2Distance(center,goal);
                if (room.isWalkable(column,row) && distance < best && room.lineClear(center,goal,4))
                { best=distance;pathGoal=center; }
            }
    }
    const auto path = room.findPath(start,pathGoal);
    Vector2 next = start;
    for (Vector2 point : path)
    {
        if (!room.lineClear(start,point,Config::playerHalfSize+0.5f)) break;
        next = point;
    }
    if (Vector2Distance(next,start) < 1 && !path.empty()) next = path[0];
    return Vector2Subtract(next,start);
}

Vector2 AutoPlayer::evade(const Room& room, const Player& player, const Enemy& target)
{
    const Vector2 start = player.getPosition();
    const Vector2 offset = Vector2Subtract(start,target.getPosition());
    const Vector2 tangent{-offset.y,offset.x};
    const float desired = target.getType() == EnemyType::Boss ? 310 : 220;
    float bestScore = -1e20f;
    Vector2 best{};
    for (int i = 0; i < 32; ++i)
    {
        const Vector2 move{std::cos(i*2*PI/32),std::sin(i*2*PI/32)};
        const Vector2 future = room.move(start,Vector2Scale(move,player.getSpeed()*0.25f),14);
        const float distance = Vector2Distance(future,target.getPosition());
        float score = -std::abs(distance-desired)*0.7f + Vector2DotProduct(move,Vector2Normalize(tangent))*12;
        if (Vector2Distance(start,future) < player.getSpeed()*0.20f) score -= 100;
        for (const Enemy& enemy : room.getEnemies())
        {
            const float safe = enemy.getType() == EnemyType::Boss ? 150 : 120;
            score -= std::max(0.0f,safe-Vector2Distance(future,enemy.getPosition()))*3;
        }
        for (const EnemyShot& shot : room.getEnemyShots())
        {
            const Vector2 next = Vector2Add(shot.position,Vector2Scale(shot.velocity,0.20f));
            score -= std::max(0.0f,65-Vector2Distance(future,next))*4;
        }
        for (const Spikes& trap : room.getSpikes())
            if (!trap.disabled && CheckCollisionCircleRec(future,24,trap.bounds)) score -= 200;
        if (score > bestScore) { bestScore = score; best = move; }
    }
    return best;
}

AutoCommand AutoPlayer::decide(const Dungeon& dungeon, const Player& player, const Combat& combat, bool recruited)
{
    AutoCommand command;
    const Room& room = dungeon.currentRoom();
    const Vector2 position = player.getPosition();
    command.aim = Vector2Add(position,player.getDirection());
    // Roteiro da masmorra fixa: chave, arsenal, tesouro, cura e chefe.
    constexpr int route[] = {2,3,9,3,4,5,10,13,10,5,4,3,2,8,2,3,4,5,6,11,6,7,12};
    if (destination < std::size(route) && room.getId() == route[destination]) ++destination;
    const Enemy* nearest = nullptr;
    float distance = 1e20f;
    for (const Enemy& enemy : room.getEnemies())
        if (enemy.isAlive() && Vector2Distance(position,enemy.getPosition()) < distance)
        { distance = Vector2Distance(position,enemy.getPosition()); nearest = &enemy; }
    if (nearest)
    {
        action = "Combatendo";
        command.switchWeapon = combat.getWeapon().category != WeaponCategory::Ranged;
        command.aim = nearest->getPosition();
        command.attack = true;
        command.movement = distance > 360 || !room.lineClear(position,nearest->getPosition(),4)
            ? navigate(room,position,nearest->getPosition()) : evade(room,player,*nearest);
        return command;
    }
    Vector2 goal = position;
    bool selected = false;
    if ((room.getId() == 1 && !recruited) || (room.getId() == 8 && !room.getNpc().healingUsed))
    {
        action = room.getId() == 1 ? "Recrutando o vigia" : "Buscando cura";
        goal = room.getNpc().position;
        selected = true;
        command.interact = Vector2Distance(goal,position) < 55;
    }
    if (!selected && room.getId() == 10 && !dungeon.isSecretOpen())
    {
        action = "Examinando passagem";
        goal = dungeon.getSecretPosition();
        goal.x -= 35;
        selected = true;
        command.interact = Vector2Distance(goal,position) < 15;
    }
    if (!selected && room.hasKey())
    {
        action = "Coletando chave";
        goal = room.getKeyPosition();
        selected = true;
    }
    if (!selected)
        for (const Item& item : room.getItems())
        {
            const bool useful = item.type == ItemType::Experience ||
                (item.type == ItemType::HealthKit && player.getHealth() < player.getMaxHealth()) ||
                (item.type == ItemType::Shield && player.getShield() < Config::shieldAmount) ||
                (item.type == ItemType::DamageBoost && player.getBonusRemaining() <= 0) ||
                (item.type == ItemType::Weapon && (item.weapon == WeaponType::Spear || item.weapon == WeaponType::Shotgun) &&
                    item.weapon != combat.getMeleeWeapon() && item.weapon != combat.getRangedWeapon());
            if (!useful) continue;
            action = "Coletando recursos";
            goal = item.position;
            selected = true;
            command.interact = item.type == ItemType::Weapon && Vector2Distance(goal,position) < 40;
            break;
        }
    if (!selected && room.hasPendingWaves())
    {
        action = "Aguardando reforcos";
        goal = room.getSpawn();
        selected = true;
    }
    if (!selected && destination < std::size(route))
    {
        action = "Explorando a fortaleza";
        // Refaz a ligacao entre salas se uma luta levou de volta a uma porta.
        int previous[14]{};
        std::queue<int> pending;
        previous[room.getId()] = room.getId();
        pending.push(room.getId());
        while (!pending.empty() && previous[route[destination]] == 0)
        {
            const Room* current = dungeon.findRoom(pending.front());
            pending.pop();
            for (const Connection& door : current->getConnections())
                if ((!door.locked || dungeon.hasKey()) && previous[door.to] == 0)
                { previous[door.to] = current->getId(); pending.push(door.to); }
        }
        int next = route[destination];
        if (previous[next] != 0)
        {
            while (previous[next] != room.getId() && next != room.getId()) next = previous[next];
            for (const Connection& door : room.getConnections())
                if (door.to == next) goal = {door.door.x+door.door.width/2,door.door.y+door.door.height/2};
        }
    }
    command.movement = navigate(room,position,goal);
    if (Vector2LengthSqr(command.movement) > 1) command.aim = goal;
    command.reload = combat.getWeapon().category == WeaponCategory::Ranged &&
        combat.getAmmo() < magazineCapacity(combat.getWeapon().type);
    return command;
}

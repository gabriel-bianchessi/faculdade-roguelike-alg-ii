#include "Game.h"
#include "raymath.h"
#include <cassert>
#include <iostream>

int main()
{
    // Retorno, avancos, ramificacoes, atalho, segredo e portao com chave.
    for (int source : {2,3,4,7,10})
    {
        Dungeon layout(42);
        layout.currentIndex=7;
        Player visitor;
        layout.finishDialogue(visitor);
        layout.currentIndex=9;
        layout.interactSecret(layout.getSecretPosition());
        const auto doors=layout.findRoom(source)->getConnections();
        for (const Connection& door : doors)
        {
            Dungeon dungeon=layout;
            dungeon.currentIndex=source-1;
            dungeon.keyCollected=true;
            Room& room=dungeon.currentRoom();
            const Vector2 center{door.door.x+door.door.width/2,door.door.y+door.door.height/2};
            Player player(center);
            std::vector<Vector2> candidates;
            for (int row=0;row<room.getRows() && candidates.size()<2;++row)
                for (int column=0;column<room.getColumns() && candidates.size()<2;++column)
                {
                    const Vector2 point{(column+.5f)*Config::cellSize,(row+.5f)*Config::cellSize};
                    if (room.freePosition(point,24) && Vector2Distance(point,center)>Config::waveSpawnDistance)
                        candidates.push_back(point);
                }
            assert(candidates.size()==2);
            room.configureWaves({{Enemy(candidates[0])},{Enemy(candidates[1])}},candidates);
            assert(room.hasLivingEnemies() && !dungeon.update(1,player));
            for (Enemy& enemy:room.getEnemies()) enemy.takeDamage(10000);
            assert(!room.hasLivingEnemies() && room.hasPendingWaves());
            assert(!dungeon.update(.01f,player)); // Regressao: intervalo antes da segunda onda.
            room.updateWaves(1,player);
            assert(room.isWaveWaiting() && !dungeon.update(.01f,player));
            room.updateWaves(Config::waveDelay,player);
            assert(room.hasLivingEnemies() && !dungeon.update(.01f,player));
            for (Enemy& enemy:room.getEnemies()) enemy.takeDamage(10000);
            assert(!dungeon.update(.01f,player)); // Intervalo antes da ultima onda.
            room.updateWaves(Config::waveDelay+.01f,player);
            assert(!room.hasPendingWaves() && room.hasLivingEnemies());
            assert(!dungeon.update(.01f,player)); // Ultima onda ainda tem sobreviventes.
            for (Enemy& enemy:room.getEnemies()) enemy.takeDamage(10000);
            room.getDyingEnemies().push_back(room.getEnemies()[0]);
            if (door.locked)
            {
                dungeon.keyCollected=false;
                assert(!dungeon.update(.01f,player)); // A chave continua obrigatoria.
                dungeon.keyCollected=true;
            }
            assert(dungeon.update(.01f,player)); // Mortos e animacoes nao bloqueiam a liberacao.
            assert(dungeon.currentRoom().getId()==door.to);
        }
    }
    std::cout<<"OK: todas as portas bloqueadas entre ondas e na ultima onda; liberacao final e chave preservadas.\n";
}

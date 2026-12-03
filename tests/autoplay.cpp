#include "Game.h"
#include "raymath.h"
#include <cassert>
#include <iostream>

void controls()
{
    Game game;
    game.selectedOption=3;
    game.input.confirm=true;
    game.update(0);
    assert(game.autonomous && game.state==GameState::DifficultySelection);
    game.selectedOption=1;
    game.update(0);
    assert(game.state==GameState::Playing);
    game.input={};
    game.update(.1f);
    const Vector2 position=game.player.getPosition();
    game.input.escape=true;
    game.update(.1f);
    assert(game.state==GameState::Paused);
    const float elapsed=game.elapsedTime;
    game.input={};
    game.update(10);
    assert(game.elapsedTime==elapsed && Vector2Distance(position,game.player.getPosition())==0);
    game.selectedOption=3;
    game.input.confirm=true;
    game.update(0);
    assert(!game.autonomous && game.state==GameState::Playing);
    game.input={};
    game.update(.1f);
    assert(Vector2Distance(position,game.player.getPosition())==0);
    game.changeState(GameState::Menu);
    game.selectedOption=0;
    game.input.confirm=true;
    game.update(0);
    assert(!game.autonomous && game.state==GameState::DifficultySelection);
}

void play(unsigned int seed, Difficulty difficulty)
{
    Game game;
    game.autonomous=true;
    game.difficulty=difficulty;
    game.startNewGame();
    game.dungeon=Dungeon(seed,difficulty);
    int lastRoom=0;
    for (int frame=0; frame<120000 && game.state!=GameState::Victory && game.state!=GameState::Defeat; ++frame)
    {
        game.input={};
        game.update(1.0f/60);
        const int id=game.dungeon.currentRoom().getId();
        if (lastRoom!=id)
        {
            std::cout<<"Auto "<<seed<<' '<<difficultyName(difficulty)<<" sala "<<id<<" vida "<<game.player.getHealth()<<std::endl;
            lastRoom=id;
        }
    }
    std::cout<<"Final "<<seed<<" estado "<<static_cast<int>(game.state)<<" tempo "<<game.elapsedTime
        <<" HP "<<game.player.getHealth()<<" pos "<<game.player.getPosition().x<<','<<game.player.getPosition().y
        <<" acao "<<game.autoPlayer.getAction()<<std::endl;
    assert(game.state==GameState::Victory);
    assert(game.dungeon.getDiscoveredCount()==13 && game.dungeon.hasKey());
    assert(game.companion.isActive() && game.dungeon.isSecretOpen());
    assert(game.player.getLevel()>1 && game.player.getDistance()>10000);
    const float elapsed=game.elapsedTime;
    game.input={};
    game.update(5);
    assert(game.state==GameState::Victory && game.elapsedTime==elapsed); // Aguarda a pessoa no resultado.
    game.input.confirm=true;
    game.update(0);
    assert(game.autonomous && game.state==GameState::Playing && !game.companion.isActive());
    assert(game.player.getLevel()==1 && game.elapsedTime==0);
}

int main()
{
    controls();
    play(42,Difficulty::Normal);
    play(7,Difficulty::Easy);
    play(123,Difficulty::Hard);
    std::cout<<"OK: modo autonomo real, tres dificuldades, 13 salas, NPCs, XP, chefe, pausa e controle humano.\n";
}

#include "Game.h"
#include <cassert>
#include <filesystem>
#include <iostream>

void atlas(const char* name, int size, int rows)
{
    const auto root=std::filesystem::path("resources/interactives")/name;
    Image image=LoadImage((root/"atlas.png").string().c_str());
    assert(IsImageValid(image) && image.width==size*4 && image.height==size*rows);
    UnloadImage(image);
    for (int row=0;row<rows;++row)
        for (int column=0;column<4;++column)
        {
            const auto file=root/"frames"/(std::to_string(row)+"-"+std::to_string(column)+".png");
            Image frame=LoadImage(file.string().c_str());
            assert(IsImageValid(frame) && frame.width==size && frame.height==size);
            Color* pixels=LoadImageColors(frame);
            int visible=0;
            for (int y=0;y<size;++y)
                for (int x=0;x<size;++x)
                {
                    const Color pixel=pixels[y*size+x];
                    assert(pixel.a==0 || pixel.a==255);
                    if (pixel.a) { ++visible; assert(x>0 && x<size-1 && y>0 && y<size-1); }
                }
            assert(visible>1000);
            UnloadImageColors(pixels); UnloadImage(frame);
        }
}

int main()
{
    SetTraceLogLevel(LOG_WARNING);
    atlas("key",144,1); atlas("spikes",267,3); atlas("lever",324,2);
    Room room;
    room.setObstacles({});
    room.getSpikes().push_back({{200,300,180,48},1});
    room.getLevers().push_back({{150,324},1});
    Player player({230,324});
    room.getEnemies().emplace_back(Vector2{250,324});
    Spikes& trap=room.getSpikes()[0];
    assert(trap.getSpriteRow()==0);
    room.updateHazards(Config::trapRestDuration+.01f,player);
    assert(trap.getSpriteRow()==1 && player.getHealth()==60 && room.getEnemies()[0].getHealth()==40);
    for (int frame=0;frame<4;++frame)
    {
        Spikes visual=trap;
        visual.timer=frame*.25f+.01f;
        assert(visual.getSpriteFrame()==frame);
    }
    room.updateHazards(Config::trapWarningDuration,player);
    assert(trap.getSpriteRow()==2 && player.getHealth()==45 && room.getEnemies()[0].getHealth()==25);
    for (int frame=0;frame<4;++frame)
    {
        Spikes visual=trap; visual.timer=frame*.1f+.01f;
        assert(visual.getSpriteFrame()==frame);
    }
    assert(room.getLevers()[0].getSpriteRow()==0);
    assert(room.interactLever({150,324}));
    assert(room.getLevers()[0].getSpriteRow()==1);
    assert(trap.getSpriteRow()==0 && trap.getSpriteFrame()==0);
    room.updateHazards(10,player);
    assert(player.getHealth()==45 && room.getEnemies()[0].getHealth()==25);
    Dungeon dungeon(42);
    dungeon.currentIndex=8;
    Player collector(dungeon.currentRoom().getKeyPosition());
    dungeon.update(0,collector);
    assert(dungeon.hasKey() && !dungeon.currentRoom().hasKey() && collector.hasCollected(8));
    dungeon.update(0,collector);
    assert(collector.getItemsCollected()==1);
    Game game;
    game.startNewGame();
    game.dungeon.currentIndex=3;
    auto& paused=game.dungeon.currentRoom().getSpikes()[0];
    paused.state=SpikeState::Warning; paused.timer=.6f;
    game.input.escape=true; game.update(0);
    game.input={}; game.update(10);
    assert(game.state==GameState::Paused && paused.timer==.6f && paused.getSpriteFrame()==2);
    game.startNewGame();
    assert(!game.dungeon.hasKey());
    assert(game.dungeon.findRoom(4)->getSpikes()[0].getSpriteRow()==0);
    game.dungeon.currentIndex=3;
    game.input={};
    auto& lever=game.dungeon.currentRoom().getLevers()[0];
    game.player.enterRoom(lever.position);
    game.input.interact=true;
    game.update(.01f);
    assert(lever.activated && lever.getSpriteRow()==1);
    assert(game.dungeon.currentRoom().getSpikes()[0].disabled);
    std::cout<<"OK: 24 sprites chave/espinhos/alavanca, transparencia, quadros/estados, dano, alavanca, coleta unica, pausa e reset.\n";
}

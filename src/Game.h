#pragma once

#include "raylib.h"
#include "Player.h"
#include "Room.h"
#include "Combat.h"
#include "Dungeon.h"
#include "Ranking.h"
#include "Companion.h"
#include "AutoPlayer.h"

enum class GameState
{
    Menu,
    DifficultySelection,
    Ranking,
    Playing,
    Paused,
    Attributes,
    Inventory,
    Dialogue,
    Victory,
    Defeat
};

class Game
{
public:
    void run();

private:
    struct Input
    {
        bool up = false;
        bool down = false;
        bool confirm = false;
        bool escape = false;
        bool click = false;
        bool attack = false;
        bool switchWeapon = false;
        bool dash = false;
        bool reload = false;
        bool interact = false;
        bool attributes = false;
        bool inventory = false;
        bool mute = false;
        bool volumeUp = false;
        bool volumeDown = false;
        Vector2 mouse = {};
        Vector2 movement = {};
    };

    GameState state = GameState::Menu;
    Input input;
    bool exitRequested = false;
    bool showingInstructions = false;
    int selectedOption = 0;
    float elapsedTime = 0.0f;
    int dialogueLine = 0;
    int helpPage = 0;
    int rankingPage = 0;
    std::string rankingPath;
    std::vector<Result> ranking;
    bool resultSaved = false;
    bool rankingSaveFailed = false;
    Difficulty difficulty = Difficulty::Normal;
    Dungeon dungeon;
    Player player;
    Combat combat;
    Companion companion;
    bool autonomous = false;
    AutoPlayer autoPlayer;
    float autoMenuRemaining = 0;
    Camera2D camera = {};
    Texture2D knightTexture = {};
    Texture2D keyTexture = {};
    Texture2D spikeTexture = {};
    Texture2D leverTexture = {};
    std::array<Texture2D,4> enemyTextures = {};
    Texture2D hostileShotTexture = {};
    std::array<Texture2D,2> npcTextures = {};

    void initialize();
    void readInput();
    void updateAutonomousInput(float deltaTime);
    void update(float deltaTime);
    void draw() const;
    void shutdown();
    void startNewGame();
    void changeState(GameState nextState);
    int readMenuChoice(int optionCount);
    Rectangle optionBounds(int index) const;
    void drawOptions(const char* const* options, int count) const;
    static void drawCentered(const char* text, int y, int fontSize, Color color);
    static Camera2D getUiCamera();
    void drawWorld() const;
    void drawStatusPanels() const;
    void drawInstructions() const;
    void drawMainMenu() const;
    void drawRanking() const;
    void drawInventory() const;
    const char* dialogueText() const;
};

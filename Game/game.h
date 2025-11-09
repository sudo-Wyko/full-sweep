#pragma once

#include "raylib.h"
#include "../Grid/grid.h"
#include "../Solver/solver.h"
#include "../Constants/constants.h"
#include "../CardAtlas/cardatlas.h"
#include "../GameState/gamestate.h"

class Game
{

public:
    Game();
    ~Game();
    void Run();
private:
    void Draw();
    void Update();

    Grid *game_grid;
    Solver *solver;
    GameState game_state;

    Vector2 mouse_pos;

    bool hasGeneratedMines = false;
    bool hasLost = false;
    bool hasWon = false;
    bool isAutoSolveActive = false;

    int high_score;
    int round;

    Shader crt_effect;
    int resolution_loc;
    int time_loc;
    RenderTexture2D shader_target;

    Sound card_sfx;
    Sound drawdeck_sfx;
    Sound explosion_sfx;
    Font game_font;

};


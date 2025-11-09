#pragma once

#include "raylib.h"
#include "raymath.h"
#include "../Card/card.h"
#include "../CardAtlas/cardatlas.h"
#include "../Constants/constants.h"
#include "../Utils/utils.h"

#include <array>
#include <vector>
#include <queue>
#include <algorithm>

class Grid
{

public:
    Grid();

    void Generate(Vector2 mouse_pos);
    void Reset();
    void Draw();
    void Update(Vector2 mouse_pos);
    void Reveal(Vector2 mouse_pos, bool &isGameOver);
    void ToggleFlag(Vector2 mouse_pos);

    void UpdateValue(Card *card);
    void GenPowCards(const std::vector<Card*> &safe_zone);
    void TriggerPowCard(Card::PowerType powertype);
    bool CheckWin();
    Card* GetCard(Vector2 mouse_pos);
    std::vector<Card*> GetNeighbors(Card *src_card);
    std::array<std::array<Card, Constants::GRID_COLUMNS>, Constants::GRID_ROWS> &GetGrid();
    
    int score = 0;
    float total_time = 90.f; //secs
    float curr_time = total_time;
    bool hasBeenGenerated = false;

private:
    std::array<std::array<Card, Constants::GRID_COLUMNS>, Constants::GRID_ROWS> card_grid;
    std::vector<Card*> card_stack;
    std::vector<AnimatedCard> animated_cards;
    int tot_revealed;
    int tot_flagged;
    int tot_mines = 10;

};


#pragma once

#include "raylib.h"
#include "raymath.h"
#include "../Constants/constants.h"
#include "../CardAtlas/cardatlas.h"
#include "../Utils/utils.h"

struct AnimatedCard {
    Vector2 start_pos;
    Vector2 end_pos;   // matches the real grid position
    float progress;   // 0 → 1
    float duration;
    bool finished;
    int texture_idx; // which card to display

    void Update(float dt) {
        if(finished) return;
        progress += dt / duration;
        if(progress >= 1.0f) {
            progress = 1.0f;
            finished = true;
        }
    }

    void Draw(Texture2D &atlas, Rectangle src) {
        Vector2 pos = {
            start_pos.x + (end_pos.x - start_pos.x) * EaseOutCubic(progress),
            start_pos.y + (end_pos.y - start_pos.y) * EaseOutCubic(progress)
        };
        Rectangle dest = { pos.x, pos.y, src.width, src.height };
        DrawTexturePro(atlas, src, dest, {src.width/2, src.height/2}, 0.0f, WHITE);
    }
};

class Card
{

public:
    enum class CardState { HIDDEN, REVEALED, FLAGGED };
    enum class PowerType { NONE, EXTRA_TIME, DOUBLE_SCORE, REVEAL_MINE };
    
    Card() : row(0), col(0) {}
    Card(int row, int col) : row(row), col(col) {}

    bool operator==(const Card &other) const
    {
        return row == other.row && col == other.col;
    }

    void Draw(bool isDrawCard);
    void Update(Vector2 mouse_pos);

    CardState GetState();
    PowerType GetPowerType();
    int GetRow();
    int GetCol();
    int GetValue();
    bool IsMine();
    bool IsHighlighted();

    void SetValue(int newval);
    void SetState(CardState newstate);
    void SetMine(bool boolean);
    void SetHighlight(bool boolean);
    void SetPowerType(PowerType type);

    //-- FX-related code -- //
    void DrawAnim(Vector2 start_pos, Vector2 end_pos, float duration);

    Vector2 grid_pos = 
    {
       Constants::GRID_MARGINX + col * (Constants::CARD_WIDTH + Constants::CARD_SPACING), 
       Constants::GRID_MARGINY + row * (Constants::CARD_HEIGHT + Constants::CARD_SPACING)
    };

    Vector2 deck_pos =
    {
        Constants::WINDOW_WIDTH - 175.f, Constants::WINDOW_HEIGHT - 175.f
    };

    Vector2 current_pos;
    Vector2 target_pos;
    Vector2 velocity;
    bool isMoving;
    float move_prog;
    float move_dur;
    float rot_angle;
    float max_rot = 25.f;

    float hover_scale = 1.f;
    float hover_anim = 0.f;
    bool isHovered = false;

    float click_scale = 1.f;
    float click_anim = 0.f;
    bool isClicked = false;

    

private:
    int row = 0;
    int col = 0;
    int value = 0;
    bool isMine = false;
    bool isHighlighted = false;
    CardState state = CardState::HIDDEN;
    PowerType powertype = PowerType::NONE;

};

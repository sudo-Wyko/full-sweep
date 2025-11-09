#include "card.h"

void Card::Draw(bool isCard)
{

    float final_scale = hover_scale * click_scale;
    float px = Constants::GRID_MARGINX + col * (Constants::CARD_WIDTH + Constants::CARD_SPACING);
    float py = Constants::GRID_MARGINY + row * (Constants::CARD_HEIGHT + Constants::CARD_SPACING);

    int index = 2; // the back-face card is index 2, so we set that as the default.
        if(powertype == Card::PowerType::NONE)
        {
            if(state == Card::CardState::FLAGGED)
                index = 11;
            if(state == Card::CardState::REVEALED && isMine)
                index = 0;
            if(state == Card::CardState::REVEALED && value == 0 && !isMine)
                index = 1;
            if(state == Card::CardState::REVEALED && value == 1 && !isMine)
                index = 3;
            if(state == Card::CardState::REVEALED && value == 2 && !isMine)
                index = 4;
            if(state == Card::CardState::REVEALED && value == 3 && !isMine)
                index = 5;
            if(state == Card::CardState::REVEALED && value == 4 && !isMine)
                index = 6;
            if(state == Card::CardState::REVEALED && value == 5 && !isMine)
                index = 7;
            if(state == Card::CardState::REVEALED && value == 6 && !isMine)
                index = 8;
            if(state == Card::CardState::REVEALED && value == 7 && !isMine)
                index = 9;
            if(state == Card::CardState::REVEALED && value == 8 && !isMine)
                index = 10;
        }

        else if(powertype == Card::PowerType::DOUBLE_SCORE && state == Card::CardState::REVEALED) 
            index = 12;
        else if(powertype == Card::PowerType::EXTRA_TIME && state == Card::CardState::REVEALED)
            index = 13;
        else if(powertype == Card::PowerType::REVEAL_MINE && state == Card::CardState::REVEALED)
            index = 14;

    // -- Drawing the card texture -- //
    Texture2D &texture = CardAtlas::GetTexture();
    Rectangle src = CardAtlas::GetCard(index);

    Vector2 origin =
    {
        Constants::CARD_WIDTH / 2.f,
        Constants::CARD_HEIGHT / 2.f
    };

    Vector2 card_center = { px + Constants::CARD_WIDTH / 2.0f, py + Constants::CARD_HEIGHT / 2.0f };
    Vector2 light_loc = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
    Vector2 shadow_dir = Vector2Normalize(Vector2Subtract(card_center, light_loc)); 

    float base_shadow_dist = 7.f;
    Vector2 shadow_offset = Vector2Scale(shadow_dir, base_shadow_dist * hover_scale);

    Rectangle shadow_grid_dest =
    {
        px + Constants::CARD_WIDTH / 2.0f,
        py + Constants::CARD_HEIGHT / 2.0f,
        Constants::CARD_WIDTH * final_scale,
        Constants::CARD_HEIGHT * final_scale
    };

    Rectangle shadow_dest =
    {
        current_pos.x + Constants::CARD_WIDTH / 2.0f + shadow_offset.x,
        current_pos.y + Constants::CARD_HEIGHT / 2.0f + shadow_offset.y,
        Constants::CARD_WIDTH * final_scale,
        Constants::CARD_HEIGHT * final_scale
    };

    Rectangle dest = 
    {
        current_pos.x + Constants::CARD_WIDTH / 2.0f, 
        current_pos.y + Constants::CARD_HEIGHT / 2.0f, 
        (float)Constants::CARD_WIDTH * final_scale, 
        (float)Constants::CARD_HEIGHT * final_scale
    };

    if(!isCard)
        DrawTexturePro(texture, src, shadow_grid_dest, origin, 0.f, Fade(BLACK, 0.25f));

    DrawTexturePro(texture, src, shadow_dest, origin, rot_angle, Fade(BLACK, 0.5f));
    DrawTexturePro(texture, src, dest, origin, rot_angle, WHITE);

}

void Card::Update(Vector2 mouse_pos)
{

    // -- FX-related code -- //
    Rectangle dest = 
    {
        (float)Constants::GRID_MARGINX + col * (Constants::CARD_WIDTH + Constants::CARD_SPACING),
        (float)Constants::GRID_MARGINY + row * (Constants::CARD_HEIGHT + Constants::CARD_SPACING),
        (float)Constants::CARD_WIDTH,
        (float)Constants::CARD_HEIGHT
    };

    isHovered = CheckCollisionPointRec(mouse_pos, dest);

    float target_scale = isHovered ? 1.1f : 1.f;
    hover_scale = Lerp(hover_scale, target_scale, 18.f * GetFrameTime());

    if((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) && isHovered)
    {
        isClicked = true;
        click_anim = 0.0f;
    }

    if(isClicked)
    {
        click_anim += GetFrameTime() * 3.0f;
        if(click_anim >= 1.0f)
        {
            click_anim = 1.0f;
            isClicked = false;
        }

        float elastic = EaseOutElastic(click_anim);
        click_scale = 1.0f + (0.25f * (1.0f - elastic));
    }

    else
        click_scale = Lerp(click_scale, 1.0f, 10.0f * GetFrameTime());

    if(isMoving)
    {

        Vector2 prev_pos = current_pos;

        move_prog += GetFrameTime() / move_dur;
        if(move_prog >= 1.0f)
        {
            move_prog = 1.0f;
            isMoving = false;
        }

        current_pos.x = current_pos.x + (target_pos.x - current_pos.x) * EaseOutElastic(move_prog);
        current_pos.y = current_pos.y + (target_pos.y - current_pos.y) * EaseOutElastic(move_prog);
        
        //for velocity-based rotation
        velocity.x = current_pos.x - prev_pos.x;
        velocity.y = current_pos.y - prev_pos.y;

        float targetRotation = Clamp(velocity.x * 3.f - velocity.y * 1.5f, - max_rot, max_rot);
        rot_angle = Lerp(rot_angle, targetRotation, 14.f * GetFrameTime());
    }

}

void Card::DrawAnim(Vector2 start_pos, Vector2 end_pos, float duration)
{

    current_pos = start_pos;
    target_pos = end_pos;
    move_prog = 0.f;
    move_dur = duration;
    isMoving = true;

}

int Card::GetCol()
{
    return this->col;
}

int Card::GetRow()
{
    return this->row;
}

int Card::GetValue()
{
    return this->value;
}

bool Card::IsMine()
{
    return this->isMine;
}

bool Card::IsHighlighted()
{
    return this->isHighlighted;
}

Card::CardState Card::GetState()
{
    return this->state;
}

Card::PowerType Card::GetPowerType()
{
    return this->powertype;
}

void Card::SetValue(int newval)
{
    this->value = newval;
}

void Card::SetState(Card::CardState newstate)
{
    this->state = newstate;
}

void Card::SetMine(bool boolean)
{
    this->isMine = boolean;
}

void Card::SetHighlight(bool boolean)
{
    this->isHighlighted = boolean;
}

void Card::SetPowerType(Card::PowerType type)
{
    this->powertype = type;
}





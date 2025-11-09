#include "cardatlas.h"
#include "../Utils/utils.h"

Texture2D CardAtlas::texture = { 0 };
std::vector<Rectangle> CardAtlas::cards;

void CardAtlas::Load()
{
    texture = LoadTex
        (
            "assets/sprites/Cards.png", 
            Constants::CARD_WIDTH, 
            Constants::CARD_HEIGHT, 
            1, 
            15, 
            cards
        );
}

void CardAtlas::Unload()
{
    UnloadTexture(texture);
    cards.clear();
}

Texture2D& CardAtlas::GetTexture()
{
    return texture;
}

Rectangle CardAtlas::GetCard(int index)
{
    return cards[index];
}


#pragma once

#include "raylib.h"
#include <vector>
#include <string>

class CardAtlas
{

public:
    static void Load();
    static void Unload();

    static Texture2D &GetTexture();
    static Rectangle GetCard(int index);

private:
    static Texture2D texture;
    static std::vector<Rectangle> cards;

};

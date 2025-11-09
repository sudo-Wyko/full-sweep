#pragma once

#include <raylib.h>
#include <raymath.h>
#include <random>
#include "../Constants/constants.h"

inline std::mt19937 &RNG()
{
    static std::mt19937 rng(std::random_device{}());
    return rng;
}

// Written with the help of ChatGPT
inline float EaseOutElastic(float t)
{
    const float c4 = (2 * PI) / 3;
    return (t == 0.0f) ? 0.0f :
            (t == 1.0f) ? 1.0f :
            powf(2, -10 * t) * sinf((t * 10 - 0.75f) * c4) + 1;
}

// Written with the help of ChatGPT
inline float EaseOutCubic(float t)
{
    t = t - 1.f;
    return t*t*t + 1.f;
}

inline static Texture2D LoadTex(const std::string &filepath, int width, int height, int row, int col, std::vector<Rectangle> &atlas)
{
    Texture2D texture = LoadTexture(filepath.c_str());
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    
    atlas.reserve(row * col);
    for(int i = 0; i < row; i++)
        for(int j = 0; j < col; j++)
        {
            Rectangle rect =
            {
                (float)(j * width),
                (float)(i * height),
                (float)width,
                (float)height
            };

            atlas.push_back(rect);
        }
        
    return texture;
}

inline static void UnloadTex(Texture2D &texture, std::vector<Rectangle> &atlas)
{
    UnloadTexture(texture);
    atlas.clear();
}


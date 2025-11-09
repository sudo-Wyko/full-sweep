#pragma once

struct Constants
{
    // these are in px
    const static int WINDOW_WIDTH = 1660;
    const static int WINDOW_HEIGHT = 980;

    const static int CARD_WIDTH = 75;
    const static int CARD_HEIGHT = 99;
    constexpr static float CARD_SPACING = 5.f;
    
    const static int GRID_COLUMNS = 9;
    const static int GRID_ROWS = 9;

    constexpr static float GRID_MARGINX = WINDOW_WIDTH * 0.4f;
    constexpr static float GRID_MARGINY = 20.f;
};

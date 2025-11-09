#include "game.h"

Game::Game() :   
    game_grid(new Grid()),
    solver(new Solver(game_grid)),
    game_state(GameState::MAIN_MENU),
    mouse_pos {0, 0},
    hasGeneratedMines(false),
    hasLost(false),
    hasWon(false),
    isAutoSolveActive(false),
    high_score(0),
    round(1)

{

    FILE *file = fopen("stats.txt", "r");
    if(file)
    {
        fscanf(file, "%d", &high_score);
        fclose(file);
    }
    SetTraceLogLevel(LOG_NONE);
    InitWindow(Constants::WINDOW_WIDTH, Constants::WINDOW_HEIGHT, "Full Sweep");
    InitAudioDevice();
    SetTargetFPS(60);

    crt_effect = LoadShader(0, "crt.fs");
    resolution_loc = GetShaderLocation(crt_effect, "resolution");
    time_loc = GetShaderLocation(crt_effect, "time");

    shader_target = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());

    CardAtlas::Load();
    
    card_sfx = LoadSound("assets/sfx/card1.ogg");
    drawdeck_sfx = LoadSound("assets/sfx/cardFan2.ogg");
    explosion_sfx = LoadSound("assets/sfx/explosion_release1.ogg");
    game_font = LoadFont("assets/balatro.ttf/balatro.ttf");

}

Game::~Game()
{

    delete solver;
    delete game_grid;

    UnloadFont(game_font);
    UnloadSound(explosion_sfx);
    UnloadSound(drawdeck_sfx);
    UnloadSound(card_sfx);

    CardAtlas::Unload();

    UnloadRenderTexture(shader_target);
    UnloadShader(crt_effect);

    CloseAudioDevice();
    CloseWindow();

}

void Game::Run()
{
    while(!WindowShouldClose())
    {
        Update();
        Draw();
    }

}

void Game::Update()
{

    switch(game_state)
    {
        case GameState::MAIN_MENU :
            if(IsKeyPressed(KEY_ENTER))
                game_state = GameState::PLAYING;
            break;

        case GameState::PLAYING :

            mouse_pos = GetMousePosition();
            game_grid->Update(mouse_pos);

            if(game_grid->hasBeenGenerated && !hasLost)
            {
                game_grid->curr_time -= GetFrameTime();
                if(game_grid->curr_time <= 0)
                {
                    game_grid->curr_time = 0;
                    hasLost = true;
                    game_state = GameState::GAME_OVER;
                }
            }

            if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                mouse_pos = GetMousePosition();
                if(!game_grid->hasBeenGenerated)
                {
                    game_grid->Generate(mouse_pos);
                    PlaySound(drawdeck_sfx);
                    hasGeneratedMines = true;
                }
                else
                    PlaySound(card_sfx);

                game_grid->Reveal(mouse_pos, hasLost);
            }

            if(IsMouseButtonPressed(MOUSE_RIGHT_BUTTON))
            {
                mouse_pos = GetMousePosition();
                game_grid->ToggleFlag(mouse_pos);
                PlaySound(card_sfx);
            }

            if(IsKeyPressed(KEY_ENTER))
            {
                if(isAutoSolveActive) isAutoSolveActive = false;
                else isAutoSolveActive = true;

                if(!game_grid->hasBeenGenerated)
                {
                    PlaySound(drawdeck_sfx);
                    hasGeneratedMines = true;
                }
                else
                    PlaySound(card_sfx);
            }

            if(hasLost)
            {
                PlaySound(card_sfx);
                game_state = GameState::GAME_OVER;
                isAutoSolveActive = false;
            }

            if(game_grid->CheckWin())
            {
                game_grid->score += (int)(game_grid->curr_time * 2);
                game_grid->Reset();
                PlaySound(drawdeck_sfx);
                round++;

                hasGeneratedMines = false;

                if(game_grid->score > high_score)
                {
                    high_score = game_grid->score;
                    FILE* file = fopen("stats.txt", "w");
                    if(file)
                    {
                        fprintf(file, "%d", high_score);
                        fclose(file);
                    }
                }
            }

            if(IsKeyPressed(KEY_P))
                game_state = GameState::PAUSED;

            if(isAutoSolveActive)
                solver->Resolve(hasLost, GetFrameTime());

            break;

        case GameState::PAUSED:
            if(IsKeyPressed(KEY_P))
                game_state = GameState::PLAYING;
            break;

        case GameState::GAME_OVER:
            if(IsKeyPressed(KEY_R))
            {
                if(game_grid->score > high_score)
                {
                    high_score = game_grid->score;
                    FILE* file = fopen("stats.txt", "w");
                    if(file)
                    {
                        fprintf(file, "%d", high_score);
                        fclose(file);
                    }
                } 

                game_grid->Reset();
                PlaySound(drawdeck_sfx);

                hasGeneratedMines = false;
                hasLost = false;
                game_grid->curr_time = game_grid->total_time;
                game_grid->score = 0;
                game_state = GameState::PLAYING;
                round = 1;
            }

            break;
    }
    
}

void Game::Draw()
{

    float time = GetTime();
    Vector2 resolution { (float)GetScreenWidth(), (float)GetScreenHeight() };

    BeginTextureMode(shader_target);
    ClearBackground(DARKBLUE);

    switch(game_state)
    {
        case GameState::MAIN_MENU :
            DrawTextEx(game_font, "FULL SWEEP", (Vector2){100, 100}, 200, 0, BLUE);
            DrawTextEx(game_font, "[ENTER] Play", (Vector2){ (Constants::WINDOW_WIDTH / 2.f) - 500, (Constants::WINDOW_HEIGHT / 2.f) + 100.f }, 75, 2, RAYWHITE);
            DrawTextEx(game_font, "[ESC] Quit", (Vector2){ (Constants::WINDOW_WIDTH / 2.f) + 250, (Constants::WINDOW_HEIGHT / 2.f) + 100.f }, 75, 2, RAYWHITE);
            break;
            
        case GameState::PLAYING:
            game_grid->Draw();
            DrawTextEx(game_font, (TextFormat("Time Left: %.1f", game_grid->curr_time)), (Vector2) { 10, 10 }, 50, 0, RAYWHITE);
            DrawTextEx(game_font, (TextFormat("Score: %d", game_grid->score)), (Vector2) { 10, 70 }, 50, 0, RAYWHITE);
            DrawTextEx(game_font, (TextFormat("Round: %d", round)), (Vector2) { 10, 140 }, 50, 0, RAYWHITE);
            DrawTextEx(game_font, (TextFormat("High Score: %d", high_score)), (Vector2) { 10, 210 }, 50, 0, RAYWHITE);
            DrawTextEx(game_font, "[P] Pause", (Vector2) { 10, Constants::WINDOW_HEIGHT - 75 }, 50, 0, RAYWHITE);
            break;

        case GameState::PAUSED:
            game_grid->Draw();
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
            DrawText("PAUSED", 300, 250, 50, WHITE);
            DrawText("[P] Resume", 290, 320, 25, GRAY);
            break;

        case GameState::GAME_OVER:
            game_grid->Draw();
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
            DrawText(TextFormat("Final Score: %d", game_grid->score), 290, 360, 25, WHITE);
            DrawText(TextFormat("High Score: %d", high_score), 290, 390, 25, GRAY);
            DrawText("GAME OVER", 250, 250, 50, RED);
            DrawText("[R] Restart", 290, 320, 25, WHITE);

            break;
    }

    EndTextureMode();

    BeginDrawing();
    ClearBackground(DARKBLUE);

    SetShaderValue(crt_effect, resolution_loc, &resolution, SHADER_UNIFORM_VEC2);
    SetShaderValue(crt_effect, time_loc, &time, SHADER_UNIFORM_FLOAT);

    BeginShaderMode(crt_effect);
    DrawTextureRec
        (
            shader_target.texture,
            Rectangle { 0, 0, (float)shader_target.texture.width, (float)-shader_target.texture.height },
            Vector2 { 0, 0 },
            WHITE
        );

    
    EndShaderMode();
    EndDrawing();
        
    
}



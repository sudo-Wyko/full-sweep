#include "grid.h"

Grid::Grid()
{

    for(int i = 0; i < Constants::GRID_ROWS; i++)
        for(int j = 0; j < Constants::GRID_COLUMNS; j++)
        {
            card_grid[i][j] = Card(i, j);
            card_stack.push_back(&card_grid[i][j]);
            
            card_grid[i][j].DrawAnim(card_grid[i][j].deck_pos, card_grid[i][j].deck_pos, 0.5f + 0.5f * (i + Constants::GRID_COLUMNS + j));
            
        }

}

void Grid::Generate(Vector2 mouse_pos)
{

    Card *src = GetCard(mouse_pos);

    if(src == nullptr) return;
    
    // i define a safe zone around the first click to guarantee it is never a mine or
    // is immediatelly surrounded by mines.
    std::vector<Card*> safe_zone;
    safe_zone.reserve(9);
    safe_zone = GetNeighbors(src);
    safe_zone.push_back(src);

    std::vector<std::pair<int , int>> mine_pool;

    for(int i = 0; i < Constants::GRID_ROWS; i++)
        for(int j = 0; j < Constants::GRID_COLUMNS; j++)
        {
            Vector2 grid_pos =
            {
                Constants::GRID_MARGINX + j * (Constants::CARD_WIDTH + Constants::CARD_SPACING),
                Constants::GRID_MARGINY + i * (Constants::CARD_HEIGHT + Constants::CARD_SPACING)
            };
            card_grid[i][j].DrawAnim(card_grid[i][j].deck_pos, grid_pos, 0.5f + 0.5f * (i * Constants::GRID_COLUMNS + j));

            // make sure we only pool cards outside safezone
            auto it = std::find(safe_zone.begin(), safe_zone.end(), &card_grid[i][j]);
            if(it != safe_zone.end())
                continue;

            mine_pool.emplace_back(i, j);
        }

    std::shuffle(mine_pool.begin(), mine_pool.end(), RNG());
    
    // this is standard for 9x9 grids, according to me research.
    
    for(int i = 0; i < tot_mines; i++)
    {
        auto[row, col] = mine_pool[i];
        card_grid[row][col].SetMine(true);
    }
    
    for(Card *card : card_stack)
        UpdateValue(card);

    GenPowCards(safe_zone);
    
    hasBeenGenerated = true;
    
}

void Grid::Reset()
{

    for(int i = 0; i < Constants::GRID_ROWS; i++)
        for(int j = 0; j < Constants::GRID_COLUMNS; j++)
        {
            card_grid[i][j].SetState(Card::CardState::HIDDEN);
            card_grid[i][j].SetMine(false);
            card_grid[i][j].SetValue(0);
            card_grid[i][j].SetPowerType(Card::PowerType::NONE);
            hasBeenGenerated = false;
            tot_revealed = 0;
            
            card_grid[i][j].DrawAnim(card_grid[i][j].grid_pos, card_grid[i][j].deck_pos, 0.5f + 0.5f * (i * Constants::GRID_COLUMNS + j));


        }

}

void Grid::Draw()
{

    Card *hovered_card = nullptr;

    // here i pass hasBeenGenerated because it dictates whether it should
    // draw the shadow grid (the grid has not been generated). super big brain
    for(auto &card : card_stack)
    {
        if(card->isHovered)
            hovered_card = card;
        else
            card->Draw(hasBeenGenerated);
    }

    if(hovered_card)
        hovered_card->Draw(hasBeenGenerated);

    for(auto &animcard : animated_cards)
    {
        if(!animcard.finished)
        {
            animcard.Update(GetFrameTime());
            animcard.Draw(CardAtlas::GetTexture(), CardAtlas::GetCard(animcard.texture_idx));
        }
    }

}

void Grid::Update(Vector2 mouse_pos)
{

    for(auto &card : card_stack)
        card->Update(mouse_pos);

}

void Grid::Reveal(Vector2 mouse_pos, bool &isGameOver)
{

    // i use the standard flood reveal mechanic of minesweeper using bfs
    Card *start = GetCard(mouse_pos);

    if(start == nullptr || start->GetState() == Card::CardState::FLAGGED) return;

    if(start->IsMine())
    {
        start->SetState(Card::CardState::REVEALED);
        isGameOver = true;
        tot_revealed++;
        return;
    }
    
    if(start->GetState() == Card::CardState::REVEALED && start->GetPowerType() != Card::PowerType::NONE)
    {
        TriggerPowCard(start->GetPowerType());
        start->SetPowerType(Card::PowerType::NONE);
    }

    std::queue<Card*> q;
    q.push(start);

    while(!q.empty())
    {
        Card* current = q.front();
        q.pop();

        if(current->GetState() == Card::CardState::REVEALED) continue;

        current->SetState(Card::CardState::REVEALED);
        tot_revealed++;
        
        // if it is near a mine, it stops.
        if(current->GetValue() > 0) continue;

        for(Card *card : GetNeighbors(current))
            if(!card->IsMine() && card->GetState() != Card::CardState::REVEALED)
                q.push(card);
    }

}

void Grid::ToggleFlag(Vector2 mouse_pos)
{

    Card *card = GetCard(mouse_pos);
    if(card->GetState() == Card::CardState::HIDDEN)
    {
        card->SetState(Card::CardState::FLAGGED);
        return;
    }

    else if(card->GetState() == Card::CardState::FLAGGED)
    {
        card->SetState(Card::CardState::HIDDEN);
        return;
    }

}

std::vector<Card*> Grid::GetNeighbors(Card *src)
{

    std::vector<Card*> neighbors;
    neighbors.reserve(8);
    
    for(int ibound = -1; ibound <= 1; ibound++)
        for(int jbound = -1; jbound <= 1; jbound++)
        {
            if(ibound == 0 && jbound == 0)
                continue;

            int i = src->GetRow() + ibound;
            int j = src->GetCol() + jbound;

            if(i >= 0 && i < Constants::GRID_ROWS && j >= 0 && j < Constants::GRID_COLUMNS)
                neighbors.push_back(&card_grid[i][j]);
        }

    return neighbors;

}

Card* Grid::GetCard(Vector2 mouse_pos)
{

    int col = (mouse_pos.x - Constants::GRID_MARGINX) / (Constants::CARD_WIDTH + Constants::CARD_SPACING);
    int row = (mouse_pos.y - Constants::GRID_MARGINY) / (Constants::CARD_HEIGHT + Constants::CARD_SPACING);

    if(row >= 0 && row < Constants::GRID_ROWS && col >= 0 && col < Constants::GRID_COLUMNS)
        return &card_grid[row][col];

    return nullptr;

}

void Grid::UpdateValue(Card *card)
{

    int mine_count = 0;
    std::vector<Card*> neighbors = GetNeighbors(card);

    for(Card* card : neighbors)
    {
        if(card->IsMine())
            mine_count++;
    }

    card->SetValue(mine_count);

}

void Grid::GenPowCards(const std::vector<Card*> &safe_zone)
{

    int tot_powcards = 1;

    std::vector<Card*> candidates;
    candidates.reserve(Constants::GRID_ROWS * Constants::GRID_COLUMNS);

    for(int i = 0; i < Constants::GRID_ROWS; i++)
        for(int j = 0; j < Constants::GRID_COLUMNS; j++)
        {
            Card &card = card_grid[i][j];
            if (std::find(safe_zone.begin(), safe_zone.end(), &card) != safe_zone.end())
                continue;

            if(!card.IsMine() && card.GetValue() == 0)
                candidates.push_back(&card);
        }

    std::shuffle(candidates.begin(),candidates.end(), RNG());
    for(int k = 0; k < tot_powcards && k < (int)candidates.size(); k++)
    {
        Card::PowerType type = static_cast<Card::PowerType>(GetRandomValue(1, 3));
        candidates[k]->SetPowerType(type);
    }

}

void Grid::TriggerPowCard(Card::PowerType powertype)
{

    switch(powertype)
    {
        case Card::PowerType::DOUBLE_SCORE:
            score *= 2;
            break;
        case Card::PowerType::EXTRA_TIME:
            curr_time += 15.f;
            break;
        case Card::PowerType::REVEAL_MINE:
        {
            std::vector<Card*> hidden_mines;

            for(int i = 0; i < Constants::GRID_ROWS; i++)
                for(int j = 0; j < Constants::GRID_COLUMNS; j++)
                {
                    Card &card = card_grid[i][j];
                    if(card.IsMine() && card.GetState() != Card::CardState::FLAGGED && card.GetState() != Card::CardState::REVEALED)
                        hidden_mines.push_back(&card);
                }

            if(hidden_mines.empty()) return;

            int rand_idx = GetRandomValue(0, (int)hidden_mines.size() - 1);
            Card* target = hidden_mines[rand_idx];

            target->SetState(Card::CardState::FLAGGED);
            break;
        }
        case Card::PowerType::NONE:
            break;
            
    }

}

bool Grid::CheckWin()
{

    return tot_revealed == card_stack.size() - tot_mines;

}

std::array<std::array<Card, Constants::GRID_COLUMNS>, Constants::GRID_ROWS> &Grid::GetGrid()
{

    return card_grid;

}





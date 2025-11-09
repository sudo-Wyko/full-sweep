#include "solver.h"
#include <iostream>

Solver::Solver(Grid *grid)
    : grid(grid),
      card_grid(grid->GetGrid()) 
{}

bool Solver::CavemanMethod(bool &isGameOver)
{
    float time_start = GetTime();
    float time_end;
    float time_elapsed;
    for(int i = 0; i < Constants::GRID_ROWS; i++)
        for(int j = 0; j < Constants::GRID_COLUMNS; j++)
        {
            Card &card = card_grid[i][j];

            if(card.GetValue() < 1 || card.GetState() != Card::CardState::REVEALED) continue;

            std::vector<Card*> neighbors;
            std::vector<Card*> valid_neighbors;
            int flagged_neighbors = 0;

            neighbors = grid->GetNeighbors(&card);
            for(auto neighbor : neighbors)
            {
                if(neighbor->GetState() != Card::CardState::REVEALED)
                    valid_neighbors.push_back(neighbor);
                if(neighbor->GetState() == Card::CardState::FLAGGED)
                    flagged_neighbors++;
            }

            if(card.GetValue() == valid_neighbors.size())
            {
                for(auto neighbor : valid_neighbors)
                {
                    if(neighbor->GetState() == Card::CardState::HIDDEN)
                    {
                        neighbor->SetState(Card::CardState::FLAGGED);
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Found a solution in %.8f seconds.\n", time_elapsed);
                        return true;

                    }
                }
            }


            if(card.GetValue() == flagged_neighbors)
            {
                for(auto neighbor : valid_neighbors)
                {
                    if(neighbor->GetState() == Card::CardState::HIDDEN)
                    {
                        Vector2 card_pos =
                        {
                            Constants::GRID_MARGINX + neighbor->GetCol() * (Constants::CARD_WIDTH + Constants::CARD_SPACING),
                            Constants::GRID_MARGINY + neighbor->GetRow() * (Constants::CARD_HEIGHT + Constants::CARD_SPACING)
                        };
                        
                        grid->Reveal(card_pos, isGameOver);
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Found a solution in %.8f seconds.\n", time_elapsed);
                        return true;

                    }
                }
            }
        }
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Thought for %.8f seconds but couldn't find a solution.\n", time_elapsed);
    return false;

}

bool Solver::SubsetInference(bool &isGameOver)
{
    float time_start = GetTime();
    float time_end;
    float time_elapsed;
    for(int i = 0; i < Constants::GRID_ROWS; i++)
        for(int j = 0; j < Constants::GRID_COLUMNS; j++)
        {
            Card &card = card_grid[i][j];

            if(card.GetValue() < 1 || card.GetState() != Card::CardState::REVEALED) continue;

            std::vector<Card*> neighbors = grid->GetNeighbors(&card);
            std::vector<Card*> hidden_neighbors;
            std::vector<Card*> revealed_neighbors;
            int flagged_neighbors = 0;
            int unaccounted_mines = 0;

            for(auto neighbor : neighbors)
            {
                if(neighbor->GetState() == Card::CardState::REVEALED)
                    revealed_neighbors.push_back(neighbor);
                if(neighbor->GetState() == Card::CardState::HIDDEN)
                    hidden_neighbors.push_back(neighbor);
                if(neighbor->GetState() == Card::CardState::FLAGGED)
                    flagged_neighbors++;
            }

            unaccounted_mines = card.GetValue() - flagged_neighbors;

            for(auto other : revealed_neighbors)
            {
                if(other->GetValue() < 1) continue;

                std::vector<Card*> xneighbors = grid->GetNeighbors(other);
                std::vector<Card*> xhidden_neighbors;
                int xflagged_neighbors = 0;
                int xunaccounted_mines = 0;

                for(auto neighbor : xneighbors)
                {
                    if(neighbor->GetState() == Card::CardState::HIDDEN)
                        xhidden_neighbors.push_back(neighbor);
                    if(neighbor->GetState() == Card::CardState::FLAGGED)
                       xflagged_neighbors++;
                }

                xunaccounted_mines = other->GetValue() - xflagged_neighbors;

                bool isSubset = std::all_of(hidden_neighbors.begin(), hidden_neighbors.end(), [&](Card* n)
                {
                    return std::find(xhidden_neighbors.begin(), xhidden_neighbors.end(), n) != xhidden_neighbors.end();
                });

                if(isSubset)
                {
                    int difference = xunaccounted_mines - unaccounted_mines;
                    std::vector<Card*> unique_cards;

                    for(auto neighbor : xhidden_neighbors)
                    {
                        if(std::find(hidden_neighbors.begin(), hidden_neighbors.end(), neighbor) == hidden_neighbors.end() )
                            unique_cards.push_back(neighbor);
                    }

                    if(difference == unique_cards.size())
                        for(auto card : unique_cards)
                        {
                            if(card->GetState() == Card::CardState::HIDDEN)
                            {
                                card->SetState(Card::CardState::FLAGGED);
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Found a solution in %.8f seconds.\n", time_elapsed);
                                return true;

                            }
                        }

                    else if(difference == 0)
                        for(auto card : unique_cards)
                        {
                            Vector2 card_pos =
                            {
                                Constants::GRID_MARGINX + card->GetCol() * (Constants::CARD_WIDTH + Constants::CARD_SPACING),
                                Constants::GRID_MARGINY + card->GetRow() * (Constants::CARD_HEIGHT + Constants::CARD_SPACING)
                            };
                            
                            grid->Reveal(card_pos, isGameOver);
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Found a solution in %.8f seconds.\n", time_elapsed);
                            return true;
                        }
                }

            }

        }
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Thought for %.8f seconds but couldn't find a solution.\n", time_elapsed);
    return false;
    
}

std::vector<Card*> Solver::GetFrontierCards(std::vector<Constraint> &constraints)
{

    std::vector<Card*> frontier;
    std::unordered_set<Card*> fronteir_set; // to prevent duplicates
     
    for(int i = 0; i < Constants::GRID_ROWS; i++)
        for(int j = 0; j < Constants::GRID_COLUMNS; j++)
        {
            Card &card = card_grid[i][j];
            if(card.GetState() != Card::CardState::REVEALED) continue;
            if(card.GetValue() <= 0) continue;

            std::vector<Card*> neighbors = grid->GetNeighbors(&card);
            std::vector<Card*> hidden_neighbors;
            int flagged_count = 0;

            for(auto n : neighbors)
            {
                if(n->GetState() == Card::CardState::HIDDEN)
                {
                    hidden_neighbors.push_back(n);
                    fronteir_set.insert(n);
                } 
                else if(n->GetState() == Card::CardState::FLAGGED)
                    flagged_count++;

            }

            int required_mines = card.GetValue() - flagged_count;
            if(required_mines > 0 && !hidden_neighbors.empty())
                constraints.push_back({hidden_neighbors, required_mines});
        }
    
    for(auto c : fronteir_set)
        frontier.push_back(c);

    return frontier;

}

std::vector<std::vector<bool>> Solver::GenValidConfigs(const std::vector<Card*> &frontier, const std::vector<Constraint> &constraints)
{

    std::vector<std::vector<bool>> valid_configs;
    int n = frontier.size();
    int total_combos = 1 << n; //2^n

    for(int mask = 0; mask < total_combos; mask++)
    {
        bool valid = true;
        for(const auto &constraint : constraints)
        {
            int mine_count = 0;
            for(auto n : constraint.neighbors)
            {
                auto it = std::find(frontier.begin(), frontier.end(), n);
                if(it != frontier.end())
                {
                    int index = std::distance(frontier.begin(), it);
                    if(mask & (1 << index))
                        mine_count++;
                }
            }

            if(mine_count != constraint.mines_required)
            {
                valid = false;
                break;
            }
        }

        if(valid)
        {
            std::vector<bool>config(n, false);
            for(int i = 0; i < n; i++)
                config[i] = (mask & (1 << i));
            valid_configs.push_back(config);
        }
    }

    return valid_configs;

}

std::unordered_map<Card*, float> Solver::ComputeProbabilities(const std::vector<Card*>& frontier, const std::vector<std::vector<bool>>& configs)
{

    std::unordered_map<Card*, float> probabilities;
    if(configs.empty()) return probabilities;

    int n = frontier.size();
    std::vector<int> mine_count(n, 0);

    for(const auto &c : configs)
        for(int i = 0; i < n; i++)
            if(c[i]) 
                mine_count[i]++;

    for(int i = 0; i < n; i++)
        probabilities[frontier[i]] = static_cast<float>(mine_count[i]) / configs.size();

    return probabilities;

}

bool Solver::ConstraintBased(bool &isGameOver)
{
    float time_start = GetTime();
    float time_end;
    float time_elapsed;
    std::vector<Constraint> constraints;
    std::vector<Card*> frontier = GetFrontierCards(constraints);

    if(frontier.empty() || constraints.empty()) return false;

    auto valid_configs = GenValidConfigs(frontier, constraints);
    auto probabilities = ComputeProbabilities(frontier, valid_configs);

    // Act on 100% probabilities
    for(auto &[card, p] : probabilities)
    {
        if(p == 1.f)
        {
            if(card->GetState() == Card::CardState::HIDDEN)
            {
                card->SetState(Card::CardState::FLAGGED);
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Found a solution in %.8f seconds.\n", time_elapsed);
                return true;

            }
        }
        else if(p == 0.f)
        {
            Vector2 card_pos = {
                Constants::GRID_MARGINX + card->GetCol() * (Constants::CARD_WIDTH + Constants::CARD_SPACING),
                Constants::GRID_MARGINY + card->GetRow() * (Constants::CARD_HEIGHT + Constants::CARD_SPACING)
            };
            
            grid->Reveal(card_pos, isGameOver);
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Found a solution in %.8f seconds.\n", time_elapsed);
            return true;
        }
    }
    Card* bestGuessCard = nullptr;
    float minProbability = 1.1f; // Start with a value higher than 1.0

    for (auto &[card, p] : probabilities)
    {
        // Find the hidden card with the lowest probability
        if (card->GetState() == Card::CardState::HIDDEN && p < minProbability)
        {
            minProbability = p;
            bestGuessCard = card;
        }
    }

    // Now, act on the best guess (if we found one)
    if (bestGuessCard != nullptr && minProbability <= 0.25f)
    {
        // We are forced to guess. We reveal the card
        // least likely to be a mine.
        std::cerr << "No certain moves. Guessing safest card (p=" << minProbability << ")\n";
        Vector2 card_pos = {
            Constants::GRID_MARGINX + bestGuessCard->GetCol() * (Constants::CARD_WIDTH + Constants::CARD_SPACING),
            Constants::GRID_MARGINY + bestGuessCard->GetRow() * (Constants::CARD_HEIGHT + Constants::CARD_SPACING)
        };
        grid->Reveal(card_pos, isGameOver);
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Found a solution in %.8f seconds.\n", time_elapsed);
        return true; // We made our one guess for this step.
    }

    // If we're here, all probabilities were 1.0, but all those
    // cards were already flagged. We are truly stuck.
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Thought for %.8f seconds but couldn't find a solution.\n", time_elapsed);
    return false;

}

bool Solver::FinalCheck(bool &isGameOver)
{
    float time_start = GetTime();
    float time_end;
    float time_elapsed;
    int total_flagged = 0;
    constexpr int total_mines = 10;

    for(int i = 0; i < Constants::GRID_ROWS; i++)
        for(int j = 0; j < Constants::GRID_COLUMNS; j++)
            if(card_grid[i][j].GetState() == Card::CardState::FLAGGED) total_flagged++;

    if(total_flagged == total_mines)
    {
        for(int i = 0; i < Constants::GRID_ROWS; i++)
            for(int j = 0; j < Constants::GRID_COLUMNS; j++)
            {
                Card &card = card_grid[i][j];

                if(card.GetState() == Card::CardState::HIDDEN)
                {
                    Vector2 card_pos =
                    {
                        Constants::GRID_MARGINX + card.GetCol() * (Constants::CARD_WIDTH + Constants::CARD_SPACING),
                        Constants::GRID_MARGINY + card.GetRow() * (Constants::CARD_HEIGHT + Constants::CARD_SPACING)
                    };
                    
                    grid->Reveal(card_pos, isGameOver);
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Found a solution in %.8f seconds.\n", time_elapsed);
                    return true;

                } 
            }
    }
    time_end = GetTime();
    time_elapsed = time_end - time_start;
    printf("Thought for %.8f seconds but couldn't find a solution.\n", time_elapsed);
    return false;

}

void Solver::Resolve(bool &isGameOver, float dtime)
{

    if(!grid->hasBeenGenerated)
    {
        Vector2 gridPos =
        {
            Constants::GRID_MARGINX + 1 * (Constants::CARD_WIDTH + Constants::CARD_SPACING),
            Constants::GRID_MARGINY + 1 * (Constants::CARD_HEIGHT + Constants::CARD_SPACING)
        };
        
        grid->Generate(gridPos);
        grid->Reveal(gridPos, isGameOver);
        return;
    }

    solver_timer += dtime;

    if (solver_timer >= solver_delay)
    {
        solver_timer = 0.f; 

        if (CavemanMethod(isGameOver))
        {
            std::cerr << "Move: Caveman\n";
            return;        
        }

        if (SubsetInference(isGameOver))
        {
            std::cerr << "Move: Subset\n";
            return; 
        }

        if (ConstraintBased(isGameOver))
        {
            std::cerr << "Move: Constraint\n";
            return; 
        }

        if (FinalCheck(isGameOver))
        {
            std::cerr << "Move: Final Check\n";
            return;
        }

        std::cerr << "Solver is stuck, no moves found.\n";
    }

}







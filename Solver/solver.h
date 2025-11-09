#pragma once

#include "../Grid/grid.h"
#include <unordered_map>
#include <unordered_set>

struct Constraint
{
    std::vector<Card*> neighbors;
    int mines_required;
};

class Solver
{

public:
    Solver(Grid *grid);
    bool CavemanMethod(bool &isGameOver);
    bool SubsetInference(bool &isGameOver);
    bool ConstraintBased(bool &isGameOver);
    bool FinalCheck(bool &isGameOver);
    std::vector<Card*> GetFrontierCards(std::vector<Constraint> &constraints);
    std::vector<std::vector<bool>> GenValidConfigs(const std::vector<Card*> &frontier, const std::vector<Constraint> &constraints);
    std::unordered_map<Card*, float> ComputeProbabilities(const std::vector<Card*>& frontier, const std::vector<std::vector<bool>>& configs);
    void Resolve(bool &isGameOver, float dtime);

private:
    Grid *grid;
    std::array<std::array<Card, Constants::GRID_COLUMNS>, Constants::GRID_ROWS> &card_grid;

    float solver_timer = 0.f;
    const float solver_delay = 0.1f;

};



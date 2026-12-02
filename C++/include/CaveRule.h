#pragma once

#include <string>

// Правило клеточного автомата для генерации пещер.
//
// Живая клетка выживает, если живых соседей не меньше deathLimit.
// Мёртвая клетка рождается, если живых соседей больше birthLimit.
// Именно такие неравенства заданы в варианте 7.
class CaveRule {
public:
    CaveRule(int birthLimit, int deathLimit, int maxNeighbors);

    int birthLimit() const;
    int deathLimit() const;
    int maxNeighbors() const;

    bool nextState(bool alive, int aliveNeighbors) const;
    std::string describe() const;

private:
    int birthLimit_;
    int deathLimit_;
    int maxNeighbors_;
};

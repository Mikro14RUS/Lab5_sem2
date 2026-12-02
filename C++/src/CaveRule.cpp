#include "CaveRule.h"

#include <stdexcept>

CaveRule::CaveRule(int birthLimit, int deathLimit, int maxNeighbors)
    : birthLimit_(birthLimit),
      deathLimit_(deathLimit),
      maxNeighbors_(maxNeighbors) {
    if (maxNeighbors_ < 0) {
        throw std::invalid_argument("Количество соседей не может быть отрицательным");
    }
    if (birthLimit_ < 0 || birthLimit_ > maxNeighbors_) {
        throw std::invalid_argument(
            "Предел рождения должен быть в диапазоне 0.." +
            std::to_string(maxNeighbors_));
    }
    if (deathLimit_ < 0 || deathLimit_ > maxNeighbors_) {
        throw std::invalid_argument(
            "Предел смерти должен быть в диапазоне 0.." +
            std::to_string(maxNeighbors_));
    }
}

int CaveRule::birthLimit() const {
    return birthLimit_;
}

int CaveRule::deathLimit() const {
    return deathLimit_;
}

int CaveRule::maxNeighbors() const {
    return maxNeighbors_;
}

bool CaveRule::nextState(bool alive, int aliveNeighbors) const {
    if (alive) {
        return aliveNeighbors >= deathLimit_;
    }
    return aliveNeighbors > birthLimit_;
}

std::string CaveRule::describe() const {
    return "рождение при соседях > " + std::to_string(birthLimit_) +
           ", смерть при соседях < " + std::to_string(deathLimit_);
}

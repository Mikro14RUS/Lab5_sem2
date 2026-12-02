#include "Cell.h"

bool AliveCell::isAlive() const {
    return true;
}

char AliveCell::symbol() const {
    return '#';
}

std::unique_ptr<Cell> AliveCell::clone() const {
    return std::make_unique<AliveCell>(*this);
}

bool DeadCell::isAlive() const {
    return false;
}

char DeadCell::symbol() const {
    return '.';
}

std::unique_ptr<Cell> DeadCell::clone() const {
    return std::make_unique<DeadCell>(*this);
}

std::unique_ptr<Cell> CellFactory::create(bool alive) {
    if (alive) {
        return std::make_unique<AliveCell>();
    }
    return std::make_unique<DeadCell>();
}

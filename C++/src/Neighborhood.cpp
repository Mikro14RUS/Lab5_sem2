#include "Neighborhood.h"

#include <stdexcept>

MooreNeighborhood::MooreNeighborhood()
    : offsets_{
          {-1, -1}, {0, -1}, {1, -1},
          {-1,  0},          {1,  0},
          {-1,  1}, {0,  1}, {1,  1}
      } {
}

const std::vector<std::pair<int, int>>& MooreNeighborhood::offsets() const {
    return offsets_;
}

int MooreNeighborhood::maxNeighbors() const {
    return static_cast<int>(offsets_.size());
}

const char* MooreNeighborhood::name() const {
    return "moore";
}

VonNeumannNeighborhood::VonNeumannNeighborhood()
    : offsets_{
          {0, -1},
          {-1, 0}, {1, 0},
          {0,  1}
      } {
}

const std::vector<std::pair<int, int>>& VonNeumannNeighborhood::offsets() const {
    return offsets_;
}

int VonNeumannNeighborhood::maxNeighbors() const {
    return static_cast<int>(offsets_.size());
}

const char* VonNeumannNeighborhood::name() const {
    return "von-neumann";
}

std::unique_ptr<INeighborhood> makeNeighborhood(NeighborhoodMode mode) {
    switch (mode) {
        case NeighborhoodMode::Moore:
            return std::make_unique<MooreNeighborhood>();
        case NeighborhoodMode::VonNeumann:
            return std::make_unique<VonNeumannNeighborhood>();
    }
    throw std::invalid_argument("Неизвестный тип окрестности");
}

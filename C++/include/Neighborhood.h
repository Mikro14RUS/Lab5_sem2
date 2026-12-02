#pragma once

#include <memory>
#include <utility>
#include <vector>

#include "Types.h"

// Strategy: набор смещений, по которым считаются соседи клетки.
class INeighborhood {
public:
    virtual ~INeighborhood() = default;

    virtual const std::vector<std::pair<int, int>>& offsets() const = 0;
    virtual int maxNeighbors() const = 0;
    virtual const char* name() const = 0;
};

class MooreNeighborhood final : public INeighborhood {
public:
    MooreNeighborhood();

    const std::vector<std::pair<int, int>>& offsets() const override;
    int maxNeighbors() const override;
    const char* name() const override;

private:
    std::vector<std::pair<int, int>> offsets_;
};

class VonNeumannNeighborhood final : public INeighborhood {
public:
    VonNeumannNeighborhood();

    const std::vector<std::pair<int, int>>& offsets() const override;
    int maxNeighbors() const override;
    const char* name() const override;

private:
    std::vector<std::pair<int, int>> offsets_;
};

std::unique_ptr<INeighborhood> makeNeighborhood(NeighborhoodMode mode);

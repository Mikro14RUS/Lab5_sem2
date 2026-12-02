#pragma once

#include <iosfwd>
#include <memory>
#include <random>

#include "Cave.h"
#include "Types.h"

// Фабрика пещер: собирает Cave с нужными стратегиями границы
// и окрестности, а также умеет создавать случайную пещеру.
class CaveFactory {
public:
    static std::unique_ptr<Cave> create(int width, int height,
                                        BoundaryMode boundaryMode,
                                        NeighborhoodMode neighborhoodMode);

    static std::unique_ptr<Cave> createRandom(int width, int height,
                                              double chance,
                                              std::mt19937& rng,
                                              BoundaryMode boundaryMode,
                                              NeighborhoodMode neighborhoodMode);

    static std::unique_ptr<Cave> load(std::istream& in,
                                      BoundaryMode boundaryMode,
                                      NeighborhoodMode neighborhoodMode);
};

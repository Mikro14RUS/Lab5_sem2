#include "CaveFactory.h"

std::unique_ptr<Cave> CaveFactory::create(int width, int height,
                                          BoundaryMode boundaryMode,
                                          NeighborhoodMode neighborhoodMode) {
    return std::make_unique<Cave>(width, height, boundaryMode,
                                  neighborhoodMode);
}

std::unique_ptr<Cave> CaveFactory::createRandom(int width, int height,
                                                double chance,
                                                std::mt19937& rng,
                                                BoundaryMode boundaryMode,
                                                NeighborhoodMode neighborhoodMode) {
    auto cave = std::make_unique<Cave>(width, height, boundaryMode,
                                       neighborhoodMode);
    cave->fillRandom(chance, rng);
    return cave;
}

std::unique_ptr<Cave> CaveFactory::load(std::istream& in,
                                        BoundaryMode boundaryMode,
                                        NeighborhoodMode neighborhoodMode) {
    return Cave::fromText(in, boundaryMode, neighborhoodMode);
}

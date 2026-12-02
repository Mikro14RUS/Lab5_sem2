#include "Boundary.h"

#include <stdexcept>

BoundaryStatus DeadBoundary::resolve(int& x, int& y, int width, int height) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        return BoundaryStatus::OutsideDead;
    }
    return BoundaryStatus::Inside;
}

const char* DeadBoundary::name() const {
    return "dead";
}

BoundaryStatus AliveBoundary::resolve(int& x, int& y, int width, int height) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        return BoundaryStatus::OutsideAlive;
    }
    return BoundaryStatus::Inside;
}

const char* AliveBoundary::name() const {
    return "alive";
}

std::unique_ptr<IBoundary> makeBoundary(BoundaryMode mode) {
    switch (mode) {
        case BoundaryMode::Dead:
            return std::make_unique<DeadBoundary>();
        case BoundaryMode::Alive:
            return std::make_unique<AliveBoundary>();
    }
    throw std::invalid_argument("Неизвестный режим границы");
}

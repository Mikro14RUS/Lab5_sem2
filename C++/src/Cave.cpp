#include "Cave.h"

#include <algorithm>
#include <cmath>
#include <sstream>
#include <stdexcept>

Cave::Cave(int width, int height, BoundaryMode boundaryMode,
           NeighborhoodMode neighborhoodMode)
    : width_(width),
      height_(height),
      boundaryMode_(boundaryMode),
      neighborhoodMode_(neighborhoodMode),
      boundary_(makeBoundary(boundaryMode)),
      neighborhood_(makeNeighborhood(neighborhoodMode)) {
    if (width_ <= 0 || height_ <= 0) {
        throw std::invalid_argument("Размеры пещеры должны быть положительными");
    }
    if (width_ > 2000 || height_ > 2000) {
        throw std::invalid_argument(
            "Размеры пещеры не должны превышать 2000x2000");
    }

    const std::size_t count =
        static_cast<std::size_t>(width_) * static_cast<std::size_t>(height_);
    cells_.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        cells_.push_back(CellFactory::create(false));
    }
}

int Cave::width() const {
    return width_;
}

int Cave::height() const {
    return height_;
}

int Cave::size() const {
    return static_cast<int>(cells_.size());
}

BoundaryMode Cave::boundaryMode() const {
    return boundaryMode_;
}

NeighborhoodMode Cave::neighborhoodMode() const {
    return neighborhoodMode_;
}

const IBoundary& Cave::boundary() const {
    return *boundary_;
}

const INeighborhood& Cave::neighborhood() const {
    return *neighborhood_;
}

std::size_t Cave::index(int x, int y) const {
    return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_) +
           static_cast<std::size_t>(x);
}

void Cave::validateCoordinates(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        throw std::out_of_range("Координаты клетки выходят за пределы пещеры");
    }
}

bool Cave::isAlive(int x, int y) const {
    validateCoordinates(x, y);
    return cells_[index(x, y)]->isAlive();
}

void Cave::setAlive(int x, int y, bool alive) {
    validateCoordinates(x, y);
    cells_[index(x, y)] = CellFactory::create(alive);
}

bool Cave::isAliveAt(int x, int y) const {
    int wrappedX = x;
    int wrappedY = y;
    const BoundaryStatus status =
        boundary_->resolve(wrappedX, wrappedY, width_, height_);

    if (status == BoundaryStatus::OutsideAlive) {
        return true;
    }
    if (status == BoundaryStatus::OutsideDead) {
        return false;
    }
    return cells_[index(wrappedX, wrappedY)]->isAlive();
}

int Cave::aliveNeighbors(int x, int y) const {
    int count = 0;
    for (const auto& offset : neighborhood_->offsets()) {
        if (isAliveAt(x + offset.first, y + offset.second)) {
            ++count;
        }
    }
    return count;
}

int Cave::aliveCount() const {
    const int count = static_cast<int>(
        std::count_if(cells_.begin(), cells_.end(),
                      [](const std::unique_ptr<Cell>& cell) {
                          return cell->isAlive();
                      }));
    return count;
}

double Cave::aliveRatio() const {
    if (cells_.empty()) {
        return 0.0;
    }
    return static_cast<double>(aliveCount()) / static_cast<double>(cells_.size());
}

void Cave::fillRandom(double chance, std::mt19937& rng) {
    if (!std::isfinite(chance) || chance < 0.0 || chance > 1.0) {
        throw std::invalid_argument("Шанс рождения должен быть в диапазоне 0..1");
    }

    std::bernoulli_distribution distribution(chance);
    for (auto& cell : cells_) {
        cell = CellFactory::create(distribution(rng));
    }
}

void Cave::clear() {
    for (auto& cell : cells_) {
        cell = CellFactory::create(false);
    }
}

void Cave::step(const CaveRule& rule) {
    std::vector<unsigned char> next(cells_.size(), 0);

    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            const bool alive = cells_[index(x, y)]->isAlive();
            next[index(x, y)] =
                rule.nextState(alive, aliveNeighbors(x, y)) ? 1 : 0;
        }
    }

    for (std::size_t i = 0; i < cells_.size(); ++i) {
        const bool alive = cells_[i]->isAlive();
        const bool nextAlive = next[i] != 0;
        if (alive != nextAlive) {
            cells_[i] = CellFactory::create(nextAlive);
        }
    }
}

std::unique_ptr<Cave> Cave::clone() const {
    auto copy = std::make_unique<Cave>(width_, height_, boundaryMode_,
                                       neighborhoodMode_);
    for (std::size_t i = 0; i < cells_.size(); ++i) {
        copy->cells_[i] = cells_[i]->clone();
    }
    return copy;
}

std::string Cave::toText() const {
    std::ostringstream out;
    out << width_ << ' ' << height_ << '\n';
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            out << (isAlive(x, y) ? '#' : '.');
        }
        out << '\n';
    }
    return out.str();
}

std::unique_ptr<Cave> Cave::fromText(std::istream& in,
                                     BoundaryMode boundaryMode,
                                     NeighborhoodMode neighborhoodMode) {
    std::string line;
    int width = -1;
    int height = -1;
    bool headerFound = false;

    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::istringstream header(line);
        if (!(header >> width >> height)) {
            throw std::runtime_error(
                "Не удалось прочитать размеры пещеры из файла");
        }
        headerFound = true;
        break;
    }

    if (!headerFound) {
        throw std::runtime_error("В файле нет строки с размерами пещеры");
    }
    if (width <= 0 || height <= 0) {
        throw std::runtime_error("Размеры пещеры в файле должны быть положительными");
    }

    auto cave = std::make_unique<Cave>(width, height, boundaryMode,
                                       neighborhoodMode);

    for (int y = 0; y < height; ++y) {
        std::string row;
        if (!(in >> row)) {
            throw std::runtime_error("В файле недостаточно строк для пещеры");
        }
        if (static_cast<int>(row.size()) != width) {
            throw std::runtime_error(
                "Длина строки пещеры не совпадает с заявленной шириной");
        }

        for (int x = 0; x < width; ++x) {
            const char ch = row[static_cast<std::size_t>(x)];
            if (ch == '#' || ch == '1' || ch == '+') {
                cave->setAlive(x, y, true);
            } else if (ch == '.' || ch == '0') {
                cave->setAlive(x, y, false);
            } else {
                throw std::runtime_error(
                    std::string("Недопустимый символ в пещере: '") + ch + "'");
            }
        }
    }

    return cave;
}

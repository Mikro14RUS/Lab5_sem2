#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "Boundary.h"
#include "CaveRule.h"
#include "Cell.h"
#include "Neighborhood.h"
#include "Types.h"

// Пещера — это двумерная сетка клеток.
//
// Клетки хранятся как std::vector<std::unique_ptr<Cell>>, то есть
// как массив указателей на базовый класс. Это даёт полиморфную
// работу с AliveCell и DeadCell, а также позволяет при необходимости
// добавить новые типы клеток без изменения обхода сетки.
class Cave {
public:
    Cave(int width, int height, BoundaryMode boundaryMode,
         NeighborhoodMode neighborhoodMode);

    ~Cave() = default;
    Cave(const Cave&) = delete;
    Cave& operator=(const Cave&) = delete;
    Cave(Cave&&) noexcept = default;
    Cave& operator=(Cave&&) noexcept = default;

    int width() const;
    int height() const;
    int size() const;

    BoundaryMode boundaryMode() const;
    NeighborhoodMode neighborhoodMode() const;
    const IBoundary& boundary() const;
    const INeighborhood& neighborhood() const;

    bool isAlive(int x, int y) const;
    void setAlive(int x, int y, bool alive);
    int aliveNeighbors(int x, int y) const;
    int aliveCount() const;
    double aliveRatio() const;

    // Заполняет поле случайными клетками с вероятностью chance.
    void fillRandom(double chance, std::mt19937& rng);
    void clear();

    // Один шаг клеточного автомата. Новое состояние считается по
    // текущему полю целиком, поэтому порядок обхода клеток не важен.
    void step(const CaveRule& rule);

    // Prototype: глубокая копия пещеры вместе со всеми клетками.
    std::unique_ptr<Cave> clone() const;

    // Текстовый формат: первая строка "width height", далее строки из # и ..
    std::string toText() const;
    static std::unique_ptr<Cave> fromText(std::istream& in,
                                          BoundaryMode boundaryMode,
                                          NeighborhoodMode neighborhoodMode);

private:
    bool isAliveAt(int x, int y) const;
    std::size_t index(int x, int y) const;
    void validateCoordinates(int x, int y) const;

    int width_;
    int height_;
    BoundaryMode boundaryMode_;
    NeighborhoodMode neighborhoodMode_;
    std::unique_ptr<IBoundary> boundary_;
    std::unique_ptr<INeighborhood> neighborhood_;
    std::vector<std::unique_ptr<Cell>> cells_;
};

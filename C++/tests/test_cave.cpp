#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Cave.h"
#include "CaveFactory.h"
#include "CaveRule.h"
#include "Config.h"

namespace {

int failures = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        std::cout << "[OK]   " << name << '\n';
    } else {
        std::cerr << "[FAIL] " << name << '\n';
        ++failures;
    }
}

Cave makeFilledCave(int width, int height, BoundaryMode boundary,
                    NeighborhoodMode neighborhood) {
    Cave cave(width, height, boundary, neighborhood);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            cave.setAlive(x, y, true);
        }
    }
    return cave;
}

void testRule() {
    CaveRule rule(4, 3, 8);
    check(!rule.nextState(true, 2), "живая клетка с 2 соседями умирает");
    check(rule.nextState(true, 3), "живая клетка с 3 соседями выживает");
    check(!rule.nextState(false, 4), "мёртвая клетка с 4 соседями не рождается");
    check(rule.nextState(false, 5), "мёртвая клетка с 5 соседями рождается");

    bool invalidThrown = false;
    try {
        CaveRule invalid(9, 3, 8);
        (void)invalid;
    } catch (const std::invalid_argument&) {
        invalidThrown = true;
    }
    check(invalidThrown, "предел рождения больше числа соседей запрещён");

    bool invalidDeathThrown = false;
    try {
        CaveRule invalid(4, -1, 8);
        (void)invalid;
    } catch (const std::invalid_argument&) {
        invalidDeathThrown = true;
    }
    check(invalidDeathThrown, "отрицательный предел смерти запрещён");
}

void testNeighbors() {
    Cave deadBoundary = makeFilledCave(3, 3, BoundaryMode::Dead,
                                       NeighborhoodMode::Moore);
    check(deadBoundary.aliveNeighbors(1, 1) == 8,
          "у центральной клетки 8 соседей Мура");
    check(deadBoundary.aliveNeighbors(0, 0) == 3,
          "у угла с мёртвой границей 3 соседа Мура");

    Cave aliveBoundary = makeFilledCave(3, 3, BoundaryMode::Alive,
                                        NeighborhoodMode::Moore);
    check(aliveBoundary.aliveNeighbors(0, 0) == 8,
          "у угла с живой границей 8 соседей Мура");

    Cave vonNeumann = makeFilledCave(3, 3, BoundaryMode::Dead,
                                     NeighborhoodMode::VonNeumann);
    check(vonNeumann.aliveNeighbors(1, 1) == 4,
          "у центральной клетки 4 соседа фон Неймана");
    check(vonNeumann.aliveNeighbors(0, 0) == 2,
          "у угла с мёртвой границей 2 соседа фон Неймана");
}

void testStep() {
    Cave cave(3, 3, BoundaryMode::Dead, NeighborhoodMode::Moore);
    cave.setAlive(1, 1, true);

    CaveRule rule(0, 8, 8);
    cave.step(rule);

    check(!cave.isAlive(1, 1), "центральная клетка умерла при deathLimit = 8");
    check(cave.isAlive(0, 0), "диагональная клетка родилась");
    check(cave.isAlive(1, 0), "верхняя клетка родилась");
    check(cave.aliveCount() == 8, "после шага живы ровно 8 клеток");
}

void testClone() {
    Cave cave(2, 2, BoundaryMode::Dead, NeighborhoodMode::Moore);
    cave.setAlive(0, 0, true);

    auto copy = cave.clone();
    check(copy->isAlive(0, 0), "копия сохранила живую клетку");

    cave.setAlive(0, 0, false);
    check(!cave.isAlive(0, 0), "оригинал изменился");
    check(copy->isAlive(0, 0), "копия не зависит от оригинала");
}

void testText() {
    Cave cave(4, 3, BoundaryMode::Dead, NeighborhoodMode::Moore);
    cave.setAlive(0, 0, true);
    cave.setAlive(1, 0, true);
    cave.setAlive(3, 2, true);

    const std::string text = cave.toText();
    std::istringstream input(text);
    auto loaded = Cave::fromText(input, BoundaryMode::Dead,
                                 NeighborhoodMode::Moore);
    check(loaded->toText() == text, "текстовый формат сохраняется и читается");

    std::istringstream withComments(
        "# комментарий\n"
        "# ещё комментарий\n"
        "3 2\n"
        "#..\n"
        ".#.\n");
    auto commented = Cave::fromText(withComments, BoundaryMode::Dead,
                                    NeighborhoodMode::Moore);
    check(commented->isAlive(0, 0), "строка из # читается как клетки");
    check(commented->isAlive(1, 1), "вторая строка прочитана верно");
    check(!commented->isAlive(2, 1), "мёртвая клетка прочитана верно");
}

void testRandomDeterminism() {
    std::mt19937 firstRng(12345);
    std::mt19937 secondRng(12345);

    auto first = CaveFactory::createRandom(20, 20, 0.4, firstRng,
                                           BoundaryMode::Dead,
                                           NeighborhoodMode::Moore);
    auto second = CaveFactory::createRandom(20, 20, 0.4, secondRng,
                                            BoundaryMode::Dead,
                                            NeighborhoodMode::Moore);

    check(first->toText() == second->toText(),
          "одинаковый seed даёт одинаковую пещеру");
    check(first->aliveCount() > 80 && first->aliveCount() < 240,
          "при шансе 0.4 живых клеток примерно 40%");
}

void testModes() {
    check(parseBoundaryMode("dead") == BoundaryMode::Dead,
          "разбор границы dead");
    check(parseBoundaryMode("alive") == BoundaryMode::Alive,
          "разбор границы alive");

    bool wrapRejected = false;
    try {
        (void)parseBoundaryMode("wrap");
    } catch (const std::invalid_argument&) {
        wrapRejected = true;
    }
    check(wrapRejected, "удалённый режим wrap отвергается");

    check(parseNeighborhoodMode("moore") == NeighborhoodMode::Moore,
          "разбор окрестности moore");
    check(parseNeighborhoodMode("von-neumann") == NeighborhoodMode::VonNeumann,
          "разбор окрестности von-neumann");
    check(parseRenderMode("console") == RenderMode::Console,
          "разбор режима console");
}

}  // namespace

int main() {
    std::cout << "Проверка клеточного автомата\n";
    std::cout << "============================\n";

    testRule();
    testNeighbors();
    testStep();
    testClone();
    testText();
    testRandomDeterminism();
    testModes();

    std::cout << "============================\n";
    if (failures == 0) {
        std::cout << "Все проверки пройдены.\n";
        return 0;
    }
    std::cerr << "Провалено проверок: " << failures << '\n';
    return 1;
}

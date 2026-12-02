#pragma once

#include <memory>

// Базовый класс клетки. Все клетки хранятся в Cave как
// std::unique_ptr<Cell>, поэтому работа с ними идёт через
// виртуальные методы (полиморфизм).
class Cell {
public:
    virtual ~Cell() = default;

    virtual bool isAlive() const = 0;
    virtual char symbol() const = 0;

    // Prototype: создаёт независимую копию клетки того же типа.
    virtual std::unique_ptr<Cell> clone() const = 0;
};

class AliveCell final : public Cell {
public:
    bool isAlive() const override;
    char symbol() const override;
    std::unique_ptr<Cell> clone() const override;
};

class DeadCell final : public Cell {
public:
    bool isAlive() const override;
    char symbol() const override;
    std::unique_ptr<Cell> clone() const override;
};

// Простая фабрика клеток: скрывает от остального кода,
// какой конкретно класс нужно создать.
class CellFactory {
public:
    static std::unique_ptr<Cell> create(bool alive);
};

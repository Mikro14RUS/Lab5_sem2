#pragma once

#include <string>

#include "Types.h"

// Информация, которую рендерер показывает вместе с пещерой.
struct RenderInfo {
    int generation = 0;
    int maxGenerations = 0;
    int alive = 0;
    int total = 0;
    bool paused = false;
    bool finished = false;
    std::string rule;
    std::string boundary;
    std::string neighborhood;
    std::string message;
};

class Cave;

// Strategy: интерфейс отображения. Приложение не знает, рисует ли
// пещеру консоль или графическое окно, и работает через этот интерфейс.
class IRenderer {
public:
    virtual ~IRenderer() = default;

    virtual void render(const Cave& cave, const RenderInfo& info) = 0;
    virtual UserCommand pollCommand() = 0;
    virtual void delay(int milliseconds) = 0;
    virtual void setColor(bool enabled) = 0;

    virtual bool isGraphical() const = 0;
    virtual bool isOpen() const = 0;
    virtual void close() = 0;
};

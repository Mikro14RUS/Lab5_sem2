#include "Config.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {

std::string toLowerAscii(const std::string& text) {
    std::string result = text;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return result;
}

}  // namespace

BoundaryMode parseBoundaryMode(const std::string& text) {
    const std::string value = toLowerAscii(text);
    if (value == "dead" || value == "empty" || value == "void") {
        return BoundaryMode::Dead;
    }
    if (value == "alive" || value == "rock" || value == "stone") {
        return BoundaryMode::Alive;
    }
    throw std::invalid_argument("неизвестный режим границы: " + text +
                                " (ожидается dead или alive)");
}

std::string boundaryModeName(BoundaryMode mode) {
    switch (mode) {
        case BoundaryMode::Dead:
            return "снаружи пусто";
        case BoundaryMode::Alive:
            return "снаружи камень";
    }
    return "неизвестно";
}

std::string boundaryModeKey(BoundaryMode mode) {
    switch (mode) {
        case BoundaryMode::Dead:
            return "dead";
        case BoundaryMode::Alive:
            return "alive";
    }
    return "unknown";
}

NeighborhoodMode parseNeighborhoodMode(const std::string& text) {
    const std::string value = toLowerAscii(text);
    if (value == "moore" || value == "mura") {
        return NeighborhoodMode::Moore;
    }
    if (value == "von-neumann" || value == "vonneumann" ||
        value == "neumann" || value == "von") {
        return NeighborhoodMode::VonNeumann;
    }
    throw std::invalid_argument("неизвестный тип окрестности: " + text +
                                " (ожидается moore или von-neumann)");
}

std::string neighborhoodModeName(NeighborhoodMode mode) {
    switch (mode) {
        case NeighborhoodMode::Moore:
            return "Мура (8 соседей)";
        case NeighborhoodMode::VonNeumann:
            return "фон Неймана (4 соседа)";
    }
    return "неизвестно";
}

std::string neighborhoodModeKey(NeighborhoodMode mode) {
    switch (mode) {
        case NeighborhoodMode::Moore:
            return "moore";
        case NeighborhoodMode::VonNeumann:
            return "von-neumann";
    }
    return "unknown";
}

RenderMode parseRenderMode(const std::string& text) {
    const std::string value = toLowerAscii(text);
    if (value == "auto") {
        return RenderMode::Auto;
    }
    if (value == "console" || value == "term" || value == "terminal" ||
        value == "text") {
        return RenderMode::Console;
    }
    if (value == "gui" || value == "sdl" || value == "window" ||
        value == "graphics") {
        return RenderMode::Gui;
    }
    throw std::invalid_argument("неизвестный режим отображения: " + text +
                                " (ожидается auto, console или gui)");
}

std::string renderModeName(RenderMode mode) {
    switch (mode) {
        case RenderMode::Auto:
            return "auto";
        case RenderMode::Console:
            return "console";
        case RenderMode::Gui:
            return "gui";
    }
    return "unknown";
}

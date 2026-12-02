#pragma once

#include <string>

#include "Types.h"

// Параметры, которые передаются конкретному рендереру.
struct RendererConfig {
    bool color = true;
    bool interactive = true;
    int delayMs = 120;
    int caveWidth = 40;
    int caveHeight = 25;
    std::string title = "Пещеры";
};

// Полная конфигурация приложения, полученная из командной строки
// или из интерактивного диалога.
struct AppConfig {
    int width = 40;
    int height = 25;
    int birthLimit = 4;
    int deathLimit = 3;
    double birthChance = 0.45;
    int iterations = 5;
    unsigned int seed = 0;  // 0 означает "взять случайный seed"
    int delayMs = 120;

    BoundaryMode boundary = BoundaryMode::Alive;
    NeighborhoodMode neighborhood = NeighborhoodMode::Moore;
    RenderMode renderMode = RenderMode::Auto;

    bool stepMode = false;
    bool color = true;
    bool interactive = true;

    std::string loadPath;
    std::string savePath = "cave.txt";
    bool saveOnExit = false;
};

BoundaryMode parseBoundaryMode(const std::string& text);
std::string boundaryModeName(BoundaryMode mode);
std::string boundaryModeKey(BoundaryMode mode);

NeighborhoodMode parseNeighborhoodMode(const std::string& text);
std::string neighborhoodModeName(NeighborhoodMode mode);
std::string neighborhoodModeKey(NeighborhoodMode mode);

RenderMode parseRenderMode(const std::string& text);
std::string renderModeName(RenderMode mode);

#pragma once

#include <memory>
#include <random>
#include <string>
#include <vector>

#include "Cave.h"
#include "CaveRule.h"
#include "Config.h"
#include "Renderer.h"
#include "RendererFactory.h"

// Приложение целиком: хранит пещеру, правило, историю шагов и рендерер,
// реализует главный цикл и обработку команд пользователя.
class CaveApp {
public:
    explicit CaveApp(AppConfig config);

    int run();

private:
    RenderInfo makeInfo(int generation, bool paused, bool finished) const;
    void pushHistory();
    bool undo();
    void regenerate();
    void save();

    AppConfig config_;
    int initialIterations_ = 0;
    unsigned int seedUsed_ = 0;
    std::mt19937 rng_;
    std::unique_ptr<Cave> cave_;
    std::unique_ptr<CaveRule> rule_;
    std::unique_ptr<IRendererFactory> rendererFactory_;
    std::unique_ptr<IRenderer> renderer_;
    std::vector<std::unique_ptr<Cave>> history_;
    std::string message_;
};

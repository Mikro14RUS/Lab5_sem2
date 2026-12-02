#include "CaveApp.h"

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "CaveFactory.h"

CaveApp::CaveApp(AppConfig config)
    : config_(std::move(config)), rng_(0) {
    if (config_.width <= 0 || config_.height <= 0) {
        throw std::invalid_argument("Размеры пещеры должны быть положительными");
    }
    if (config_.iterations < 0) {
        throw std::invalid_argument("Количество поколений не может быть отрицательным");
    }

    initialIterations_ = config_.iterations;
    seedUsed_ = config_.seed != 0 ? config_.seed : std::random_device{}();
    rng_.seed(seedUsed_);

    if (!config_.loadPath.empty()) {
        std::ifstream input(config_.loadPath);
        if (!input) {
            throw std::runtime_error("Не удалось открыть файл: " + config_.loadPath);
        }
        cave_ = CaveFactory::load(input, config_.boundary, config_.neighborhood);
        config_.width = cave_->width();
        config_.height = cave_->height();
        message_ = "Загружено: " + config_.loadPath +
                   ", seed=" + std::to_string(seedUsed_);
    } else {
        cave_ = CaveFactory::createRandom(
            config_.width, config_.height, config_.birthChance, rng_,
            config_.boundary, config_.neighborhood);
        message_ = "Пещера " + std::to_string(cave_->width()) + "x" +
                   std::to_string(cave_->height()) +
                   ", seed=" + std::to_string(seedUsed_);
    }

    rule_ = std::make_unique<CaveRule>(
        config_.birthLimit, config_.deathLimit,
        cave_->neighborhood().maxNeighbors());

    RendererConfig rendererConfig;
    rendererConfig.color = config_.color;
    rendererConfig.interactive = config_.interactive;
    rendererConfig.delayMs = config_.delayMs;
    rendererConfig.caveWidth = cave_->width();
    rendererConfig.caveHeight = cave_->height();
    rendererConfig.title = "Пещеры " + std::to_string(cave_->width()) + "x" +
                           std::to_string(cave_->height());
    rendererFactory_ = makeRendererFactory(config_.renderMode, rendererConfig);
    renderer_ = rendererFactory_->create();
}

RenderInfo CaveApp::makeInfo(int generation, bool paused, bool finished) const {
    RenderInfo info;
    info.generation = generation;
    info.maxGenerations = config_.iterations;
    info.alive = cave_->aliveCount();
    info.total = cave_->size();
    info.paused = paused;
    info.finished = finished;
    info.rule = rule_->describe();
    info.boundary = boundaryModeName(config_.boundary);
    info.neighborhood = neighborhoodModeName(config_.neighborhood);
    info.message = message_;
    return info;
}

void CaveApp::pushHistory() {
    constexpr std::size_t kMaxHistory = 200;
    history_.push_back(cave_->clone());
    if (history_.size() > kMaxHistory) {
        history_.erase(history_.begin());
    }
}

bool CaveApp::undo() {
    if (history_.empty()) {
        message_ = "История пуста";
        return false;
    }
    cave_ = std::move(history_.back());
    history_.pop_back();
    message_ = "Последний шаг отменён";
    return true;
}

void CaveApp::regenerate() {
    // Новый seed берётся из текущего состояния ГПСЧ и сразу используется
    // для reseed. Так seed в сообщении и в файле действительно позволяет
    // воспроизвести именно эту пещеру через --seed.
    seedUsed_ = rng_();
    if (seedUsed_ == 0) {
        seedUsed_ = 1;
    }
    rng_.seed(seedUsed_);

    cave_ = CaveFactory::createRandom(
        config_.width, config_.height, config_.birthChance, rng_,
        config_.boundary, config_.neighborhood);
    history_.clear();
    config_.iterations = initialIterations_;
    message_ = "Сгенерирована новая пещера, seed=" +
               std::to_string(seedUsed_);
}

void CaveApp::save() {
    std::ofstream output(config_.savePath);
    if (!output) {
        throw std::runtime_error("Не удалось открыть файл для записи: " +
                                 config_.savePath);
    }

    output << "# Лабораторная работа №5, вариант 7: Пещеры\n";
    output << "# birth=" << config_.birthLimit
           << " death=" << config_.deathLimit
           << " chance=" << config_.birthChance
           << " boundary=" << boundaryModeKey(config_.boundary)
           << " neighborhood=" << neighborhoodModeKey(config_.neighborhood)
           << " seed=" << seedUsed_ << '\n';
    output << cave_->toText();

    if (!output) {
        throw std::runtime_error("Ошибка записи в файл: " + config_.savePath);
    }
    message_ = "Сохранено: " + config_.savePath;
}

int CaveApp::run() {
    bool autoFinished = config_.iterations <= 0;
    bool paused = config_.stepMode || autoFinished;
    int generation = 0;
    bool running = true;

    renderer_->render(*cave_, makeInfo(generation, paused, autoFinished));

    while (running) {
        UserCommand command = UserCommand::None;
        if (paused || renderer_->isGraphical()) {
            command = renderer_->pollCommand();
        }

        bool changed = false;
        bool manualStep = false;

        switch (command) {
            case UserCommand::Quit:
                running = false;
                break;
            case UserCommand::StepOrPause:
                if (paused) {
                    manualStep = true;
                } else {
                    paused = true;
                    changed = true;
                }
                break;
            case UserCommand::TogglePause:
                if (autoFinished && paused) {
                    config_.iterations =
                        generation + std::max(1, initialIterations_);
                    autoFinished = false;
                    paused = false;
                } else {
                    paused = !paused;
                }
                changed = true;
                break;
            case UserCommand::Regenerate:
                regenerate();
                generation = 0;
                autoFinished = config_.iterations <= 0;
                paused = config_.stepMode || autoFinished;
                changed = true;
                break;
            case UserCommand::Undo:
                if (undo()) {
                    generation = std::max(0, generation - 1);
                    autoFinished = generation >= config_.iterations;
                }
                changed = true;
                break;
            case UserCommand::Save:
                try {
                    save();
                } catch (const std::exception& error) {
                    message_ =
                        std::string("Ошибка сохранения: ") + error.what();
                }
                changed = true;
                break;
            case UserCommand::ToggleColor:
                config_.color = !config_.color;
                renderer_->setColor(config_.color);
                message_ = config_.color ? "Палитра: тёплая"
                                         : "Палитра: холодная";
                changed = true;
                break;
            case UserCommand::None:
                break;
        }

        if (!running) {
            break;
        }

        if (manualStep || (!paused && !autoFinished)) {
            pushHistory();
            cave_->step(*rule_);
            ++generation;
            if (generation >= config_.iterations) {
                autoFinished = true;
                if (!manualStep) {
                    paused = true;
                }
            }
            changed = true;
        }

        if (changed || renderer_->isGraphical()) {
            renderer_->render(*cave_,
                              makeInfo(generation, paused, autoFinished));
        }

        if (autoFinished && !config_.interactive &&
            !renderer_->isGraphical()) {
            break;
        }

        renderer_->delay(paused ? 20 : config_.delayMs);
    }

    if (config_.saveOnExit) {
        try {
            save();
        } catch (const std::exception& error) {
            std::cerr << "Ошибка сохранения: " << error.what() << '\n';
        }
    }

    renderer_->close();
    return 0;
}

#include "Cave.h"
#include "ConsoleRenderer.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>

#if defined(_WIN32)
#include <io.h>
#define isatty _isatty
#define STDOUT_FILENO 1
#else
#include <unistd.h>
#endif

namespace {

std::string lowerFirst(const std::string& text) {
    if (text.empty()) {
        return text;
    }
    std::string result = text;
    result[0] = static_cast<char>(
        std::tolower(static_cast<unsigned char>(result[0])));
    return result;
}

}  // namespace

ConsoleRenderer::ConsoleRenderer(const RendererConfig& config)
    : config_(config), tty_(isatty(STDOUT_FILENO) != 0) {
}

void ConsoleRenderer::render(const Cave& cave, const RenderInfo& info) {
    if (!open_) {
        return;
    }

    if (tty_ && config_.interactive) {
        std::cout << "\033[2J\033[H";
    } else {
        std::cout << '\n';
    }

    const double percent =
        info.total > 0 ? 100.0 * static_cast<double>(info.alive) / info.total
                       : 0.0;

    std::cout << "=== Пещеры: клеточный автомат ===\n";
    std::cout << "Поле " << cave.width() << "x" << cave.height()
              << ", поколение " << info.generation;
    if (info.maxGenerations > 0) {
        std::cout << "/" << info.maxGenerations;
    }
    std::cout << '\n';
    std::cout << "Правило: " << info.rule << '\n';
    std::cout << "Окрестность: " << info.neighborhood
              << ", граница: " << info.boundary << '\n';
    std::cout << "Живых клеток: " << info.alive << " из " << info.total
              << " (" << std::fixed << std::setprecision(1) << percent
              << "%)\n";
    std::cout << "Статус: "
              << (info.finished ? "прогон завершён"
                                : (info.paused ? "пауза"
                                               : "автоматический прогон"))
              << '\n';
    if (!info.message.empty()) {
        std::cout << info.message << '\n';
    }
    std::cout << '\n';

    const bool useColor = config_.color && tty_;
    for (int y = 0; y < cave.height(); ++y) {
        for (int x = 0; x < cave.width(); ++x) {
            const bool alive = cave.isAlive(x, y);
            if (useColor) {
                std::cout << (alive ? "\033[38;5;94m#\033[0m"
                                    : "\033[38;5;240m.\033[0m");
            } else {
                std::cout << (alive ? '#' : '.');
            }
        }
        std::cout << '\n';
    }

    if (config_.interactive) {
        std::cout << "\n[Enter] шаг/пауза  [P] пауза  [R] заново  "
                     "[U] отмена  [S] сохранить  [C] цвет  [Q] выход\n";
    }
    std::cout.flush();
}

UserCommand ConsoleRenderer::pollCommand() {
    if (!open_ || !config_.interactive) {
        return UserCommand::None;
    }

    std::cout << "> " << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return UserCommand::Quit;
    }
    if (line.empty()) {
        return UserCommand::StepOrPause;
    }

    const char command = lowerFirst(line)[0];
    switch (command) {
        case ' ':
            return UserCommand::StepOrPause;
        case 'p':
            return UserCommand::TogglePause;
        case 'r':
            return UserCommand::Regenerate;
        case 'u':
            return UserCommand::Undo;
        case 's':
            return UserCommand::Save;
        case 'c':
            return UserCommand::ToggleColor;
        case 'q':
            return UserCommand::Quit;
        default:
            return UserCommand::None;
    }
}

void ConsoleRenderer::delay(int milliseconds) {
    if (milliseconds > 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    }
}

void ConsoleRenderer::setColor(bool enabled) {
    config_.color = enabled;
}

bool ConsoleRenderer::isGraphical() const {
    return false;
}

bool ConsoleRenderer::isOpen() const {
    return open_;
}

void ConsoleRenderer::close() {
    open_ = false;
}

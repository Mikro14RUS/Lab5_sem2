#include "Cave.h"
#include "SdlRenderer.h"

#ifdef CAVE_HAS_SDL2

#include <algorithm>
#include <stdexcept>
#include <string>

#ifdef CAVE_SDL2_MINIMAL
#include "Sdl2Minimal.h"
#else
#include <SDL2/SDL.h>
#endif

namespace {

int keySym(const SDL_Event& event) {
#ifdef CAVE_SDL2_MINIMAL
    return reinterpret_cast<const SDL_KeyboardEvent*>(&event)->keysym.sym;
#else
    return event.key.keysym.sym;
#endif
}

}  // namespace

SdlRenderer::SdlRenderer(const RendererConfig& config)
    : config_(config), color_(config.color) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        throw std::runtime_error(std::string("SDL_Init: ") + SDL_GetError());
    }

    const int maxDimension = std::max(1, std::max(config_.caveWidth,
                                                 config_.caveHeight));
    const int cellSize = std::max(4, std::min(24, 720 / maxDimension));
    int windowWidth = std::max(300, config_.caveWidth * cellSize);
    int windowHeight = std::max(300, config_.caveHeight * cellSize);
    windowWidth = std::min(windowWidth, 1400);
    windowHeight = std::min(windowHeight, 1000);

    window_ = SDL_CreateWindow(config_.title.c_str(), SDL_WINDOWPOS_CENTERED,
                               SDL_WINDOWPOS_CENTERED, windowWidth,
                               windowHeight,
                               SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (window_ == nullptr) {
        const std::string error = SDL_GetError();
        SDL_Quit();
        throw std::runtime_error("SDL_CreateWindow: " + error);
    }
    SDL_SetWindowMinimumSize(window_, 300, 300);

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
    if (renderer_ == nullptr) {
        renderer_ = SDL_CreateRenderer(window_, -1, 0);
    }
    if (renderer_ == nullptr) {
        const std::string error = SDL_GetError();
        SDL_DestroyWindow(window_);
        window_ = nullptr;
        SDL_Quit();
        throw std::runtime_error("SDL_CreateRenderer: " + error);
    }

    open_ = true;
}

SdlRenderer::~SdlRenderer() {
    close();
}

void SdlRenderer::render(const Cave& cave, const RenderInfo& info) {
    if (!open_ || window_ == nullptr || renderer_ == nullptr) {
        return;
    }

    int windowWidth = 0;
    int windowHeight = 0;
    SDL_GetWindowSize(window_, &windowWidth, &windowHeight);
    if (windowWidth <= 0 || windowHeight <= 0) {
        return;
    }

    SDL_SetRenderDrawColor(renderer_, 24, 22, 20, 255);
    SDL_RenderClear(renderer_);

    const int cellWidth = std::max(1, windowWidth / cave.width());
    const int cellHeight = std::max(1, windowHeight / cave.height());
    const int gridWidth = cellWidth * cave.width();
    const int gridHeight = cellHeight * cave.height();
    const int offsetX = (windowWidth - gridWidth) / 2;
    const int offsetY = (windowHeight - gridHeight) / 2;

    if (color_) {
        SDL_SetRenderDrawColor(renderer_, 196, 148, 96, 255);
    } else {
        SDL_SetRenderDrawColor(renderer_, 92, 184, 224, 255);
    }

    for (int y = 0; y < cave.height(); ++y) {
        for (int x = 0; x < cave.width(); ++x) {
            if (!cave.isAlive(x, y)) {
                continue;
            }
            SDL_Rect rect{offsetX + x * cellWidth, offsetY + y * cellHeight,
                          cellWidth, cellHeight};
            if (cellWidth > 2) {
                rect.x += 1;
                rect.w -= 1;
            }
            if (cellHeight > 2) {
                rect.y += 1;
                rect.h -= 1;
            }
            SDL_RenderFillRect(renderer_, &rect);
        }
    }

    SDL_RenderPresent(renderer_);

    std::string title = "Пещеры | " + std::to_string(info.generation) + "/" +
                        std::to_string(info.maxGenerations) + " | живых " +
                        std::to_string(info.alive) + "/" +
                        std::to_string(info.total);
    if (!info.message.empty()) {
        title += " | " + info.message;
    }
    SDL_SetWindowTitle(window_, title.c_str());
}

UserCommand SdlRenderer::pollCommand() {
    if (!open_) {
        return UserCommand::Quit;
    }

    SDL_Event event;
    while (SDL_PollEvent(&event) != 0) {
        if (event.type == SDL_QUIT) {
            return UserCommand::Quit;
        }
        if (event.type == SDL_KEYDOWN) {
            switch (keySym(event)) {
                case SDLK_ESCAPE:
                    return UserCommand::Quit;
                case SDLK_SPACE:
                    return UserCommand::StepOrPause;
                case SDLK_p:
                    return UserCommand::TogglePause;
                case SDLK_r:
                    return UserCommand::Regenerate;
                case SDLK_u:
                    return UserCommand::Undo;
                case SDLK_s:
                    return UserCommand::Save;
                case SDLK_c:
                    return UserCommand::ToggleColor;
                case SDLK_q:
                    return UserCommand::Quit;
                default:
                    break;
            }
        }
    }
    return UserCommand::None;
}

void SdlRenderer::delay(int milliseconds) {
    SDL_Delay(static_cast<Uint32>(std::max(0, milliseconds)));
}

void SdlRenderer::setColor(bool enabled) {
    color_ = enabled;
}

bool SdlRenderer::isGraphical() const {
    return true;
}

bool SdlRenderer::isOpen() const {
    return open_;
}

void SdlRenderer::close() {
    if (renderer_ != nullptr) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }
    if (window_ != nullptr) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
    if (open_) {
        SDL_Quit();
        open_ = false;
    }
}

#endif  // CAVE_HAS_SDL2

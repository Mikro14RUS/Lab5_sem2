#pragma once

#include "Config.h"
#include "Renderer.h"

struct SDL_Window;
struct SDL_Renderer;

// Графический рендерер на SDL2. Создаёт окно не меньше 300x300 пикселей,
// рисует живые клетки прямоугольниками и обрабатывает клавиши.
class SdlRenderer final : public IRenderer {
public:
    explicit SdlRenderer(const RendererConfig& config);
    ~SdlRenderer() override;

    void render(const Cave& cave, const RenderInfo& info) override;
    UserCommand pollCommand() override;
    void delay(int milliseconds) override;
    void setColor(bool enabled) override;

    bool isGraphical() const override;
    bool isOpen() const override;
    void close() override;

private:
    RendererConfig config_;
    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    bool open_ = false;
    bool color_ = true;
};

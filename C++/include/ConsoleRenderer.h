#pragma once

#include "Config.h"
#include "Renderer.h"

// Консольный рендерер. Работает в любом терминале, в том числе по SSH.
// При наличии TTY использует ANSI-очистку экрана и цвета.
class ConsoleRenderer final : public IRenderer {
public:
    explicit ConsoleRenderer(const RendererConfig& config);

    void render(const Cave& cave, const RenderInfo& info) override;
    UserCommand pollCommand() override;
    void delay(int milliseconds) override;
    void setColor(bool enabled) override;

    bool isGraphical() const override;
    bool isOpen() const override;
    void close() override;

private:
    RendererConfig config_;
    bool open_ = true;
    bool tty_ = false;
};

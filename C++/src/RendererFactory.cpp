#include "RendererFactory.h"

#include <cstdlib>
#include <stdexcept>
#include <string>

#include "ConsoleRenderer.h"

#ifdef CAVE_HAS_SDL2
#include "SdlRenderer.h"
#endif

namespace {

#ifdef CAVE_HAS_SDL2
class SdlRendererFactory final : public IRendererFactory {
public:
    explicit SdlRendererFactory(const RendererConfig& config) : config_(config) {
    }

    std::unique_ptr<IRenderer> create() const override {
        return std::make_unique<SdlRenderer>(config_);
    }

private:
    RendererConfig config_;
};
#endif

}  // namespace

ConsoleRendererFactory::ConsoleRendererFactory(const RendererConfig& config)
    : config_(config) {
}

std::unique_ptr<IRenderer> ConsoleRendererFactory::create() const {
    return std::make_unique<ConsoleRenderer>(config_);
}

bool isGuiAvailable() {
#ifdef CAVE_HAS_SDL2
    return true;
#else
    return false;
#endif
}

bool hasGraphicalDisplay() {
    const char* display = std::getenv("DISPLAY");
    const char* wayland = std::getenv("WAYLAND_DISPLAY");
    const bool hasX11 = display != nullptr && display[0] != '\0';
    const bool hasWayland = wayland != nullptr && wayland[0] != '\0';
    return hasX11 || hasWayland;
}

std::unique_ptr<IRendererFactory> makeRendererFactory(
    RenderMode mode, const RendererConfig& config) {
    RenderMode resolved = mode;
    if (resolved == RenderMode::Auto) {
        resolved = (isGuiAvailable() && hasGraphicalDisplay())
                       ? RenderMode::Gui
                       : RenderMode::Console;
    }

    if (resolved == RenderMode::Console) {
        return std::make_unique<ConsoleRendererFactory>(config);
    }

    if (resolved == RenderMode::Gui) {
        if (!hasGraphicalDisplay()) {
            throw std::runtime_error(
                "GUI-режим недоступен: не найден графический дисплей "
                "(DISPLAY или WAYLAND_DISPLAY). Используйте --mode console.");
        }
#ifdef CAVE_HAS_SDL2
        return std::make_unique<SdlRendererFactory>(config);
#else
        throw std::runtime_error(
            "GUI-режим недоступен: программа собрана без SDL2. "
            "Установите libsdl2-dev и пересоберите проект "
            "или запустите с --mode console.");
#endif
    }

    throw std::invalid_argument("Неизвестный режим отображения");
}

#pragma once

#include <memory>

#include "Config.h"
#include "Renderer.h"
#include "Types.h"

// Factory Method: фабрика создаёт конкретный рендерер, а приложение
// работает только с интерфейсом IRenderer.
class IRendererFactory {
public:
    virtual ~IRendererFactory() = default;
    virtual std::unique_ptr<IRenderer> create() const = 0;
};

class ConsoleRendererFactory final : public IRendererFactory {
public:
    explicit ConsoleRendererFactory(const RendererConfig& config);

    std::unique_ptr<IRenderer> create() const override;

private:
    RendererConfig config_;
};

// Создаёт фабрику по режиму. В режиме Auto выбирает GUI, если
// программа собрана с SDL2 и в системе есть графический дисплей.
std::unique_ptr<IRendererFactory> makeRendererFactory(RenderMode mode,
                                                      const RendererConfig& config);

bool isGuiAvailable();
bool hasGraphicalDisplay();

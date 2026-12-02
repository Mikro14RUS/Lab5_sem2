#pragma once

#include <memory>
#include <string>

#include "Types.h"

enum class BoundaryStatus {
    Inside,        // координаты указывают на клетку поля
    OutsideAlive,  // координаты за полем, там считается живая клетка
    OutsideDead    // координаты за полем, там считается мёртвая клетка
};

// Strategy: правило поведения за границей поля.
class IBoundary {
public:
    virtual ~IBoundary() = default;

    // Проверяет координаты. Ссылки оставлены, чтобы стратегия при
    // необходимости могла скорректировать их в будущем.
    virtual BoundaryStatus resolve(int& x, int& y, int width, int height) const = 0;
    virtual const char* name() const = 0;
};

class DeadBoundary final : public IBoundary {
public:
    BoundaryStatus resolve(int& x, int& y, int width, int height) const override;
    const char* name() const override;
};

class AliveBoundary final : public IBoundary {
public:
    BoundaryStatus resolve(int& x, int& y, int width, int height) const override;
    const char* name() const override;
};

std::unique_ptr<IBoundary> makeBoundary(BoundaryMode mode);

CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -O2
CPPFLAGS += -Iinclude
LDLIBS +=

TARGET = cave
SRCS = \
	src/main.cpp \
	src/Config.cpp \
	src/Cell.cpp \
	src/Boundary.cpp \
	src/Neighborhood.cpp \
	src/CaveRule.cpp \
	src/Cave.cpp \
	src/CaveFactory.cpp \
	src/ConsoleRenderer.cpp \
	src/SdlRenderer.cpp \
	src/RendererFactory.cpp \
	src/CaveApp.cpp \
	src/Cli.cpp

OBJS = $(SRCS:.cpp=.o)
DEPS = $(OBJS:.o=.d)

TEST_TARGET = tests/test_cave
TEST_SRCS = \
	tests/test_cave.cpp \
	src/Config.cpp \
	src/Cell.cpp \
	src/Boundary.cpp \
	src/Neighborhood.cpp \
	src/CaveRule.cpp \
	src/Cave.cpp \
	src/CaveFactory.cpp

# --- SDL2 ---------------------------------------------------------------
# 1. Если есть pkg-config и libsdl2-dev — используем их.
# 2. Если есть только заголовки /usr/include/SDL2 — линкуем -lSDL2.
# 3. Если есть только runtime libSDL2-2.0.so.0 — используем минимальный
#    ABI-совместимый заголовок src/Sdl2Minimal.h.
# 4. Если SDL2 нет совсем — собирается только консольная версия.
SDL2_PKG := $(shell pkg-config --exists sdl2 2>/dev/null && echo yes)
ifeq ($(SDL2_PKG),yes)
	CPPFLAGS += -DCAVE_HAS_SDL2 $(shell pkg-config --cflags sdl2)
	LDLIBS += $(shell pkg-config --libs sdl2)
else
	ifneq ($(wildcard /usr/include/SDL2/SDL.h),)
		CPPFLAGS += -DCAVE_HAS_SDL2 -I/usr/include/SDL2
		LDLIBS += -lSDL2
	else
		SDL2_RUNTIME := $(firstword $(wildcard /usr/lib/$(shell $(CXX) -print-multiarch)/libSDL2-2.0.so.0 /usr/lib/x86_64-linux-gnu/libSDL2-2.0.so.0 /lib/x86_64-linux-gnu/libSDL2-2.0.so.0))
		ifeq ($(SDL2_RUNTIME),)
			SDL2_RUNTIME := $(shell ldconfig -p 2>/dev/null | awk '/libSDL2-2\.0\.so\.0/ {print $$NF; exit}')
		endif
		ifneq ($(SDL2_RUNTIME),)
			CPPFLAGS += -DCAVE_HAS_SDL2 -DCAVE_SDL2_MINIMAL
			LDLIBS += $(SDL2_RUNTIME)
		endif
	endif
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) $(LDLIBS) -o $@

%.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(TEST_TARGET): $(TEST_SRCS) $(wildcard include/*.h)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $(TEST_SRCS)

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

info:
	@echo "CXX          = $(CXX)"
	@echo "CXXFLAGS     = $(CXXFLAGS)"
	@echo "CPPFLAGS     = $(CPPFLAGS)"
	@echo "LDLIBS       = $(LDLIBS)"
	@echo "SDL2 pkg-config = $(SDL2_PKG)"
	@echo "SDL2 runtime = $(SDL2_RUNTIME)"

clean:
	rm -f $(TARGET) $(OBJS) $(DEPS) $(TEST_TARGET)

-include $(DEPS)

.PHONY: all run test info clean

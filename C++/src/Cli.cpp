#include "Cli.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

#include "RendererFactory.h"

namespace {

std::string trim(const std::string& text) {
    const std::string whitespace = " \t\r\n";
    const std::size_t begin = text.find_first_not_of(whitespace);
    if (begin == std::string::npos) {
        return "";
    }
    const std::size_t end = text.find_last_not_of(whitespace);
    return text.substr(begin, end - begin + 1);
}

std::string toLowerAscii(const std::string& text) {
    std::string result = text;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char ch) {
                       return static_cast<char>(std::tolower(ch));
                   });
    return result;
}

int parseIntValue(const std::string& text, const std::string& option,
                  int minValue, int maxValue) {
    const std::string value = trim(text);
    try {
        std::size_t position = 0;
        const long parsed = std::stol(value, &position);
        if (position != value.size()) {
            throw std::invalid_argument("");
        }
        if (parsed < minValue || parsed > maxValue) {
            throw std::out_of_range("");
        }
        return static_cast<int>(parsed);
    } catch (...) {
        throw std::invalid_argument(
            "для " + option + " ожидается целое число от " +
            std::to_string(minValue) + " до " + std::to_string(maxValue));
    }
}

unsigned int parseUnsignedValue(const std::string& text,
                                const std::string& option,
                                unsigned int maxValue) {
    const std::string value = trim(text);
    try {
        std::size_t position = 0;
        const unsigned long parsed = std::stoul(value, &position);
        if (position != value.size()) {
            throw std::invalid_argument("");
        }
        if (parsed > maxValue) {
            throw std::out_of_range("");
        }
        return static_cast<unsigned int>(parsed);
    } catch (...) {
        throw std::invalid_argument(
            "для " + option + " ожидается целое число от 0 до " +
            std::to_string(maxValue));
    }
}

double parseChanceValue(const std::string& text, const std::string& option) {
    std::string value = trim(text);
    const bool percent = !value.empty() && value.back() == '%';
    if (percent) {
        value.pop_back();
        value = trim(value);
    }

    try {
        std::size_t position = 0;
        double parsed = std::stod(value, &position);
        if (position != value.size()) {
            throw std::invalid_argument("");
        }
        if (percent) {
            parsed /= 100.0;
        }
        if (!std::isfinite(parsed) || parsed < 0.0 || parsed > 1.0) {
            throw std::out_of_range("");
        }
        return parsed;
    } catch (...) {
        throw std::invalid_argument(
            "для " + option +
            " ожидается число от 0 до 1 или процент (например, 45%)");
    }
}

std::string readLine(const std::string& prompt,
                     const std::string& defaultValue) {
    std::cout << prompt;
    if (!defaultValue.empty()) {
        std::cout << " [" << defaultValue << "]";
    }
    std::cout << ": " << std::flush;

    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Ввод прерван");
    }
    line = trim(line);
    return line.empty() ? defaultValue : line;
}

int readInt(const std::string& prompt, int defaultValue, int minValue,
            int maxValue) {
    while (true) {
        const std::string line =
            readLine(prompt, std::to_string(defaultValue));
        try {
            return parseIntValue(line, "значение", minValue, maxValue);
        } catch (const std::invalid_argument& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

double readChance(const std::string& prompt, double defaultValue) {
    while (true) {
        std::ostringstream defaultText;
        defaultText << defaultValue;
        const std::string line = readLine(prompt, defaultText.str());
        try {
            return parseChanceValue(line, "шанс рождения");
        } catch (const std::invalid_argument& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

RenderMode readRenderMode(const std::string& prompt, RenderMode defaultValue) {
    while (true) {
        const std::string line =
            readLine(prompt, renderModeName(defaultValue));
        try {
            return parseRenderMode(line);
        } catch (const std::invalid_argument& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

BoundaryMode readBoundaryMode(const std::string& prompt,
                              BoundaryMode defaultValue) {
    while (true) {
        const std::string line =
            readLine(prompt, boundaryModeKey(defaultValue));
        try {
            return parseBoundaryMode(line);
        } catch (const std::invalid_argument& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

NeighborhoodMode readNeighborhoodMode(const std::string& prompt,
                                      NeighborhoodMode defaultValue) {
    while (true) {
        const std::string line =
            readLine(prompt, neighborhoodModeKey(defaultValue));
        try {
            return parseNeighborhoodMode(line);
        } catch (const std::invalid_argument& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

bool readYesNo(const std::string& prompt, bool defaultValue) {
    while (true) {
        const std::string line =
            toLowerAscii(readLine(prompt, defaultValue ? "y" : "n"));
        if (line == "y" || line == "yes" || line == "1" || line == "д" ||
            line == "да") {
            return true;
        }
        if (line == "n" || line == "no" || line == "0" || line == "н" ||
            line == "нет") {
            return false;
        }
        std::cout << "Введите y или n.\n";
    }
}

}  // namespace

CliResult parseCommandLine(int argc, char** argv) {
    CliResult result;
    result.config.interactive = false;

    if (argc <= 1) {
        result.runWizard = true;
        result.config.interactive = true;
        return result;
    }

    for (int i = 1; i < argc; ++i) {
        std::string argument = argv[i];
        std::string inlineValue;
        bool hasInlineValue = false;

        const std::size_t equals = argument.find('=');
        if (equals != std::string::npos) {
            inlineValue = argument.substr(equals + 1);
            argument = argument.substr(0, equals);
            hasInlineValue = true;
        }

        auto takeValue = [&](const std::string& option) -> std::string {
            if (hasInlineValue) {
                return inlineValue;
            }
            if (i + 1 >= argc) {
                throw std::invalid_argument("для " + option +
                                            " нужно значение");
            }
            return argv[++i];
        };

        auto rejectValue = [&](const std::string& option) {
            if (hasInlineValue) {
                throw std::invalid_argument("параметр " + option +
                                            " не принимает значение");
            }
        };

        if (argument == "--help" || argument == "-h") {
            result.showHelp = true;
            return result;
        }
        if (argument == "--version") {
            result.showVersion = true;
            return result;
        }
        if (argument == "--width") {
            result.config.width =
                parseIntValue(takeValue(argument), argument, 1, 500);
        } else if (argument == "--height") {
            result.config.height =
                parseIntValue(takeValue(argument), argument, 1, 500);
        } else if (argument == "--birth") {
            result.config.birthLimit =
                parseIntValue(takeValue(argument), argument, 0, 8);
        } else if (argument == "--death") {
            result.config.deathLimit =
                parseIntValue(takeValue(argument), argument, 0, 8);
        } else if (argument == "--chance") {
            result.config.birthChance =
                parseChanceValue(takeValue(argument), argument);
        } else if (argument == "--iterations") {
            result.config.iterations =
                parseIntValue(takeValue(argument), argument, 0, 100000);
        } else if (argument == "--seed") {
            result.config.seed = parseUnsignedValue(
                takeValue(argument), argument,
                std::numeric_limits<unsigned int>::max());
        } else if (argument == "--delay") {
            result.config.delayMs =
                parseIntValue(takeValue(argument), argument, 0, 10000);
        } else if (argument == "--mode") {
            result.config.renderMode =
                parseRenderMode(takeValue(argument));
        } else if (argument == "--boundary") {
            result.config.boundary =
                parseBoundaryMode(takeValue(argument));
        } else if (argument == "--neighborhood") {
            result.config.neighborhood =
                parseNeighborhoodMode(takeValue(argument));
        } else if (argument == "--load") {
            result.config.loadPath = takeValue(argument);
            if (result.config.loadPath.empty()) {
                throw std::invalid_argument("путь для --load не может быть пустым");
            }
        } else if (argument == "--save") {
            result.config.savePath = takeValue(argument);
            if (result.config.savePath.empty()) {
                throw std::invalid_argument("путь для --save не может быть пустым");
            }
            result.config.saveOnExit = true;
        } else if (argument == "--step") {
            rejectValue(argument);
            result.config.stepMode = true;
            result.config.interactive = true;
        } else if (argument == "--interactive") {
            rejectValue(argument);
            result.config.interactive = true;
        } else if (argument == "--no-interactive") {
            rejectValue(argument);
            result.config.interactive = false;
        } else if (argument == "--color") {
            rejectValue(argument);
            result.config.color = true;
        } else if (argument == "--no-color") {
            rejectValue(argument);
            result.config.color = false;
        } else {
            throw std::invalid_argument("неизвестный параметр: " + argument);
        }
    }

    const int maxNeighbors =
        result.config.neighborhood == NeighborhoodMode::Moore ? 8 : 4;
    if (result.config.birthLimit > maxNeighbors) {
        throw std::invalid_argument(
            "предел рождения не может быть больше " +
            std::to_string(maxNeighbors) +
            " для выбранной окрестности");
    }
    if (result.config.deathLimit > maxNeighbors) {
        throw std::invalid_argument(
            "предел смерти не может быть больше " +
            std::to_string(maxNeighbors) +
            " для выбранной окрестности");
    }

    return result;
}

void printHelp(const char* program) {
    std::cout
        << "Лабораторная работа №5, вариант 7: Пещеры\n"
        << "Генерация пещер клеточным автоматом.\n\n"
        << "Использование:\n"
        << "  " << program << " [параметры]\n\n"
        << "Без параметров запускается интерактивный диалог.\n\n"
        << "Параметры:\n"
        << "  --width N              ширина пещеры, 1..500 (по умолчанию 40)\n"
        << "  --height N             высота пещеры, 1..500 (по умолчанию 25)\n"
        << "  --birth N              предел рождения, 0..8 (по умолчанию 4)\n"
        << "  --death N              предел смерти, 0..8 (по умолчанию 3)\n"
        << "  --chance VALUE         шанс рождения клетки: 0..1 или 45%\n"
        << "  --iterations N         количество автоматических поколений\n"
        << "  --seed N               seed генератора случайных чисел\n"
        << "  --delay MS             пауза между поколениями, мс\n"
        << "  --mode MODE            auto, console или gui\n"
        << "  --boundary MODE        dead или alive\n"
        << "  --neighborhood MODE    moore или von-neumann\n"
        << "  --step                 пошаговый режим (Enter/Space)\n"
        << "  --interactive          остаться в консольном меню после прогона\n"
        << "  --no-interactive       не ждать команд (по умолчанию с параметрами)\n"
        << "  --color / --no-color   включить или выключить цвет\n"
        << "  --load FILE            загрузить начальную пещеру из файла\n"
        << "  --save FILE            файл для сохранения (по умолчанию cave.txt)\n"
        << "  -h, --help             показать эту справку\n"
        << "  --version              показать версию\n\n"
        << "Примеры:\n"
        << "  " << program << "\n"
        << "  " << program
        << " --width 40 --height 25 --birth 4 --death 3 --chance 0.45 "
           "--iterations 5 --seed 42 --mode console\n"
        << "  " << program << " --width 50 --height 30 --chance 42% "
           "--iterations 10 --mode gui\n"
        << "  " << program << " --load cave.txt --mode console\n\n"
        << "Управление в GUI: Space — шаг/пауза, P — пауза, R — заново,\n"
        << "U — отмена шага, S — сохранить, C — палитра, Esc/Q — выход.\n";
}

void printVersion() {
    std::cout << "Пещеры, лабораторная работа №5, вариант 7, версия 1.0\n";
}

AppConfig askInteractiveConfig() {
    AppConfig config;

    std::cout << "=== Генератор пещер (клеточный автомат) ===\n";
    std::cout << "Нажмите Enter, чтобы оставить значение по умолчанию.\n\n";

    config.width = readInt("Ширина пещеры", config.width, 1, 500);
    config.height = readInt("Высота пещеры", config.height, 1, 500);
    config.neighborhood = readNeighborhoodMode(
        "Окрестность (moore/von-neumann)", config.neighborhood);

    const int maxNeighbors =
        config.neighborhood == NeighborhoodMode::Moore ? 8 : 4;
    config.birthLimit =
        readInt("Предел рождения (0.." + std::to_string(maxNeighbors) + ")",
                config.birthLimit, 0, maxNeighbors);
    config.deathLimit =
        readInt("Предел смерти (0.." + std::to_string(maxNeighbors) + ")",
                config.deathLimit, 0, maxNeighbors);
    config.birthChance =
        readChance("Шанс рождения клетки (0..1 или проценты)",
                   config.birthChance);
    config.iterations =
        readInt("Количество поколений", config.iterations, 0, 100000);
    config.renderMode =
        readRenderMode("Режим отображения (auto/console/gui)",
                       config.renderMode);
    config.boundary = readBoundaryMode("Граница (dead/alive)",
                                       config.boundary);
    config.stepMode = readYesNo("Пошаговый режим", false);
    config.interactive = true;
    config.seed = 0;

    if (config.renderMode == RenderMode::Gui && !isGuiAvailable()) {
        std::cout << "Внимание: GUI недоступен в этой сборке, будет "
                     "использована консоль.\n";
    } else if (config.renderMode == RenderMode::Gui &&
               !hasGraphicalDisplay()) {
        std::cout << "Внимание: графический дисплей не найден, будет "
                     "использована консоль.\n";
    }

    std::cout << "\nИтог: " << config.width << "x" << config.height
              << ", рождение > " << config.birthLimit
              << ", смерть < " << config.deathLimit
              << ", шанс " << config.birthChance
              << ", поколений " << config.iterations
              << ", режим " << renderModeName(config.renderMode) << ".\n\n";
    return config;
}

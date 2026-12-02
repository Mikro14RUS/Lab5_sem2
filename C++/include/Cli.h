#pragma once

#include "Config.h"

struct CliResult {
    AppConfig config;
    bool showHelp = false;
    bool showVersion = false;
    bool runWizard = false;
};

// Разбирает аргументы командной строки. Бросает std::invalid_argument
// при некорректных значениях.
CliResult parseCommandLine(int argc, char** argv);

void printHelp(const char* program);
void printVersion();

// Интерактивный диалог для запуска без аргументов.
AppConfig askInteractiveConfig();

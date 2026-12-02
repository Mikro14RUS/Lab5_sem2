#include <iostream>
#include <stdexcept>

#include "CaveApp.h"
#include "Cli.h"

#if defined(_WIN32)
#include <io.h>
#define isatty _isatty
#define STDIN_FILENO 0
#else
#include <unistd.h>
#endif

int main(int argc, char** argv) {
    try {
        CliResult cli = parseCommandLine(argc, argv);

        if (cli.showHelp) {
            printHelp(argv[0]);
            return 0;
        }
        if (cli.showVersion) {
            printVersion();
            return 0;
        }

        AppConfig config = cli.config;
        if (cli.runWizard) {
            if (isatty(STDIN_FILENO) == 0) {
                printHelp(argv[0]);
                return 0;
            }
            config = askInteractiveConfig();
        }

        CaveApp app(config);
        return app.run();
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}

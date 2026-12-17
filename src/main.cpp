#include "app/App.h"

#include <SDL3/SDL_main.h> // provides the platform entry point (WinMain on Windows)

int main(int argc, char** argv)
{
    AppOptions options;
    if (!parseCommandLine(argc, argv, options))
        return 1;

    App app;
    int code = 1;
    if (app.init(options))
        code = app.run();
    app.shutdown();
    return code;
}

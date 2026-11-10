#include <Windows.h>
#include"Game.hyd"
#ifdef fabu
int WINAPI wWinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    PWSTR pCmdLine,
    int nCmdShow
)
{

    Game* game = new Game();
    game->GameLoop();
    delete game;
}
#else
int main()
{

    Game* game = new Game();
    game->GameLoop();
    delete game;
}
#endif
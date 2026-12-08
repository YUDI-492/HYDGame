#include <Windows.h>
#include"Game.hyd"
#include"HYD-formmat/Text_to_bin.hyd"
//#define fabu

#ifdef fabu
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")

int WINAPI wWinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    PWSTR pCmdLine,
    int nCmdShow
)
{
    Game game;
    game.GameLoop();
    return 0;
}
#else
#pragma comment(linker, "/SUBSYSTEM:CONSOLE")

int main()
{
    Game game;
    converter::write("src/HYD-formmat/example2.hyd", "src/HYD-formmat/example3.hyd");
    game.GameLoop();
    return 0;
}
#endif

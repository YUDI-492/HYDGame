#include"Game.hyd"
#include<stdio.h>
Game::Game() {
	m_window = new window();
	is_running = true;
}

Game::~Game()
{
	
}

void Game::GameLoop() {
	while (is_running) {
        MSG msg{};

        while (is_running)
        {
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
            {
                if (msg.message == WM_QUIT)
                {
                    is_running = false;
                    break;
                }

                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }

			if (Input::CurrentmouseX != Input::tempmouseX || Input::CurrentmouseY != Input::tempmouseY) {
				printf("Mouse moved to: %d, %d\n", Input::CurrentmouseX, Input::CurrentmouseY);
                printf("Mouse delta: %d, %d\n", Input::GetMouseDeltaX(), Input::GetMouseDeltaY());
			}

            if (!is_running)
                break;
            Input::Update();
        }
	}
}
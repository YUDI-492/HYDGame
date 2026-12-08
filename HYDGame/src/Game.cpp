#include"Game.hyd"
#include "Render/D3D.hyd"
#include "Time/Time.hyd"
#include <cwchar>
Game::Game() {
	Time::Init();
	m_window = new window();
	D3D::Init();
	is_running = true;
}

Game::~Game()
{
	delete m_window;
}

void Game::GameLoop() {
	const HWND hwnd = m_window->GetNativewindow();
	while  (is_running)
	{
		Time::Update();
		Input::Update();
		pollevents();
		if (Input::IsKeyPressed(VK_ESCAPE))
			is_running = false;
		if (!is_running)
			break;
	}
}

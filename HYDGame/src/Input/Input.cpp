#include"./Input.hyd"
Array<bool, 256> Input::Curentkeys{};
Array<bool, 256> Input::tempkeys{};

Array<bool, 3> Input::CurentmouseButtons{};
Array<bool, 3> Input::tempmouseButtons{};

int Input::CurrentmouseX = 0;
int Input::CurrentmouseY = 0;

int Input::tempmouseX = 0;
int Input::tempmouseY = 0;

int Input::GetMouseDeltaX() {
	return Input::CurrentmouseX - Input::tempmouseX;
}

int Input::GetMouseDeltaY() {
	return Input::CurrentmouseY - Input::tempmouseY;
}

bool Input::IsKeyPressed(int keycode) {
	return Input::Curentkeys[keycode] && !Input::tempkeys[keycode];
}
bool Input::IsKeyReleased(int keycode) {
	return !Input::Curentkeys[keycode] && Input::tempkeys[keycode];
}
bool Input::IsKeyDown(int keycode) {
	return Input::Curentkeys[keycode];
}
bool Input::IsMouseButtonPressed(int button) {
	return Input::CurentmouseButtons[button] && !Input::tempmouseButtons[button];
}
bool Input::IsMouseButtonReleased(int button) {
	return !Input::CurentmouseButtons[button] && Input::tempmouseButtons[button];
}
bool Input::IsMouseButtonDown(int button) {
	return Input::CurentmouseButtons[button];
}



void Input::Update() {
	for (int i = 0; i < 256; i++) {
		Input::tempkeys[i] = Input::Curentkeys[i];
	}
	for (size_t i = 0; i < 3; i++)
	{
		Input::tempmouseButtons[i] = Input::CurentmouseButtons[i];
	}
	Input::tempmouseX = Input::CurrentmouseX;
	Input::tempmouseY = Input::CurrentmouseY;
}

void ResetInput() {
	for (int i = 0; i < 256; i++) {
		Input::Curentkeys[i] = false;
		Input::tempkeys[i] = false;
	}
	for (size_t i = 0; i < 3; i++)
	{
		Input::CurentmouseButtons[i] = false;
		Input::tempmouseButtons[i] = false;
	}
	Input::CurrentmouseX = 0;
	Input::CurrentmouseY = 0;
	Input::tempmouseX = 0;
	Input::tempmouseY = 0;
}
#include"window.hyd"

window* window::instance = nullptr;
int window::width = 1920;
int window::height = 800;


window::window() {
	instance = this;
	WNDCLASSW wc = {};
	wc.lpfnWndProc = EventFunc;
	const HINSTANCE hInstance = GetModuleHandleW(nullptr);
	wc.hInstance = hInstance;
	wc.lpszClassName = L"HYDWindow";
	wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
	RegisterClassW(&wc);



	hwnd = CreateWindowExW(0, L"HYDWindow", L"HYDGame", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, width, height, nullptr, nullptr, hInstance, nullptr);
	ShowWindow(hwnd, SW_SHOW);
}

window::~window() {
	if (hwnd)
		DestroyWindow(hwnd);
	instance = nullptr;
}



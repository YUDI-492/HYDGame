#include"window.hyd"

int window::width = 1920;
int window::height = 800;


window::window() {
	WNDCLASSW wc = {};
	wc.lpfnWndProc = EventFunc;
	wc.hInstance = GetModuleHandleW(nullptr);
	wc.lpszClassName = L"HYDWindow";

	RegisterClassW(&wc);



	hwnd = CreateWindowEx(0, L"HYDWindow", L"HYDGame", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, width, height, NULL, NULL, NULL, NULL);
	ShowWindow(hwnd, SW_SHOW);
}

window::~window() {
	DestroyWindow(hwnd);
}



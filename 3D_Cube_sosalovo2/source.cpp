#include "Windows.h"
#include "cmath"


#define PI 3.14
#define RAD PI / 360

//стурктура где храняться данные о windows окне
struct
{
	//дескрипторы, контейнеры и буфферы для windows
	RECT rc;
	HINSTANCE hIns;
	HWND hWnd;
	HDC dev_cont, contx;
	MSG msg;
	BOOL gbool = true;

	//определяет размер экрана в вашей сиситеме
	int width = GetSystemMetrics(SM_CXSCREEN), height = GetSystemMetrics(SM_CYSCREEN);
} window;

struct
{
	float angleX, angleY, angleZ;
}Transform;

//обработка потока сообщений
static LRESULT CALLBACK WindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_CLOSE:
		PostQuitMessage(0);
		break;
	default:
		return DefWindowProc(hWnd, msg, wParam, lParam);
	}
};

//создания windows окна
void InitWindow()
{
	//имя класса окна
	const char* NameClass = "Window";

	//размер окна
	window.rc = { 0,0,window.width,window.height
	};

	//учет размера
	AdjustWindowRect(&window.rc, WS_CAPTION | WS_MINIMIZEBOX | WS_SYSMENU, FALSE);

	//дескриптор класса окна
	WNDCLASSEX wc = { 0 };
	wc.cbSize = sizeof(wc);
	wc.lpszClassName = NameClass;
	wc.hInstance = window.hIns;
	wc.lpfnWndProc = &WindowProc;

	//регистрация класса окна
	auto NameClassId = RegisterClassEx(&wc);

	//деструктор окна
	window.hWnd = CreateWindowEx(
		NULL,
		MAKEINTATOM(NameClassId),
		"practicum5",
		WS_CAPTION | WS_MINIMIZEBOX | WS_SYSMENU,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		window.rc.right - window.rc.left,
		window.rc.bottom - window.rc.top,
		NULL,
		NULL,
		window.hIns,
		NULL
	);

	//показ окна
	ShowWindow(window.hWnd, SW_SHOW);
}

//отрисовка изображений .bmp
void ShowBitmap(HDC hDC, int x, int y, int x1, int y1, HBITMAP hBitmapBall)
{
	HBITMAP hbm, hOldbm;
	HDC hMemDC;
	BITMAP bm;

	hMemDC = CreateCompatibleDC(hDC);
	hOldbm = (HBITMAP)SelectObject(hMemDC, hBitmapBall);

	if (hOldbm)
	{
		GetObject(hBitmapBall, sizeof(BITMAP), (LPSTR)&bm);
		StretchBlt(hDC, x, y, x1, y1, hMemDC, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);
		SelectObject(hMemDC, hOldbm);
	}

	DeleteDC(hMemDC);
}

float vertex[4][2] =
{
	{-0.5, 0.5},
	{0.5, 0.5},
	{0.5, -0.5},
	{-0.5, -0.5}
};
int indexes[4][2] = {
	{0,1},
	{1,2},
	{2,3},
	{3,0}
};

void Norma(int size)
{
	for (int i = 0; i < 4; i++) {
		vertex[i][0] = vertex[i][0] * size + window.width/2,
		vertex[i][1] = vertex[i][1] * size + window.height/2;
	}
}

void DrawLine(float x0, float y0, float x, float y) {
	float E, NE, f, dx, dy, dirx, diry, count;
	bool bx = false, by = false;
	if (x0 > x) {
		int temp;
		temp = x0;
		x0 = x;
		x = temp;
	}
	if (y0 > y) {
		int junk;
		junk = y0;
		y0 = y;
		y = junk;
	}
	dx = x - x0;
	dy = y - y0;
	if (dx < 0) {
		dirx = -1;
		dx *= dirx;
	}
	else {
		dirx = 1;
	}
	if (dy < 0) {
		diry = -1;
		dy *= diry;
	}
	else {
		diry = 1;
	}
	E = 2 * dy;
	NE = 2 * dy - 2 * dx;
	while (true) {
	f = (dy * x0 - dx * y0) - (x * dy - y * dx);
		if (bx == false) {
			x0 += dirx;
		}
		if (f > 0) {
			y0 += diry;
			f += NE;
		}
		else {
			f += E;
		}
		if (x0 >= x) {
			bx = true;
		}
		if (x0 == 1157)
		{
			int fff = 1;
		}
		if (y0 >= y) {
			by = true;
		}
		SetPixel(window.dev_cont, x0, y0, RGB(255, 255, 0));
		if (bx == true && by == true) {
			break;
		}
	}
}

void Spin(int angleX, int angleY)
{
	Transform.angleX = angleX * RAD;
	Transform.angleY = angleY * RAD;
	

	for (int i = 0; i < sizeof(vertex) / sizeof(vertex[0]); i++)
	{
		float x = vertex[i][0];
		float y = vertex[i][1];
		
		//X
		vertex[i][0] = x * cos(Transform.angleX) + y * -sin(Transform.angleX);
		vertex[i][1] = x * sin(Transform.angleX) + y * cos(Transform.angleX);

		x = vertex[i][0];
		y = vertex[i][1];
		//Y
		/*vertex[i][0] = x * cos(Transform.angleY) + y * sin(Transform.angleY);
		vertex[i][2] = x * -sin(Transform.angleY) + y * cos(Transform.angleY);

		x = vertex[i][0];
		y = vertex[i][1];*/
	
	}
}

//загрузка модулей приложения
void InitApp()
{
	//создание и иниализация контекста устройсва и девайс устройства
	window.dev_cont = GetDC(window.hWnd);
	window.contx = CreateCompatibleDC(window.dev_cont);
	SelectObject(window.contx, CreateCompatibleBitmap(window.dev_cont, window.width, window.height));
	Spin(3, 0);

	Norma(500);

}

//обновление приложения
void UpdateApp()
{
	

	for (int i = 0; i < 4; i++) {
		DrawLine(
			vertex[indexes[i][0]] [0], 
			vertex[indexes[i][0]] [1], 

			vertex[indexes[i][1]] [0], 
			vertex[indexes[i][1]] [1]);
	}

	/*f = 2;
	DrawLine(
		vertex[indexes[f][0]][0],
		vertex[indexes[f][0]][1],

		vertex[indexes[f][1]][0],
		vertex[indexes[f][1]][1]);*/



	if (0 == 0)
		int x = 1;
	else
		int y = 2;

	/*DrawLine(200, 100, 200, 200);*/

}

//обработка команд устройств ввода
void UpdateKeyCode()
{
	//выход из приложения на ESC
	if (GetAsyncKeyState(VK_ESCAPE))
	{
		window.msg.message = WM_QUIT;
	}
}

//обновление изображений
void UpdateImage()
{
	BitBlt(window.dev_cont, 0, 0, window.width, window.height, window.contx, 0, 0, SRCCOPY);
	//отрисовка заднего фона
	ShowBitmap(window.contx, 0, 0, window.width, window.height, (HBITMAP)LoadImageA(NULL, "back.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE));
}

//вход в программу
int CALLBACK WinMain(
	HINSTANCE hInstance,
	HINSTANCE hPrevInstance,
	LPSTR lpCmdLine,
	int nShowCmd)
{
	InitWindow();
	InitApp();

	//основной цикл обновления приложения
	while (window.gbool)
	{
		//обработка соощений для окна
		while (PeekMessage(&window.msg, NULL, 0, 0, PM_REMOVE))
		{
			UpdateKeyCode();

			//отбработка сообщений
			if (window.msg.message == WM_QUIT)
			{
				window.gbool = false;
				break;
			}
			TranslateMessage(&window.msg);
			DispatchMessage(&window.msg);
		}

		UpdateImage();
		UpdateApp();

		//задержка обновления
		Sleep(16);
	}
	return 0;
}
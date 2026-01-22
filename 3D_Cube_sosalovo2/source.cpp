#include "Windows.h"
#include <cmath>
#include <vector>

#define PI 3.14159265358979323846
#define RAD PI / 180.0f  // Более точное преобразование в радианы

struct
{
    RECT rc;
    HINSTANCE hIns;
    HWND hWnd;
    HDC dev_cont, contx;
    MSG msg;
    BOOL gbool = true;
    int width = GetSystemMetrics(SM_CXSCREEN), height = GetSystemMetrics(SM_CYSCREEN);
} window;

// Структура для хранения вершин
struct Point2D {
    float x, y;
};

// Исходные вершины квадрата (центр в начале координат)
std::vector<Point2D> originalVertices = {
    {-0.5f, 0.5f},
    {0.5f, 0.5f},
    {0.5f, -0.5f},
    {-0.5f, -0.5f}
};

std::vector<Point2D> transformedVertices(4);
float currentAngle = 0.0f;

// Окно обработки сообщений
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
    return 0;
};

// Создание окна (ваш код без изменений)
void InitWindow()
{
    const char* NameClass = "Window";
    window.rc = { 0,0,window.width,window.height };
    AdjustWindowRect(&window.rc, WS_CAPTION | WS_MINIMIZEBOX | WS_SYSMENU, FALSE);
    
    WNDCLASSEX wc = { 0 };
    wc.cbSize = sizeof(wc);
    wc.lpszClassName = NameClass;
    wc.hInstance = window.hIns;
    wc.lpfnWndProc = &WindowProc;
    
    auto NameClassId = RegisterClassEx(&wc);
    
    window.hWnd = CreateWindowEx(
        NULL,
        MAKEINTATOM(NameClassId),
        "Rotating Square",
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
    
    ShowWindow(window.hWnd, SW_SHOW);
}

// Улучшенный алгоритм Брезенхема для рисования линии
void DrawLine(int x0, int y0, int x1, int y1)
{
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;
    
    while (true)
    {
        SetPixel(window.dev_cont, x0, y0, RGB(255, 255, 0));
        
        if (x0 == x1 && y0 == y1) break;
        
        int e2 = 2 * err;
        if (e2 > -dy)
        {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}

// Вращение точки вокруг начала координат
Point2D RotatePoint(const Point2D& point, float angle)
{
    Point2D result;
    float cosA = cos(angle);
    float sinA = sin(angle);
    
    result.x = point.x * cosA - point.y * sinA;
    result.y = point.x * sinA + point.y * cosA;
    
    return result;
}

// Преобразование в экранные координаты
void TransformVertices(int size)
{
    for (int i = 0; i < 4; i++)
    {
        // Вращаем точку
        Point2D rotated = RotatePoint(originalVertices[i], currentAngle);
        
        // Масштабируем и перемещаем в центр экрана
        transformedVertices[i].x = rotated.x * size + window.width / 2;
        transformedVertices[i].y = rotated.y * size + window.height / 2;
    }
}

// Инициализация приложения
void InitApp()
{
    window.dev_cont = GetDC(window.hWnd);
    window.contx = CreateCompatibleDC(window.dev_cont);
    SelectObject(window.contx, CreateCompatibleBitmap(window.dev_cont, window.width, window.height));
    
    // Устанавливаем начальный угол
    currentAngle = 0.0f;
}

// Обновление приложения
void UpdateApp()
{
    // Очищаем экран
    RECT rect = { 0, 0, window.width, window.height };
    FillRect(window.dev_cont, &rect, (HBRUSH)GetStockObject(BLACK_BRUSH));
    
    // Обновляем угол вращения
    currentAngle += 0.02f;  // Скорость вращения
    
    // Преобразуем вершины
    TransformVertices(300);  // Размер квадрата
    
    // Рисуем квадрат
    for (int i = 0; i < 4; i++)
    {
        int next = (i + 1) % 4;
        DrawLine(
            (int)transformedVertices[i].x,
            (int)transformedVertices[i].y,
            (int)transformedVertices[next].x,
            (int)transformedVertices[next].y
        );
    }
}

// Основная функция
int CALLBACK WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nShowCmd)
{
    window.hIns = hInstance;
    InitWindow();
    InitApp();
    
    // Основной цикл
    while (window.gbool)
    {
        while (PeekMessage(&window.msg, NULL, 0, 0, PM_REMOVE))
        {
            if (window.msg.message == WM_QUIT)
            {
                window.gbool = false;
                break;
            }
            
            // Выход по ESC
            if (GetAsyncKeyState(VK_ESCAPE))
            {
                PostQuitMessage(0);
            }
            
            TranslateMessage(&window.msg);
            DispatchMessage(&window.msg);
        }
        
        UpdateApp();
        Sleep(16);  // ~60 FPS
    }
    
    return 0;
}
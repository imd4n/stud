#include <windows.h> // инструменты Windows: HWND, HDC, Ellipse, BitBlt, RGB...
#include <cmath> // математика C++: sin() для покачивания рыбки
#include <cstdlib> // rand() и srand() — генератор случайных чисел
#include "point.h" // объявления Location, Point + extern HDC hdc
#include "ifish.h" // интерфейс/базовый класс рыбок
#include "fish.h" // объявления класса Fish
#include "algae.h" // объявления класса AbstractAlgae
#include "regularalgae.h" // объявления класса RegularAlgae
#include "beautifulfish.h" // объявления класса BeautifulFish
#include "goldenfish.h"
#include "fish_with_dif_fin.h" // объявления класса FishWithDifFin
#include "fish_with_dif_tail.h" // объявления класса FishWithDifTail
#include "fish_without_fins.h" // объявления класса FishWithoutFins
#include "widealgae.h"
#include "floweralgae.h"
#include "bubblealgae.h" // объявления класса BubbleAlgae

static HWND g_hwnd = NULL; // ссылка на НАШЕ окно (нужна для GetDC)
// Позиция рыбки (глобальная, чтобы WndProc мог её менять)
static int g_fishX = 120; // начальный X
static int g_fishY = 0; // установим в main после получения sh
static int g_sw = 0; // ширина экрана
static int g_sh = 0; // высота экрана

static Fish* g_fish = NULL; // указатель на рыбку (для доступа из WndProc)

// Переменные для эволюции
static int g_fishType = 0; // Текущий тип (0..5)
static int g_plainAlgaeEaten = 0;

// WndProc — обработчик сообщений окна
// Windows вызывает эту функцию каждый раз, когда окну приходит сообщение
static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_KEYDOWN) // если нажата клавиша
    {
        if (wParam == VK_ESCAPE) // выход по нажатию Esc
        {
            PostQuitMessage(0);
            return 0;
        }

        int step = 10; // на сколько пикселей сдвинуть за одно нажатие
        if (wParam == VK_LEFT)  g_fishX -= step; // стрелка влево
        if (wParam == VK_RIGHT) g_fishX += step; // стрелка вправо
        if (wParam == VK_UP)    g_fishY -= step; // стрелка вверх
        if (wParam == VK_DOWN)  g_fishY += step; // стрелка вниз

        if (g_fish) // если рыбка уже создана
        {
            int hw = g_fish->GetBodyLength() / 2; // половина длины
            int hh = g_fish->GetBodyHeight() / 2; // половина высоты

            int left   = hw + hh;      // тело + хвост (влево)
            int right  = hw;           // тело (вправо)
            int top    = hh + hh / 2;  // тело + верхний плавник
            int bottom = hh + hh / 3;  // тело + нижний плавник

            if (g_fishX - left < 0)       g_fishX = left;
            if (g_fishX + right > g_sw)   g_fishX = g_sw - right;
            if (g_fishY - top < 0)        g_fishY = top;
            if (g_fishY + bottom > g_sh)  g_fishY = g_sh - bottom;
        } // конец if (g_fish)
    } // конец if (WM_KEYDOWN)

    if (msg == WM_DESTROY) // если окно уничтожается (Alt+F4)
    {
        PostQuitMessage(0);
        return 0;
    } // конец if (WM_DESTROY)
    return DefWindowProc(hwnd, msg, wParam, lParam);
} // конец WndProc

const int BUBBLE_COUNT = 90;

static int g_bubbleX[BUBBLE_COUNT];
static int g_bubbleY[BUBBLE_COUNT];
static int g_bubbleR[BUBBLE_COUNT];

// PaintWaterBackground — рисует фон моря и пузырьки
static void PaintWaterBackground(HDC dc, int w, int h)
{
    // ОДНОТОННАЯ ЗАЛИВКА ЦВЕТОМ МОРЯ
    RECT r = { 0, 0, w, h }; // прямоугольник во весь экран
    HBRUSH seaBrush = CreateSolidBrush(RGB(20, 90, 140)); // кисточка цвета моря
    FillRect(dc, &r, seaBrush); // залили прямоугольник
    DeleteObject(seaBrush); // выкинули кисточку

    // ПУЗЫРЬКИ
    HPEN   bubPen   = CreatePen(PS_SOLID, 1, RGB(220, 240, 255)); // светло-голубая ручка толщиной 1
    HBRUSH bubBrush = (HBRUSH)GetStockObject(NULL_BRUSH); // «пустая» кисточка — круги НЕ заливаются
    HGDIOBJ oldPen   = SelectObject(dc, bubPen); // положили ручку, старую сохранили
    HGDIOBJ oldBrush = SelectObject(dc, bubBrush); // положили кисточку, старую сохранили

    for (int i = 0; i < BUBBLE_COUNT; ++i) // рисуем 90 пузырьков
    {
        int x  = g_bubbleX[i];
        int y  = g_bubbleY[i];
        int rr = g_bubbleR[i];
        Ellipse(dc, x - rr, y - rr, x + rr, y + rr); // нарисовали кружок радиуса rr
    } // for (пузырьки)

    SelectObject(dc, oldBrush); // вернули старую кисточку на место
    SelectObject(dc, oldPen); // вернули старую ручку на место
    DeleteObject(bubPen); // выкинули свою ручку
} // PaintWaterBackground

// создаем ссылку на нужную нам рыбку
static Fish* CreateFishByType(int type, int x, int y, int len, int hgt)
{
    switch (type) {
        case 0: return new Fish(x, y, len, hgt);
        case 1: return new BeautifulFish(x, y, len, hgt);
        case 2: return new FishWithDifFin(x, y, len, hgt);
        case 3: return new FishWithDifTail(x, y, len, hgt);
        case 4: return new GoldenFish(x, y, len, hgt);
        case 5: return new FishWithoutFins(x, y, len, hgt);
        default: return new Fish(x, y, len, hgt);
    }
}

// Возвращает новый тип рыбки (0..5)
static int ProcessEvolution(int currentType, int algaeType)
{
    int newType = currentType;

    if (algaeType == 1) // Если съели широкую (толстые листья)
    {
        newType = 3; // Становимся с хвостом-ласточкой (FishWithDifTail)
    }
    else if (algaeType == 2) // Если съели с цветком
    {
        newType = 2; // Становимся с вуалевыми плавниками (FishWithDifFin)
    }
    else if (algaeType == 3) // Если съели пузырчатую (BubbleAlgae)
    {
        newType = 5; // Становимся рыбкой с ласточкиным хвостом без плавников (FishWithoutFins)
    }
    else if (algaeType == 0) // Если съели обычную
    {
        g_plainAlgaeEaten++; // Считаем обычные

        if (g_plainAlgaeEaten >= 5)
        {
            newType = 4; // Накопили 5 штук -> Золотая!
        }
        else
        {
            newType = 1; // Иначе просто становимся красивой
        }
    }

    return newType;
}

// Проверка столкновения носа рыбки со стеблем водоросли
static bool IsCollision(Fish* fish, AbstractAlgae* algae)
{
    // 1. Нос рыбки
    int noseX = fish->GetX() + fish->GetBodyLength() / 2;
    int noseY = fish->GetY();

    // 2. Отрезок водоросли: основание -> вершина
    int x0 = algae->GetX();
    int y0 = algae->GetY();
    int x1 = algae->GetX();
    int y1 = algae->GetY() - algae->GetHeight();

    // 3. Ближайшая точка отрезка к носу
    int dx = x1 - x0;
    int dy = y1 - y0;
    double len2 = (double)(dx*dx + dy*dy);
    if (len2 < 1.0) len2 = 1.0;

    double t = ((noseX - x0) * dx + (noseY - y0) * dy) / len2;
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;

    double px = x0 + t * dx;
    double py = y0 + t * dy;

    double ddx = noseX - px;
    double ddy = noseY - py;

    return (ddx*ddx + ddy*ddy) < (5 * 5); // расстояние < 5
}

int main()
{
    srand(12345); // основа для rand(): пузырьки и водоросли всегда на одних и тех же местах

    // 1. СОЗДАЁМ ОКНО
    WNDCLASSA wc = {}; // структура-описание класса окна
    wc.lpfnWndProc   = WndProc; // кто обрабатывает сообщения
    wc.hInstance     = NULL; // какой модуль владелец
    wc.hbrBackground = CreateSolidBrush(RGB(20, 90, 140)); // цвет фона окна
    wc.lpszClassName = "AquariumWnd"; // имя класса окна
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW); // обычная стрелка-курсор
    RegisterClassA(&wc); // регистрируем класс в Windows

    int sw = GetSystemMetrics(SM_CXSCREEN); // ширина экрана в пикселях
    int sh = GetSystemMetrics(SM_CYSCREEN); // высота экрана в пикселях

    g_sw = sw; // сохранить в глобальную
    g_sh = sh; // сохранить в глобальную

    g_hwnd = CreateWindowExA( // создаём окно
        0, "AquariumWnd", "Aquarium", // стиль 0, класс, заголовок
        WS_POPUP | WS_VISIBLE, // без рамки, сразу видимое
        0, 0, sw, sh, // в левый верхний угол, размер = экран
        NULL, NULL, NULL, NULL); // без родителя, без меню, модуль
    if (!g_hwnd) return 0; // если окно не создалось — выходим

    hdc = GetDC(g_hwnd); // hdc — глобальная из point.cpp; получаем контекст окна

    // Генерируем пузырьки ОДИН РАЗ
    for (int i = 0; i < BUBBLE_COUNT; ++i)
    {
        g_bubbleX[i] = rand() % sw;
        g_bubbleY[i] = rand() % sh;
        g_bubbleR[i] = 2 + rand() % 6;
    }

    // 2. ВОДОРОСЛИ: 22 штуки, случайно
    const int ALGAE_COUNT = 22; // сколько водорослей
    AbstractAlgae* algae[ALGAE_COUNT]; // массив указателей на водоросли
    bool           algaeAlive[ALGAE_COUNT]; // для каждой — жива ли (true/false)
    int            algaeType[ALGAE_COUNT];

    const int MARGIN = 30; // отступ от краёв экрана

    for (int i = 0; i < ALGAE_COUNT; ++i) // по каждой водоросли
    {
        int hgt = 140 + rand() % 161; // высота 140..300
        int x = MARGIN + 20 + rand() % (sw - 2 * MARGIN - 40); // X: внутри экрана

        int yMin = MARGIN + hgt + 10; // минимальный Y — чтобы стебель не улетел выше верхнего края
        int yMax = sh - MARGIN; // максимальный Y — у дна
        int y = yMin + rand() % (yMax - yMin); // Y: случайно в диапазоне

        // Выбираем случайный вид водоросли: 0, 1, 2 или 3
        algaeType[i] = rand() % 4;

        if (algaeType[i] == 0)
        {
            // Обычная водоросль
            algae[i] = new RegularAlgae(x, y, hgt);
        }
        else if (algaeType[i] == 1)
        {
            // Широкая водоросль (листьев от 4 до 6)
            algae[i] = new WideAlgae(x, y, hgt, 4 + rand() % 3);
        }
        else if (algaeType[i] == 2)
        {
            // Водоросль с цветком
            algae[i] = new FlowerAlgae(x, y, hgt, 4);
        }
        else
        {
            // Пузырчатая водоросль
            algae[i] = new BubbleAlgae(x, y, hgt, 6);
        }
        algaeAlive[i] = true; // она жива
        algae[i]->Show(); // сразу нарисовали
    } // for (создание водорослей)

    // 3. РЫБКА
    g_fishY = sh / 2;
    g_fishType = 0; // Начинаем с обычной
    g_plainAlgaeEaten = 0; // Счетчик на 0

    g_fish = CreateFishByType(g_fishType, g_fishX, g_fishY, 110, 55);
    g_fish->Show();

    // 4. ГЛАВНЫЙ ЦИКЛ
    for (int i = 0; i < 5000; ++i) // максимум 5000 кадров
    {
        MSG msg; // переменная для сообщения
        bool quit = false;
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) // прокачиваем очередь сообщений
        {
            if (msg.message == WM_QUIT) quit = true;
            TranslateMessage(&msg); // стандартная обработка
            DispatchMessage(&msg); // отправка в WndProc
        } // конец while (сообщения)
        if (quit) break;

        // --- ЭВОЛЮЦИЯ ---
        PaintWaterBackground(hdc, sw, sh);

        g_fish->MoveTo(g_fishX, g_fishY); // двигаем рыбку в текущую позицию

        // водоросли: сначала проверяем столкновение, потом рисуем
        for (int k = 0; k < ALGAE_COUNT; ++k) // по всем водорослям
        {
            if (!algaeAlive[k]) continue; // мёртвые — пропускаем

            if (IsCollision(g_fish, algae[k])) // если нос коснулся водоросли
            {
                algaeAlive[k] = false; // помечаем мёртвой
                g_fish->Grow(10);

                // Запускаем логику эволюции
                int newType = ProcessEvolution(g_fishType, algaeType[k]);
                if (newType != g_fishType)
                {
                    g_fishType = newType;

                    int currentLen = g_fish->GetBodyLength();
                    int currentHgt = g_fish->GetBodyHeight();

                    delete g_fish;
                    g_fish = CreateFishByType(g_fishType, g_fishX, g_fishY, currentLen, currentHgt);
                    g_fish->Show();
                }

                continue;
            } // конец if (столкновение)

            algae[k]->Hide(); // стереть старую позицию
            algae[k]->Next(); // фаза +1 (для качания)
            algae[k]->Show(); // нарисовали
        } // конец for (водоросли)

        Sleep(25); // пауза ~40 кадров/сек
    } // конец for (главный цикл)

    delete g_fish;
    for (int i = 0; i < ALGAE_COUNT; ++i) {
        delete algae[i];
    }
    ReleaseDC(g_hwnd, hdc);
    return 0; // успешный выход
} // конец main



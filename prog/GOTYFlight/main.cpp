/******************************************************************
 * О Б Ъ Е К Т Н О - О Р И Е Н Т И Р О В А Н Н О Е ПРОГРАММИРОВАНИЕ*
 *-----------------------------------------------------------------*
 * Project Type  : Window Application                              *
 * Project Name  : GOTYFLIGHT                                      *
 * File Name     : main.cpp                                        *
 * Language      : C++21                                           *
 * Comment(s)    : Простой сайдскроллер. Самолёт падает и «прыгает» *
 *                 над башнями, которые едут справа налево.        *
 ******************************************************************/

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iostream>

#include <windows.h>

#include "./obstacles/Obstacle.h"
#include "./objects/StarBonus.h"
#include "./objects/Rockets.h"
#include "./planes/BrokenPlane.h"
#include "./planes/FlappyPlane.h"
#include "./planes/MagicPlane.h"
#include "./planes/Plane.h"
#include "./towers/CrystalTower.h"
#include "./towers/MagicTower.h"
#include "./towers/Tower.h"
#include "gameSettings.h"

#define KEY_DOWN(vk_code) ((GetAsyncKeyState(vk_code) & 0x8000) ? 1 : 0)

HDC hdc; // глобальный контекст (переключается на буферный)

// --------------------- НАСТРОЙКИ ПОЛЁТА ---------------------
// Физика прыжка: гравитация плюс импульс по нажатию.
const int FLAP_START_Y = 400;   // стартовая высота самолёта
const int SCROLL_SPEED = 5;     // скорость движения башен влево
// Зазор считаем в ширинах дома: от одного до четырёх домов подряд.
const int MIN_HOUSES_GAP = 1;
const int MAX_HOUSES_GAP = 4;

// Бонусы
const int STAR_SPAWN_MS = 6000;   // как часто падает звёздочка
const int ROCKET_SPAWN_MS = 4000; // как часто появляется ракета
const int ROCKET_SPEED = 3 * SCROLL_SPEED; // ракета в 3 раза быстрее нас
const int STAR_SPEED = ROCKET_SPEED; // звёздочка летит так же, но не убивает

// --------------------- ГЛОБАЛЬНОЕ СОСТОЯНИЕ ---------------------
bool gameRunning = true;
int flightsOver = 0; // сколько раз пролетели сверху
// Все состояния самолёта предсозданы один раз: в каждый момент виден
// только активный скин, остальные убраны в Hide (как надетые скины).
const int PLANE_NORMAL = 0;
const int PLANE_MAGIC = 1;
const int PLANE_BROKEN = 2;
const int PLANES_NUM = 3;
Plane *planes[PLANES_NUM] = {0};
int currentPlaneIndex = PLANE_NORMAL;
int frameCounter = 0;             // для мерцания магического самолёта

auto starSpawnTime = std::chrono::steady_clock::now();
auto rocketSpawnTime = std::chrono::steady_clock::now();
std::chrono::steady_clock::time_point magicEndTime; // пока не активно

// --------------------- ПРЕПЯТСТВИЯ (ВСЕ Obstacle) ---------------------
// Один массив указателей на всю ветвь Obstacle: башни создаются при старте,
// ракета и звёздочка занимают первый свободный слот и освобождают его,
// улетев за экран или встретившись с самолётом.
const int MAX_OBSTACLES = TOWERS_NUM + 2; // башни + ракета + звезда
Obstacle *obstacles[MAX_OBSTACLES] = {0};
bool obstacleScored[MAX_OBSTACLES] = {false}; // флаг пролёта (для башен)

int FindFreeObstacleSlot() {
  for (int i = 0; i < MAX_OBSTACLES; i++)
    if (obstacles[i] == nullptr)
      return i;
  return -1;
}

bool IsTower(Obstacle *obstacle) {
  return obstacle != nullptr &&
         obstacle->GetID() >= Obstacle::TOWER_ID &&
         obstacle->GetID() <= Obstacle::CRYSTAL_TOWER_ID;
}

bool HasObstacle(int id) {
  for (int i = 0; i < MAX_OBSTACLES; i++)
    if (obstacles[i] != nullptr && obstacles[i]->GetID() == id)
      return true;
  return false;
}

// Расстояние между домами — случайное, но от MIN_HOUSES_GAP до
// MAX_HOUSES_GAP ширин спрайта дома (то есть 1..4 дома).
int RandomGap(int houseWidth) {
  int houses = MIN_HOUSES_GAP +
               rand() % (MAX_HOUSES_GAP - MIN_HOUSES_GAP + 1);
  return houseWidth * houses;
}

// Ставим башни за правым краем: первая — сразу за экраном, остальные
// через случайные промежутки.
void InitializeTowers() {
  int x = playAreaRight + 80;
  for (int i = 0; i < TOWERS_NUM; i++) {
    const int slot = FindFreeObstacleSlot();
    if (slot < 0)
      break;
    switch (rand() % 4) {
    case 0:
      obstacles[slot] = new Tower(x, playAreaBottom);
      break;
    case 1:
      obstacles[slot] = new MagicTower(x, playAreaBottom);
      break;
    case 2:
      obstacles[slot] = new CrystalTower(x, playAreaBottom);
      break;
    default:
      obstacles[slot] = new SmallTower(x, playAreaBottom);
      break;
    }
    obstacleScored[slot] = false;
    x += obstacles[slot]->GetWidth() + RandomGap(obstacles[slot]->GetWidth());
  }
}

int RightmostTowerRight() {
  int rightmost = -100000;
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (!IsTower(obstacles[i]))
      continue;
    int r = obstacles[i]->GetX() + obstacles[i]->GetWidth();
    if (r > rightmost)
      rightmost = r;
  }
  return rightmost;
}

// Ушедшую за экран башню возвращаем справа и сбрасываем ей «пролёт».
void RecycleTower(int index) {
  int newX = RightmostTowerRight() +
             RandomGap(obstacles[index]->GetWidth());
  obstacles[index]->MoveTo(newX, playAreaBottom); // основание всегда на земле
  obstacleScored[index] = false;
}

// --------------------- ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ---------------------

// В классах хитбокс задан для неповёрнутого спрайта (у башни — по корпусу,
// у самолёта — по исходному рисунку до поворота). Экранные хитбоксы считаем
// здесь по тому, что реально видно после поворота и с небольшим запасом.
struct HitBox {
  int left, top, right, bottom;
};

bool Intersect(const HitBox &a, const HitBox &b) {
  return a.left < b.right && a.right > b.left && a.top < b.bottom &&
         a.bottom > b.top;
}

// После поворота экранная ширина самолёта равна высоте его спрайта,
// а экранная высота — ширине. Небольшой отступ внутрь прощает касания краёв.
HitBox PlaneHitBox(Plane *p) {
  const int centerX = p->GetX();
  const int centerY = p->GetY() + p->GetHeight() / 2;
  const int halfW = p->GetHeight() / 2 - 5;
  const int halfH = p->GetWidth() / 2 - 5;
  return {centerX - halfW, centerY - halfH, centerX + halfW, centerY + halfH};
}

// Корпус обычной башни рисуется от y-400 до y, магической и хрустальной —
// от y-450. Тонкие шпиль и кристалл в хитбокс не включаем.
HitBox TowerHitBox(Obstacle *t) {
  const bool magic = (t->GetID() == Obstacle::MAGIC_TOWER_ID ||
                      t->GetID() == Obstacle::CRYSTAL_TOWER_ID);
  const int bodyWidth = magic ? 100 : 80;
  const int bodyHeight = magic ? 450 : 400;
  return {t->GetX(), t->GetY() - bodyHeight, t->GetX() + bodyWidth, t->GetY()};
}

// Звёздочка рисуется ромбом вокруг своей точки, а геттеры базового класса
// считают хитбокс от неё вправо — поэтому задаём его здесь по рисунку.
HitBox StarHitBox(Obstacle *s) {
  return {s->GetX() - 15, s->GetY() - 15, s->GetX() + 15, s->GetY() + 15};
}

// Спрайт ракеты повёрнут горизонтально, поэтому и хитбокс берём по нему.
HitBox RocketHitBox(Obstacle *r) {
  const int centerX = r->GetX() + r->GetWidth() / 2;
  const int centerY = r->GetY() + r->GetHeight() / 2;
  return {centerX - r->GetHeight() / 2, centerY - r->GetWidth() / 2,
          centerX + r->GetHeight() / 2, centerY + r->GetWidth() / 2};
}

// Единая коллизия в main: принимает ветвь самолёта и ветвь препятствий,
// вид препятствия выбирает по виртуальному GetID().
bool IsCollision(Plane *plane, Obstacle *obstacle) {
  if (obstacle == nullptr)
    return false;
  HitBox obstacleBox;
  const int id = obstacle->GetID();
  if (id == Obstacle::ROCKET_ID)
    obstacleBox = RocketHitBox(obstacle);
  else if (id == Obstacle::STAR_ID)
    obstacleBox = StarHitBox(obstacle);
  else
    obstacleBox = TowerHitBox(obstacle);
  return Intersect(PlaneHitBox(plane), obstacleBox);
}

// Поворачиваем спрайт на 90° по часовой стрелке: нос самолёта смотрит
// вправо, в сторону полёта. Сами спрайты не трогаем — только матрица GDI.
void DrawRotated(Plane *obj) {
  const int centerX = obj->GetX();
  const int centerY = obj->GetY() + obj->GetHeight() / 2;

  int oldMode = GetGraphicsMode(hdc);
  SetGraphicsMode(hdc, GM_ADVANCED);

  XFORM oldForm;
  GetWorldTransform(hdc, &oldForm);

  XFORM rotate = {};
  rotate.eM11 = 0.0f;
  rotate.eM12 = 1.0f;
  rotate.eM21 = -1.0f;
  rotate.eM22 = 0.0f;
  rotate.eDx = static_cast<float>(centerX + centerY);
  rotate.eDy = static_cast<float>(centerY - centerX);
  SetWorldTransform(hdc, &rotate);

  obj->Show();

  SetWorldTransform(hdc, &oldForm);
  SetGraphicsMode(hdc, oldMode);
}

// Ракета в базовом классе нарисована вертикальным прямоугольником, а летит
// она горизонтально. Поворачиваем её матрицей GDI, чтобы не выглядела боком.
void DrawRocket(Obstacle *r) {
  const int centerX = r->GetX() + r->GetWidth() / 2;
  const int centerY = r->GetY() + r->GetHeight() / 2;

  int oldMode = GetGraphicsMode(hdc);
  SetGraphicsMode(hdc, GM_ADVANCED);

  XFORM oldForm;
  GetWorldTransform(hdc, &oldForm);

  XFORM rotate = {};
  rotate.eM11 = 0.0f;
  rotate.eM12 = 1.0f;
  rotate.eM21 = -1.0f;
  rotate.eM22 = 0.0f;
  rotate.eDx = static_cast<float>(centerX + centerY);
  rotate.eDy = static_cast<float>(centerY - centerX);
  SetWorldTransform(hdc, &rotate);

  r->Show();

  SetWorldTransform(hdc, &oldForm);
  SetGraphicsMode(hdc, oldMode);
}

// --------------------- HUD ---------------------
void DrawHUD(HDC context, int flights, bool crashed, bool magic) {
  SetBkMode(context, TRANSPARENT);
  SetTextColor(context, RGB(255, 255, 255));

  char buf[128];
  snprintf(buf, sizeof(buf), "FLIGHTS OVER: %d", flights);
  TextOut(context, 10, 10, buf, strlen(buf));

  if (magic) {
    snprintf(buf, sizeof(buf), "MAGIC! x2 POINTS - IMMORTAL");
    TextOut(context, 10, 40, buf, strlen(buf));
  }

  if (crashed) {
    snprintf(buf, sizeof(buf), "CRASHED - ESC TO EXIT");
    TextOut(context, 10, 70, buf, strlen(buf));
  }
}

// --------------------- ОКНО ИГРЫ ---------------------
LRESULT CALLBACK GameWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                             LPARAM lParam) {
  switch (msg) {
  case WM_CLOSE:
    gameRunning = false;
    return 0;
  case WM_DESTROY:
    gameRunning = false;
    return 0;
  default:
    return DefWindowProc(hwnd, msg, wParam, lParam);
  }
}

// --------------------- ГЛАВНАЯ ФУНКЦИЯ ---------------------

int main() {
  srand(static_cast<unsigned int>(time(nullptr)));

  HINSTANCE hInst = GetModuleHandle(nullptr);
  const char *const className = "GOTYFlightWindow";

  WNDCLASSEXA wc = {};
  wc.cbSize = sizeof(wc);
  wc.style = CS_HREDRAW | CS_VREDRAW;
  wc.lpfnWndProc = GameWndProc;
  wc.hInstance = hInst;
  wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
  wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
  wc.lpszClassName = className;
  if (!RegisterClassExA(&wc)) {
    std::cout << "RegisterClassEx FAILED\n";
    return 1;
  }

  RECT winRect = {0, 0, windowW, windowH};
  AdjustWindowRectEx(&winRect, WS_OVERLAPPEDWINDOW, FALSE, 0);
  HWND hwnd = CreateWindowExA(0, className, "GOTYFlight - Flappy Flight",
                              WS_OVERLAPPEDWINDOW, windowX, windowY,
                              winRect.right - winRect.left,
                              winRect.bottom - winRect.top,
                              nullptr, nullptr, hInst, nullptr);
  if (hwnd == NULL) {
    std::cout << "CreateWindowEx FAILED\n";
    return 1;
  }
  ShowWindow(hwnd, SW_SHOW);
  UpdateWindow(hwnd);

  HDC hdcScreen = GetDC(hwnd);
  if (hdcScreen == 0) {
    std::cout << "HDC NOT FOUND\n";
    return 2;
  }
  hdc = hdcScreen;

  // --------------------- ДВОЙНАЯ БУФЕРИЗАЦИЯ ---------------------
  int bufW = windowW;
  int bufH = windowH;

  HDC hdcBack = CreateCompatibleDC(hdcScreen);
  HBITMAP backBmp = CreateCompatibleBitmap(hdcScreen, bufW, bufH);
  HBITMAP oldBackBmp = (HBITMAP)SelectObject(hdcBack, backBmp);

  HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));
  RECT fullRect = {0, 0, bufW, bufH};
  FillRect(hdcBack, &fullRect, blackBrush);
  DeleteObject(blackBrush);

  HPEN borderPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
  SelectObject(hdcBack, borderPen);
  SelectObject(hdcBack, (HBRUSH)GetStockObject(NULL_BRUSH));
  Rectangle(hdcBack, playAreaLeft, playAreaTop, playAreaRight, playAreaBottom);
  DeleteObject(borderPen);

  HDC hdcFrame = CreateCompatibleDC(hdcScreen);
  HBITMAP frameBmp = CreateCompatibleBitmap(hdcScreen, bufW, bufH);
  HBITMAP oldFrameBmp = (HBITMAP)SelectObject(hdcFrame, frameBmp);

  // --------------------- ИНИЦИАЛИЗАЦИЯ ИГРЫ ---------------------
  FlappyPlane *bird = new FlappyPlane(planeX0, FLAP_START_Y);
  planes[PLANE_NORMAL] = bird; // он же самолёт с физикой полёта
  planes[PLANE_MAGIC] = new MagicPlane(0, 0);
  planes[PLANE_BROKEN] = new BrokenPlane(bird->GetX(), bird->GetY());
  currentPlaneIndex = PLANE_NORMAL;
  InitializeTowers();

  bool prevJumpDown = false;
  bool prevCancelDown = false;
  const std::chrono::milliseconds frameDuration(1000 / GAME_FPS);
  auto lastTime = std::chrono::steady_clock::now();

  // --------------------- ГЛАВНЫЙ ЦИКЛ ---------------------
  MSG msg;
  while (gameRunning) {
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
      if (msg.message == WM_QUIT) {
        gameRunning = false;
        break;
      }
      TranslateMessage(&msg);
      DispatchMessage(&msg);
    }
    if (!gameRunning)
      break;

    auto now = std::chrono::steady_clock::now();
    auto elapsed =
        std::chrono::duration_cast<std::chrono::milliseconds>(now - lastTime);

    if (KEY_DOWN(VK_ESCAPE))
      gameRunning = false;

    if (elapsed >= frameDuration) {
      lastTime = now;
      frameCounter++;

      // Переключаем глобальный hdc на кадровый буфер. Статический фон
      // копируется ниже, после перемещения объектов: движение выполняется
      // через MoveTo() (Hide -> координаты -> Show), и эти промежуточные
      // штрихи на кадровом буфере стирает последующая копия фона.
      hdc = hdcFrame;

      // Магия держится до истечения таймера; в этот период мы неуязвимы.
      const bool magicActive = now < magicEndTime;

      // ---------- УПРАВЛЕНИЕ WASD ----------
      // W — прыжок по моменту нажатия; S — отмена текущего прыжка;
      // A/D — боковое движение в пределах ширины корпуса от старта.
      bool jumpDown = KEY_DOWN('W');
      if (jumpDown && !prevJumpDown && !bird->IsCrashed())
        bird->Flap();
      prevJumpDown = jumpDown;

      bool cancelDown = KEY_DOWN('S');
      if (cancelDown && !prevCancelDown && !bird->IsCrashed())
        bird->CancelJump();
      prevCancelDown = cancelDown;

      const int sideDir = (KEY_DOWN('D') ? 1 : 0) - (KEY_DOWN('A') ? 1 : 0);
      if (!bird->IsCrashed())
        bird->MoveSideways(sideDir);

      // ---------- ДВИЖЕНИЕ ----------
      if (!bird->IsCrashed()) {
        bird->Update(playAreaBottom, magicActive);
        const HitBox birdBox = PlaneHitBox(bird);

        // Звёздочка и ракета занимают первый свободный слот массива, если
        // такого объекта ещё нет: летят справа налево, но звезда при встрече
        // не убивает, а включает бессмертие.
        auto starElapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                               now - starSpawnTime)
                               .count();
        if (!HasObstacle(Obstacle::STAR_ID) && starElapsed >= STAR_SPAWN_MS) {
          const int slot = FindFreeObstacleSlot();
          if (slot >= 0) {
            int y = playAreaTop + 40 +
                    rand() % (playAreaBottom / 2 - 80);
            obstacles[slot] = new StarBonus(playAreaRight + 10, y);
            starSpawnTime = now;
          }
        }

        auto rocketElapsed =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                now - rocketSpawnTime)
                .count();
        if (!HasObstacle(Obstacle::ROCKET_ID) &&
            rocketElapsed >= ROCKET_SPAWN_MS) {
          const int slot = FindFreeObstacleSlot();
          if (slot >= 0) {
            int y = playAreaTop + 40 +
                    rand() % (playAreaBottom / 2 - 80);
            obstacles[slot] = new Rockets(playAreaRight + 10, y);
            rocketSpawnTime = now;
          }
        }

        // Движение и коллизии всей ветви Obstacle одним циклом по массиву;
        // поведение выбирается по виртуальному GetID() реального объекта.
        for (int i = 0; i < MAX_OBSTACLES; i++) {
          Obstacle *obstacle = obstacles[i];
          if (obstacle == nullptr)
            continue;
          const int id = obstacle->GetID();
          obstacle->MoveLeft(IsTower(obstacle)     ? SCROLL_SPEED
                             : id == Obstacle::STAR_ID ? STAR_SPEED
                                                       : ROCKET_SPEED);

          if (id == Obstacle::STAR_ID) {
            if (StarHitBox(obstacle).right < playAreaLeft) {
              delete obstacle;
              obstacles[i] = nullptr;
            } else if (IsCollision(bird, obstacle)) {
              delete obstacle;
              obstacles[i] = nullptr;
              magicEndTime = now + std::chrono::milliseconds(MAGIC_DURATION_MS);
            }
          } else if (id == Obstacle::ROCKET_ID) {
            if (obstacle->GetX() + obstacle->GetWidth() < playAreaLeft) {
              delete obstacle;
              obstacles[i] = nullptr;
            } else if (!magicActive && IsCollision(bird, obstacle)) {
              bird->Crash();
            }
          } else {
            const HitBox towerBox = TowerHitBox(obstacle);

            if (towerBox.right < playAreaLeft) {
              RecycleTower(i);
              // Новый дом появился справа — старый хитбокс недействителен.
              continue;
            }

            // Пролетели сверху: в магии каждый дом даёт двойные очки.
            if (!obstacleScored[i] && towerBox.right < birdBox.left) {
              obstacleScored[i] = true;
              flightsOver += magicActive ? 2 : 1;
            }

            // Врезались — залёт закончен (в магии башни не страшны).
            if (!magicActive && IsCollision(bird, obstacle))
              bird->Crash();
          }
        }
      }

      // Состояние самолёта выбирается из предсозданного массива planes[]
      // ниже при отрисовке: BrokenPlane не создаётся после удара.

      // ---------- ОТРИСОВКА ----------
      // Кадр пересобирается из статического фона, затем объекты рисуются
      // заново (самолёт и ракета - с поворотом матрицей GDI).
      BitBlt(hdcFrame, 0, 0, bufW, bufH, hdcBack, 0, 0, SRCCOPY);

      // Один цикл по всей ветви Obstacle; ракета дополнительно повёрнута.
      for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (obstacles[i] == nullptr)
          continue;
        if (obstacles[i]->GetID() == Obstacle::ROCKET_ID)
          DrawRocket(obstacles[i]);
        else
          obstacles[i]->Show();
      }

      // Активный скин самолёта: при смене состояния прежний уходит в Hide,
      // новый начинает отрисовываться. Объекты не пересоздаются.
      const int activePlane = bird->IsCrashed() ? PLANE_BROKEN
                                : magicActive     ? PLANE_MAGIC
                                                  : PLANE_NORMAL;
      if (activePlane != currentPlaneIndex) {
        planes[currentPlaneIndex]->Hide();
        currentPlaneIndex = activePlane;
      }
      // Синхронизируем неактивные скины с самолётом с физикой полёта.
      // Через SetX/SetY, а не MoveTo: MoveTo безусловно вызвал бы Show()
      // неактивного скина, а активный скин рисуется повёрнутым в DrawRotated.
      planes[PLANE_MAGIC]->SetX(bird->GetX());
      // Совмещаем центр вращения магического спрайта с обычным.
      planes[PLANE_MAGIC]->SetY(bird->GetY() + bird->GetHeight() / 2 -
                                planes[PLANE_MAGIC]->GetHeight() / 2);
      planes[PLANE_BROKEN]->SetX(bird->GetX());
      planes[PLANE_BROKEN]->SetY(bird->GetY());
      // Магический самолёт мигает: в паузу кадра активный скин не рисуем.
      const bool blinkOff = activePlane == PLANE_MAGIC &&
                            (frameCounter / 5) % 2 != 0;
      if (!blinkOff)
        DrawRotated(planes[activePlane]);

      DrawHUD(hdcFrame, flightsOver, bird->IsCrashed(),
              magicActive && !bird->IsCrashed());

      hdc = hdcScreen;
      BitBlt(hdcScreen, 0, 0, bufW, bufH, hdcFrame, 0, 0, SRCCOPY);
      hdc = hdcFrame;
    } else {
      Sleep(1);
    }
  }

  // --------------------- ОСВОБОЖДЕНИЕ РЕСУРСОВ ---------------------
  for (int i = 0; i < PLANES_NUM; i++)
    delete planes[i]; // planes[PLANE_NORMAL] — тот же объект, что и bird
  for (int i = 0; i < MAX_OBSTACLES; i++)
    delete obstacles[i];

  SelectObject(hdcBack, oldBackBmp);
  DeleteObject(backBmp);
  DeleteDC(hdcBack);

  SelectObject(hdcFrame, oldFrameBmp);
  DeleteObject(frameBmp);
  DeleteDC(hdcFrame);

  ReleaseDC(hwnd, hdcScreen);
  DestroyWindow(hwnd);
  UnregisterClassA(className, hInst);
  return 0;
}

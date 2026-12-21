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
const int SIDE_SPEED = SCROLL_SPEED; // скорость бокового смещения A/D
// Зазор считаем в ширинах дома: от одного до четырёх домов подряд.
const int MIN_HOUSES_GAP = 1;
const int MAX_HOUSES_GAP = 4;

const double GRAVITY = 0.55;
const double FLAP_IMPULSE = -9.0;
const double MAX_FALL_SPEED = 11.0;

// Бонусы
const int STAR_SPAWN_MS = 6000;   // как часто падает звёздочка
const int ROCKET_SPAWN_MS = 4000; // как часто появляется ракета
const int ROCKET_SPEED = 3 * SCROLL_SPEED; // ракета в 3 раза быстрее нас
const int STAR_SPEED = ROCKET_SPEED; // звёздочка летит так же, но не убивает

// --------------------- ГЛОБАЛЬНОЕ СОСТОЯНИЕ ---------------------
bool gameRunning = true;
int flightsOver = 0; // сколько раз пролетели сверху
Plane *wreck = nullptr; // сломанный самолёт, появляется после удара

MagicPlane *magicPlane = nullptr; // спрайт на время бессмертия
int frameCounter = 0;             // для мерцания магического самолёта

auto starSpawnTime = std::chrono::steady_clock::now();
auto rocketSpawnTime = std::chrono::steady_clock::now();
std::chrono::steady_clock::time_point magicEndTime; // пока не активно

// --------------------- САМОЛЁТ С «ПРЫЖКОМ» ---------------------
// Наследник спрайта из базовой кодовой базы: рисование и хитбокс
// остаются в Plane, здесь добавляется только физика полёта.
class FlappyPlane : public Plane {
private:
  int startX;      // стартовый центр корпуса: боковой сдвиг ограничен им
  double preciseY; // дробная координата для плавной гравитации
  double velocityY;
  bool crashed = false;

public:
  FlappyPlane(int x, int y)
      : Plane(x, y), startX(x), preciseY(y), velocityY(0.0) {}

  void flap() {
    if (crashed)
      return;
    velocityY = FLAP_IMPULSE;
  }

  // S: остановить текущий подъём, дальше снова действует гравитация.
  void cancelJump() {
    if (!crashed && velocityY < 0.0)
      velocityY = 0.0;
  }

  // A/D: направление -1/+1; центр корпуса не уходит дальше чем на
  // ширину корпуса (getWidth()) от стартовой позиции.
  void moveSideways(int direction) {
    if (crashed || direction == 0)
      return;
    const int maxOffset = getWidth();
    int newX = getX() + direction * SIDE_SPEED;
    if (newX < startX - maxOffset)
      newX = startX - maxOffset;
    else if (newX > startX + maxOffset)
      newX = startX + maxOffset;
    setX(newX);
  }

  void update(int groundY, bool invincible) {
    if (crashed)
      return;

    velocityY += GRAVITY;
    if (velocityY > MAX_FALL_SPEED)
      velocityY = MAX_FALL_SPEED;

    preciseY += velocityY;
    int newY = static_cast<int>(std::floor(preciseY + 0.5));

    // Потолок: выше поля не улетаем.
    if (newY < playAreaTop) {
      newY = playAreaTop;
      preciseY = newY;
      velocityY = 0.0;
    }

    // Касание земли — конец залёта. Самолёт повёрнут, поэтому его
    // экранная «высота» — это половина высоты спрайта плюс половина ширины.
    const int halfOnScreen = getHeight() / 2 + getWidth() / 2 - 5;
    if (newY + halfOnScreen >= groundY) {
      newY = groundY - halfOnScreen;
      setY(newY);
      preciseY = newY;
      // В режиме бессмертия можно даже приземлиться и взлететь снова.
      if (!invincible) {
        crashed = true;
      } else {
        velocityY = 0.0;
      }
      return;
    }

    setY(newY);
  }

  void crash() { crashed = true; }
  bool isCrashed() const { return crashed; }
};

// --------------------- ПРЕПЯТСТВИЯ (ВСЕ Obstacle) ---------------------
// Один массив указателей на всю ветвь Obstacle: башни создаются при старте,
// ракета и звёздочка занимают первый свободный слот и освобождают его,
// улетев за экран или встретившись с самолётом.
const int MAX_OBSTACLES = TOWERS_NUM + 2; // башни + ракета + звезда
Obstacle *obstacles[MAX_OBSTACLES] = {0};
bool obstacleScored[MAX_OBSTACLES] = {false}; // флаг пролёта (для башен)

int findFreeObstacleSlot() {
  for (int i = 0; i < MAX_OBSTACLES; i++)
    if (obstacles[i] == nullptr)
      return i;
  return -1;
}

bool isTower(Obstacle *obstacle) {
  return obstacle != nullptr &&
         obstacle->getID() >= Obstacle::TOWER_ID &&
         obstacle->getID() <= Obstacle::CRYSTAL_TOWER_ID;
}

bool hasObstacle(int id) {
  for (int i = 0; i < MAX_OBSTACLES; i++)
    if (obstacles[i] != nullptr && obstacles[i]->getID() == id)
      return true;
  return false;
}

// Расстояние между домами — случайное, но от MIN_HOUSES_GAP до
// MAX_HOUSES_GAP ширин спрайта дома (то есть 1..4 дома).
int randomGap(int houseWidth) {
  int houses = MIN_HOUSES_GAP +
               rand() % (MAX_HOUSES_GAP - MIN_HOUSES_GAP + 1);
  return houseWidth * houses;
}

// Ставим башни за правым краем: первая — сразу за экраном, остальные
// через случайные промежутки.
void initializeTowers() {
  int x = playAreaRight + 80;
  for (int i = 0; i < TOWERS_NUM; i++) {
    const int slot = findFreeObstacleSlot();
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
    x += obstacles[slot]->getWidth() + randomGap(obstacles[slot]->getWidth());
  }
}

int rightmostTowerRight() {
  int rightmost = -100000;
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    if (!isTower(obstacles[i]))
      continue;
    int r = obstacles[i]->getX() + obstacles[i]->getWidth();
    if (r > rightmost)
      rightmost = r;
  }
  return rightmost;
}

// Ушедшую за экран башню возвращаем справа и сбрасываем ей «пролёт».
void recycleTower(int index) {
  obstacles[index]->setX(rightmostTowerRight() +
                         randomGap(obstacles[index]->getWidth()));
  obstacles[index]->setY(playAreaBottom); // основание всегда стоит на земле
  obstacleScored[index] = false;
}

// --------------------- ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ---------------------

// В классах хитбокс задан для неповёрнутого спрайта (у башни — по корпусу,
// у самолёта — по исходному рисунку до поворота). Экранные хитбоксы считаем
// здесь по тому, что реально видно после поворота и с небольшим запасом.
struct HitBox {
  int left, top, right, bottom;
};

bool intersect(const HitBox &a, const HitBox &b) {
  return a.left < b.right && a.right > b.left && a.top < b.bottom &&
         a.bottom > b.top;
}

// После поворота экранная ширина самолёта равна высоте его спрайта,
// а экранная высота — ширине. Небольшой отступ внутрь прощает касания краёв.
HitBox planeHitBox(Plane *p) {
  const int centerX = p->getX();
  const int centerY = p->getY() + p->getHeight() / 2;
  const int halfW = p->getHeight() / 2 - 5;
  const int halfH = p->getWidth() / 2 - 5;
  return {centerX - halfW, centerY - halfH, centerX + halfW, centerY + halfH};
}

// Корпус обычной башни рисуется от y-400 до y, магической и хрустальной —
// от y-450. Тонкие шпиль и кристалл в хитбокс не включаем.
HitBox towerHitBox(Obstacle *t) {
  const bool magic = (t->getID() == Obstacle::MAGIC_TOWER_ID ||
                      t->getID() == Obstacle::CRYSTAL_TOWER_ID);
  const int bodyWidth = magic ? 100 : 80;
  const int bodyHeight = magic ? 450 : 400;
  return {t->getX(), t->getY() - bodyHeight, t->getX() + bodyWidth, t->getY()};
}

// Звёздочка рисуется ромбом вокруг своей точки, а геттеры базового класса
// считают хитбокс от неё вправо — поэтому задаём его здесь по рисунку.
HitBox starHitBox(Obstacle *s) {
  return {s->getX() - 15, s->getY() - 15, s->getX() + 15, s->getY() + 15};
}

// Спрайт ракеты повёрнут горизонтально, поэтому и хитбокс берём по нему.
HitBox rocketHitBox(Obstacle *r) {
  const int centerX = r->getX() + r->getWidth() / 2;
  const int centerY = r->getY() + r->getHeight() / 2;
  return {centerX - r->getHeight() / 2, centerY - r->getWidth() / 2,
          centerX + r->getHeight() / 2, centerY + r->getWidth() / 2};
}

// Единая коллизия в main: принимает ветвь самолёта и ветвь препятствий,
// вид препятствия выбирает по виртуальному getID().
bool isCollision(Plane *plane, Obstacle *obstacle) {
  if (obstacle == nullptr)
    return false;
  HitBox obstacleBox;
  const int id = obstacle->getID();
  if (id == Obstacle::ROCKET_ID)
    obstacleBox = rocketHitBox(obstacle);
  else if (id == Obstacle::STAR_ID)
    obstacleBox = starHitBox(obstacle);
  else
    obstacleBox = towerHitBox(obstacle);
  return intersect(planeHitBox(plane), obstacleBox);
}

// Поворачиваем спрайт на 90° по часовой стрелке: нос самолёта смотрит
// вправо, в сторону полёта. Сами спрайты не трогаем — только матрица GDI.
void drawRotated(Plane *obj) {
  const int centerX = obj->getX();
  const int centerY = obj->getY() + obj->getHeight() / 2;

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

  obj->show();

  SetWorldTransform(hdc, &oldForm);
  SetGraphicsMode(hdc, oldMode);
}

// Ракета в базовом классе нарисована вертикальным прямоугольником, а летит
// она горизонтально. Поворачиваем её матрицей GDI, чтобы не выглядела боком.
void drawRocket(Obstacle *r) {
  const int centerX = r->getX() + r->getWidth() / 2;
  const int centerY = r->getY() + r->getHeight() / 2;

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

  r->show();

  SetWorldTransform(hdc, &oldForm);
  SetGraphicsMode(hdc, oldMode);
}

// --------------------- HUD ---------------------
void drawHUD(HDC context, int flights, bool crashed, bool magic) {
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
  magicPlane = new MagicPlane(0, 0); // рисуем только во время бессмертия
  initializeTowers();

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

      // Переключаем глобальный hdc на буфер и копируем статический фон.
      hdc = hdcFrame;
      BitBlt(hdcFrame, 0, 0, bufW, bufH, hdcBack, 0, 0, SRCCOPY);

      // Магия держится до истечения таймера; в этот период мы неуязвимы.
      const bool magicActive = now < magicEndTime;

      // ---------- УПРАВЛЕНИЕ WASD ----------
      // W — прыжок по моменту нажатия; S — отмена текущего прыжка;
      // A/D — боковое движение в пределах ширины корпуса от старта.
      bool jumpDown = KEY_DOWN('W');
      if (jumpDown && !prevJumpDown && !bird->isCrashed())
        bird->flap();
      prevJumpDown = jumpDown;

      bool cancelDown = KEY_DOWN('S');
      if (cancelDown && !prevCancelDown && !bird->isCrashed())
        bird->cancelJump();
      prevCancelDown = cancelDown;

      const int sideDir = (KEY_DOWN('D') ? 1 : 0) - (KEY_DOWN('A') ? 1 : 0);
      if (!bird->isCrashed())
        bird->moveSideways(sideDir);

      // ---------- ДВИЖЕНИЕ ----------
      if (!bird->isCrashed()) {
        bird->update(playAreaBottom, magicActive);
        const HitBox birdBox = planeHitBox(bird);

        // Звёздочка и ракета занимают первый свободный слот массива, если
        // такого объекта ещё нет: летят справа налево, но звезда при встрече
        // не убивает, а включает бессмертие.
        auto starElapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                               now - starSpawnTime)
                               .count();
        if (!hasObstacle(Obstacle::STAR_ID) && starElapsed >= STAR_SPAWN_MS) {
          const int slot = findFreeObstacleSlot();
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
        if (!hasObstacle(Obstacle::ROCKET_ID) &&
            rocketElapsed >= ROCKET_SPAWN_MS) {
          const int slot = findFreeObstacleSlot();
          if (slot >= 0) {
            int y = playAreaTop + 40 +
                    rand() % (playAreaBottom / 2 - 80);
            obstacles[slot] = new Rockets(playAreaRight + 10, y);
            rocketSpawnTime = now;
          }
        }

        // Движение и коллизии всей ветви Obstacle одним циклом по массиву;
        // поведение выбирается по виртуальному getID() реального объекта.
        for (int i = 0; i < MAX_OBSTACLES; i++) {
          Obstacle *obstacle = obstacles[i];
          if (obstacle == nullptr)
            continue;
          const int id = obstacle->getID();
          obstacle->moveLeft(isTower(obstacle)     ? SCROLL_SPEED
                             : id == Obstacle::STAR_ID ? STAR_SPEED
                                                       : ROCKET_SPEED);

          if (id == Obstacle::STAR_ID) {
            if (starHitBox(obstacle).right < playAreaLeft) {
              delete obstacle;
              obstacles[i] = nullptr;
            } else if (isCollision(bird, obstacle)) {
              delete obstacle;
              obstacles[i] = nullptr;
              magicEndTime = now + std::chrono::milliseconds(MAGIC_DURATION_MS);
            }
          } else if (id == Obstacle::ROCKET_ID) {
            if (obstacle->getX() + obstacle->getWidth() < playAreaLeft) {
              delete obstacle;
              obstacles[i] = nullptr;
            } else if (!magicActive && isCollision(bird, obstacle)) {
              bird->crash();
            }
          } else {
            const HitBox towerBox = towerHitBox(obstacle);

            if (towerBox.right < playAreaLeft) {
              recycleTower(i);
              // Новый дом появился справа — старый хитбокс недействителен.
              continue;
            }

            // Пролетели сверху: в магии каждый дом даёт двойные очки.
            if (!obstacleScored[i] && towerBox.right < birdBox.left) {
              obstacleScored[i] = true;
              flightsOver += magicActive ? 2 : 1;
            }

            // Врезались — залёт закончен (в магии башни не страшны).
            if (!magicActive && isCollision(bird, obstacle))
              bird->crash();
          }
        }
      }

      // После удара вместо целого самолёта показываем обломки.
      if (bird->isCrashed() && wreck == nullptr)
        wreck = new BrokenPlane(bird->getX(), bird->getY());

      // ---------- ОТРИСОВКА ----------
      // Один цикл по всей ветви Obstacle; ракета дополнительно повёрнута.
      for (int i = 0; i < MAX_OBSTACLES; i++) {
        if (obstacles[i] == nullptr)
          continue;
        if (obstacles[i]->getID() == Obstacle::ROCKET_ID)
          drawRocket(obstacles[i]);
        else
          obstacles[i]->show();
      }

      if (wreck) {
        drawRotated(wreck);
      } else if (magicActive) {
        // Магический самолёт мигает: рисуем его через кадр.
        if ((frameCounter / 5) % 2 == 0) {
          magicPlane->setX(bird->getX());
          // Совмещаем центр вращения магического спрайта с обычным.
          magicPlane->setY(bird->getY() + bird->getHeight() / 2 -
                           magicPlane->getHeight() / 2);
          drawRotated(magicPlane);
        }
      } else {
        drawRotated(bird);
      }

      drawHUD(hdcFrame, flightsOver, bird->isCrashed(),
              magicActive && !bird->isCrashed());

      hdc = hdcScreen;
      BitBlt(hdcScreen, 0, 0, bufW, bufH, hdcFrame, 0, 0, SRCCOPY);
      hdc = hdcFrame;
    } else {
      Sleep(1);
    }
  }

  // --------------------- ОСВОБОЖДЕНИЕ РЕСУРСОВ ---------------------
  delete bird;
  delete wreck;
  delete magicPlane;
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

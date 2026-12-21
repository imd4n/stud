/////////////////////
// Общие настройки //
/////////////////////
const int GAME_FPS = 60;

////////////////////////////////////
// Настройки игрового окна и поля //
////////////////////////////////////
const int windowX = 50;
const int windowY = 50;
const int windowH = 980;
const int windowW = 940;
const int playAreaTop = 0;
const int playAreaBottom = windowH;
const int playAreaLeft = 0;
const int playAreaRight = windowW;

//////////////////////////
// Настройки самолёта   //
//////////////////////////
const int planeX0 = playAreaLeft + (playAreaRight - playAreaLeft) / 2;

// Физика прыжка FlappyPlane: гравитация плюс импульс по нажатию W.
const double FLAP_IMPULSE = -9.0;
const double GRAVITY = 0.55;
const double MAX_FALL_SPEED = 11.0;
const int SIDE_SPEED = 5; // скорость бокового смещения A/D

//////////////////////
// Настройки домов  //
//////////////////////
const int TOWERS_NUM = 5;

const int MAGIC_DURATION_MS = 3000; // длительность бессмертия (мс)

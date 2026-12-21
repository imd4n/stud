#ifndef IPLANE_H
#define IPLANE_H

// Интерфейс рисунка самолёта: фюзеляж, крылья и хвост.
class IPlane {
public:
  virtual ~IPlane() = default;

  virtual void Fuselage(bool f) = 0;
  virtual void Wings(bool f) = 0;
  virtual void Hvost(bool f) = 0;
};

#endif

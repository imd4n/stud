#ifndef IPLANE_H
#define IPLANE_H

// Интерфейс рисунка самолёта: фюзеляж, крылья и хвост.
class IPlane {
public:
  virtual ~IPlane() = default;

  virtual void fuselage(bool f) = 0;
  virtual void wings(bool f) = 0;
  virtual void hvost(bool f) = 0;
};

#endif

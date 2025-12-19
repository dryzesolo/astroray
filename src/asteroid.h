#ifndef ASTEROID_H
#define ASTEROID_H

#include <FL/fl_draw.H>
#include "bullet.h"

class Asteroid {
public:
    Asteroid(int x, int y);

    void update();
    void draw() const;

    bool hit_by(const Bullet& b);
    bool is_destroyed() const { return hp <= 0; }

    int x() const { return ax; }
    int y() const { return ay; }
    int radius() const { return r; }

private:
    int ax;
    int ay;
    int r = 30;
    int speed = 4;
    int hp = 2;
};

#endif

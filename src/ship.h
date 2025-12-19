#ifndef SHIP_H
#define SHIP_H

#include <FL/fl_draw.H>
#include "bullet.h"

class Ship {
public:
    Ship(int win_w, int win_h, int zone_h);

    void move_left();
    void move_right();
    void draw() const;

    Bullet shoot() const;

    int x_center() const { return x; }
    int y_bottom() const { return y; }

private:
    int win_width;
    int win_height;
    int zone_height;

    int x;
    int y;
    int ship_width  = 60;
    int ship_height = 40;
    int speed       = 15;
};

#endif

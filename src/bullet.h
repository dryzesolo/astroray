#ifndef BULLET_H
#define BULLET_H

#include <FL/fl_draw.H>

class Bullet {
public:
    Bullet(int x, int y);

    void update();
    void draw() const;

    int x() const { return bx; }
    int y() const { return by; }
    bool is_alive() const { return alive; }
    void kill() { alive = false; }

private:
    int bx;
    int by;
    int speed = 18;
    bool alive = true;
};

#endif

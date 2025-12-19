#include "bullet.h"

Bullet::Bullet(int x, int y)
    : bx{x}, by{y}
{
}

void Bullet::update() {
    if (!alive) return;
    by -= speed;
    if (by < 0) {
        alive = false;
    }
}

void Bullet::draw() const {
    if (!alive) return;

    fl_color(255, 255, 0);
    fl_line_style(FL_SOLID, 4);
    fl_line(bx, by, bx, by - 25);
    fl_line_style(0);
}

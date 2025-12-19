#include "asteroid.h"
#include <cmath>

Asteroid::Asteroid(int x, int y)
    : ax{x}, ay{y}
{
}

void Asteroid::update() {
    ay += speed;
}

bool Asteroid::hit_by(const Bullet& b) {
    if (!b.is_alive()) return false;

    int dx = b.x() - ax;
    int dy = b.y() - ay;
    int d2 = dx*dx + dy*dy;
    if (d2 <= r * r) {
        hp--;
        return true;
    }
    return false;
}

void Asteroid::draw() const {
    fl_color(120, 120, 120);
    fl_pie(ax - r, ay - r, 2*r, 2*r, 0, 360);

    fl_color(90, 90, 90);
    fl_pie(ax - r/2, ay - r/2, r, r, 0, 360);

    fl_color(40, 40, 40);
    fl_pie(ax - r/3, ay, r/2, r/2, 0, 360);
}

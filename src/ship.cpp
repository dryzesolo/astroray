#include "ship.h"

Ship::Ship(int win_w, int win_h, int zone_h)
    : win_width{win_w}, win_height{win_h}, zone_height{zone_h}
{
    x = win_width / 2;
    y = win_height - 10;
}

void Ship::move_left() {
    x -= speed;
    if (x - ship_width / 2 < 0) {
        x = ship_width / 2;
    }
}

void Ship::move_right() {
    x += speed;
    if (x + ship_width / 2 > win_width) {
        x = win_width - ship_width / 2;
    }
}

void Ship::draw() const {
    fl_color(0, 200, 255);
    fl_begin_polygon();
    fl_vertex(x, y - ship_height);
    fl_vertex(x - ship_width / 2, y);
    fl_vertex(x + ship_width / 2, y);
    fl_end_polygon();

    fl_color(255, 255, 255);
    fl_begin_polygon();
    fl_vertex(x - 8, y - ship_height / 2);
    fl_vertex(x + 8, y - ship_height / 2);
    fl_vertex(x + 4, y - ship_height / 2 + 12);
    fl_vertex(x - 4, y - ship_height / 2 + 12);
    fl_end_polygon();

    fl_color(255, 150, 0);
    fl_begin_polygon();
    fl_vertex(x - 10, y);
    fl_vertex(x + 10, y);
    fl_vertex(x, y + 18);
    fl_end_polygon();
}

Bullet Ship::shoot() const {
    return Bullet(x, y - ship_height);
}

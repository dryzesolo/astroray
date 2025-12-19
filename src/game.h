#ifndef GAME_H
#define GAME_H

#include "Graph.h"
#include "Simple_window.h"
#include "ship.h"
#include "asteroid.h"
#include "bullet.h"
#include <vector>

enum class GameState {
    MENU,
    PLAYING,
    GAME_OVER
};

class Game {
public:
    static constexpr int win_width  = 1200;
    static constexpr int win_height = 800;
    static constexpr int zone_height = 120;

    Game(Graph_lib::Simple_window& win);

    void update();
    void draw();
    void on_key(int key);
    void start();
    void restart();

private:
    Graph_lib::Simple_window& win;
    GameState state = GameState::MENU;

    Ship ship;
    std::vector<Asteroid> asteroids;
    std::vector<Bullet> bullets;

    Graph_lib::Rectangle zone;
    int score = 0;
    int spawn_timer = 0;

    void spawn_asteroid();
    void update_playing();
    void draw_menu();
    void draw_game_over();
};

#endif

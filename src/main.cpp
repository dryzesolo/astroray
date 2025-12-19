#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <sstream>

#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include "Graph.h"
#include "Simple_window.h"
#include "ship.h"
#include "bullet.h"
#include "asteroid.h"

using namespace Graph_lib;

enum class GameState { MENU, PLAYING, GAME_OVER };

class GameWindow : public Simple_window {
public:
    GameWindow(Point xy, int w, int h, const std::string& title);

    int handle(int event) override;
    void draw() override;

private:
    Rectangle zone;
    Ship ship;
    std::vector<Bullet> bullets;
    std::vector<Asteroid> asteroids;

    std::vector<std::pair<int,int>> stars;

    int spawn_timer = 0;
    int score = 0;
    GameState state = GameState::MENU;

    void spawn_asteroid();
    void reset_game();
    void draw_background();
    void draw_hud();
    void draw_menu();
    void draw_game_over();

    static void timer_cb(void* userdata);
};

GameWindow::GameWindow(Point xy, int w, int h, const std::string& title)
    : Simple_window{xy, w, h, title},
      zone{Point{0, h - 120}, w, 120},
      ship{w, h, 120}
{
    zone.set_fill_color(Color::dark_blue);
    zone.set_color(Color::invisible);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    stars.clear();
    for (int i = 0; i < 180; ++i) {
        int sx = std::rand() % x_max();
        int sy = std::rand() % (y_max() - 150);
        stars.push_back({sx, sy});
    }

    reset_game();

    Fl::add_timeout(1.0 / 60.0, timer_cb, this);
    
}

void GameWindow::reset_game() {
    bullets.clear();
    asteroids.clear();
    spawn_timer = 0;
    score = 0;
    state = GameState::MENU;
}

int GameWindow::handle(int event) {
    if (event == FL_KEYDOWN) {
        int key = Fl::event_key();

        if (state == GameState::MENU) {
            if (key == FL_Enter) {
                state = GameState::PLAYING;
                return 1;
            }
        } else if (state == GameState::GAME_OVER) {
            if (key == FL_Enter) {
                reset_game();
                return 1;
            }
        } else if (state == GameState::PLAYING) {
            if (key == FL_Left) {
                ship.move_left();
                return 1;
            }
            if (key == FL_Right) {
                ship.move_right();
                return 1;
            }
        }
        return 1;
    }

    if (event == FL_PUSH) {
        if (state == GameState::PLAYING) {

            bullets.push_back(ship.shoot());
            return 1;
        }
        if (state == GameState::MENU) {
            state = GameState::PLAYING;
            return 1;
        }
    }

    return Simple_window::handle(event);
}


void GameWindow::spawn_asteroid() {
    int w = x_max();
    int x = 40 + std::rand() % (w - 80);
    asteroids.emplace_back(x, 0);
}

void GameWindow::draw_background() {
    fl_color(FL_BLACK);
    fl_rectf(0, 0, x_max(), y_max());

    fl_color(FL_GRAY);
    for (auto& s : stars) {
        fl_point(s.first, s.second);
    }
}

void GameWindow::draw_hud() {
    zone.draw();

    if (state == GameState::PLAYING) {
        std::ostringstream ss;
        ss << "Score: " << score;
        fl_color(FL_WHITE);
        fl_font(FL_HELVETICA, 18);
        fl_draw(ss.str().c_str(), 10, 20);
    }
}

void GameWindow::draw_menu() {
    fl_color(FL_WHITE);
    fl_font(FL_HELVETICA_BOLD, 40);
    fl_draw("ASTEROID SHOOTER", x_max()/2 - 200, y_max()/2 - 40);

    fl_font(FL_HELVETICA, 22);
    fl_draw("Left / Right - move   Space - shoot", x_max()/2 - 230, y_max()/2 + 10);
    fl_draw("Press Enter or Space to start",        x_max()/2 - 210, y_max()/2 + 45);
}

void GameWindow::draw_game_over() {
    fl_color(FL_RED);
    fl_font(FL_HELVETICA_BOLD, 40);
    fl_draw("GAME OVER", x_max()/2 - 130, y_max()/2 - 40);

    std::ostringstream ss;
    ss << "Score: " << score;
    fl_color(FL_WHITE);
    fl_font(FL_HELVETICA, 24);
    fl_draw(ss.str().c_str(), x_max()/2 - 60, y_max()/2 + 5);

    fl_font(FL_HELVETICA, 20);
    fl_draw("Press Enter or Space to restart", x_max()/2 - 210, y_max()/2 + 40);
}

void GameWindow::timer_cb(void* userdata) {
    auto* gw = static_cast<GameWindow*>(userdata);
    gw->redraw();
    Fl::repeat_timeout(1.0 / 60.0, timer_cb, userdata);
}

void GameWindow::draw() {
    Simple_window::draw();

    draw_background();

    if (state == GameState::PLAYING) {
        for (auto& b : bullets) b.update();

        for (auto& a : asteroids) {
            a.update();
            if (a.y() + a.radius() >= y_max() - 120) {
                state = GameState::GAME_OVER;
            }
        }

        for (auto& a : asteroids) {
            for (auto& b : bullets) {
                if (!b.is_alive()) continue;
                if (a.hit_by(b)) {
                    b.kill();
                    if (a.is_destroyed()) {
                        score += 10;
                    }
                }
            }
        }

        asteroids.erase(
            std::remove_if(asteroids.begin(), asteroids.end(),
                           [](const Asteroid& a){ return a.is_destroyed() || a.y() > 2000; }),
            asteroids.end());

        bullets.erase(
            std::remove_if(bullets.begin(), bullets.end(),
                           [](const Bullet& b){ return !b.is_alive(); }),
            bullets.end());

        spawn_timer++;
        if (spawn_timer > 40) {
            spawn_asteroid();
            spawn_timer = 0;
        }
    }

    draw_hud();
    ship.draw();
    for (auto& b : bullets)  b.draw();
    for (auto& a : asteroids) a.draw();

    if (state == GameState::MENU)          draw_menu();
    else if (state == GameState::GAME_OVER) draw_game_over();
}

int main()
try {
    GameWindow win{Point{100, 100}, 1200, 800, "Asteroid Game"};
    return gui_main();
}
catch (std::exception& e) {
    std::cerr << "Exception: " << e.what() << '\n';
    return 1;
}
catch (...) {
    std::cerr << "Unknown error\n";
    return 2;
}

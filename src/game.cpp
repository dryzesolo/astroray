#include "game.h"
#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include <cstdlib>
#include <ctime>
#include <sstream>

using namespace Graph_lib;

Game::Game(Simple_window& w)
    : win(w),
      ship(win_width, win_height, zone_height),
      zone(Point{0, win_height - zone_height}, win_width, zone_height)
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    zone.set_fill_color(Color::dark_blue);
    zone.set_color(Color::invisible);
}

void Game::start() {
    state = GameState::PLAYING;
    score = 0;
    asteroids.clear();
    bullets.clear();
}

void Game::restart() {
    start();
}

void Game::on_key(int key) {
    if (state == GameState::MENU) {
        if (key == FL_Enter || key == ' ') start();
        return;
    }
    if (state == GameState::GAME_OVER) {
        if (key == FL_Enter || key == ' ') restart();
        return;
    }

    if (key == FL_Left)  ship.move_left();
    if (key == FL_Right) ship.move_right();
    if (key == ' ') {
        bullets.push_back(ship.shoot());
    }
}

void Game::update() {
    switch (state) {
    case GameState::MENU:
        break;
    case GameState::PLAYING:
        update_playing();
        break;
    case GameState::GAME_OVER:
        break;
    }
}

void Game::update_playing() {
    for (auto& a : asteroids) {
        a.update();
        if (a.y() + a.radius() >= win_height - zone_height) {
            state = GameState::GAME_OVER;
        }
    }

    for (auto& b : bullets) {
        b.update();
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
                       [](const Asteroid& a){ return a.is_destroyed() || a.y() > win_height; }),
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

void Game::spawn_asteroid() {
    int x = 40 + std::rand() % (win_width - 80);
    asteroids.emplace_back(x, 0);
}

void Game::draw_menu() {
    fl_color(FL_WHITE);
    fl_font(FL_HELVETICA_BOLD, 36);
    fl_draw("ASTEROID GAME", win_width/2 - 150, win_height/2 - 40);
    fl_font(FL_HELVETICA, 20);
    fl_draw("Press Enter or Space to Start", win_width/2 - 190, win_height/2 + 10);
}

void Game::draw_game_over() {
    fl_color(FL_RED);
    fl_font(FL_HELVETICA_BOLD, 40);
    fl_draw("GAME OVER", win_width/2 - 130, win_height/2 - 40);

    std::ostringstream ss;
    ss << "Score: " << score;
    fl_color(FL_WHITE);
    fl_font(FL_HELVETICA, 24);
    fl_draw(ss.str().c_str(), win_width/2 - 70, win_height/2 + 10);

    fl_draw("Press Enter or Space to Restart", win_width/2 - 210, win_height/2 + 50);
}

void Game::draw() {
    fl_color(FL_BLACK);
    fl_rectf(0, 0, win_width, win_height);

    fl_color(FL_DARK3);
    for (int i = 0; i < 150; ++i) {
        int x = std::rand() % win_width;
        int y = std::rand() % (win_height - zone_height - 20);
        fl_point(x, y);
    }

    zone.draw();

    ship.draw();

    for (auto& b : bullets) b.draw();

    for (auto& a : asteroids) a.draw();

    if (state == GameState::PLAYING) {
        std::ostringstream ss;
        ss << "Score: " << score;
        fl_color(FL_WHITE);
        fl_font(FL_HELVETICA, 18);
        fl_draw(ss.str().c_str(), 10, 20);
    }

    if (state == GameState::MENU)      draw_menu();
    else if (state == GameState::GAME_OVER) draw_game_over();
}


#include "game_manager.h"
#include "player.h"
#include "projectile.h"
#include "screen_flash.h"
#include "victory_effect.h"
#include "health_orb.h"
#include "shield_orb.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/theme_db.hpp>
#include <godot_cpp/classes/font.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/audio_stream_player.hpp>
#include <godot_cpp/classes/audio_stream.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/variant/array.hpp>

using namespace godot;

GameManager::GameManager() {
}

GameManager::~GameManager() {
}

void GameManager::_bind_methods() {
    ClassDB::bind_method(D_METHOD("check_winner"), &GameManager::check_winner);
    ClassDB::bind_method(D_METHOD("restart_game"), &GameManager::restart_game);
    ClassDB::bind_method(D_METHOD("return_to_main_menu"), &GameManager::return_to_main_menu);
    ClassDB::bind_method(D_METHOD("flash_screen", "color"), &GameManager::flash_screen);
    ClassDB::bind_method(D_METHOD("show_victory", "text", "color"), &GameManager::show_victory);
}

void GameManager::_ready() {
    player1 = Object::cast_to<Player>(get_parent()->get_node_or_null("Player"));
    player2 = Object::cast_to<Player>(get_parent()->get_node_or_null("Player2"));

    if (player1 == nullptr || player2 == nullptr) {
        UtilityFunctions::printerr("GAME MANAGER: Player tidak ditemukan!");
        return;
    }

    Vector2 screen_size = get_viewport_rect().size;

    player1->set_position(Vector2(screen_size.x * 0.25f, screen_size.y * 0.5f));
    player2->set_position(Vector2(screen_size.x * 0.75f, screen_size.y * 0.5f));

    screen_flash = memnew(ScreenFlash);
    add_child(screen_flash);

    // PLAY AGAIN BUTTON
    play_again_button = memnew(Button);
    play_again_button->set_text("PLAY AGAIN");
    play_again_button->set_size(Vector2(200, 55));
    play_again_button->set_visible(false);
    add_child(play_again_button);

    play_again_button->connect(
        "pressed",
        Callable(this, "restart_game")
    );

    // BACK TO MAIN MENU BUTTON
    back_to_menu_button = memnew(Button);
    back_to_menu_button->set_text("BACK TO MAIN MENU");
    back_to_menu_button->set_size(Vector2(200, 55));
    back_to_menu_button->set_visible(false);
    add_child(back_to_menu_button);

    back_to_menu_button->connect(
        "pressed",
        Callable(this, "return_to_main_menu")
    );

    // VICTORY SOUND
    victory_audio = memnew(AudioStreamPlayer);
    add_child(victory_audio);

    Ref<AudioStream> victory_sound =
        ResourceLoader::get_singleton()->load("res://audio/victory.wav");

    if (victory_sound.is_valid()) {
        victory_audio->set_stream(victory_sound);
        victory_audio->set_volume_db(-5.0f);
    }

    // BACKGROUND MUSIC
    background_audio = memnew(AudioStreamPlayer);
    add_child(background_audio);

    Ref<AudioStream> background_sound =
        ResourceLoader::get_singleton()->load("res://audio/background.wav");

    if (background_sound.is_valid()) {
        background_audio->set_stream(background_sound);
        background_audio->set_volume_db(-18.0f);
        background_audio->play();
    }

    match_time = round_duration;
    health_orb_timer = 0.0f;
    shield_orb_timer = 0.0f;

    update_button_positions();

    UtilityFunctions::print("HEALTH ORB SYSTEM AKTIF!");
    UtilityFunctions::print("SHIELD ORB SYSTEM AKTIF!");
    UtilityFunctions::print("NEON CYBER HUD AKTIF!");
    UtilityFunctions::print("SOUND SYSTEM AKTIF!");

    queue_redraw();
}

void GameManager::update_button_positions() {
    if (play_again_button == nullptr || back_to_menu_button == nullptr) {
        return;
    }

    Vector2 screen_size = get_viewport_rect().size;

    float panel_width = 500.0f;
    float button_width = 200.0f;
    float button_gap = 20.0f;

    float panel_x = (screen_size.x - panel_width) / 2.0f;
    float start_x = panel_x + (panel_width - (button_width * 2.0f + button_gap)) / 2.0f;

    float button_y = 390.0f;

    play_again_button->set_position(Vector2(start_x, button_y));
    back_to_menu_button->set_position(Vector2(start_x + button_width + button_gap, button_y));
}

void GameManager::_process(double delta) {
    update_button_positions();

    if (!game_over && timer_running) {
        match_time -= float(delta);

        if (match_time <= 0.0f) {
            match_time = 0.0f;

            if (player1->get_health() > player2->get_health()) {
                winner_text = "PLAYER 1 WINS!";
                player1_score++;
                show_victory(winner_text, Color(0.0f, 0.85f, 1.0f));
            }
            else if (player2->get_health() > player1->get_health()) {
                winner_text = "PLAYER 2 WINS!";
                player2_score++;
                show_victory(winner_text, Color(1.0f, 0.2f, 0.65f));
            }
            else {
                winner_text = "DRAW!";
                show_victory(winner_text, Color(1.0f, 0.85f, 0.2f));
            }

            game_over = true;
            timer_running = false;

            play_again_button->set_visible(true);
            back_to_menu_button->set_visible(true);

            clear_health_orb();
            clear_shield_orb();
        }
    }

    if (!game_over) {
        if (health_orb == nullptr) {
            health_orb_timer += float(delta);

            if (health_orb_timer >= health_orb_interval) {
                spawn_health_orb();
            }
        }
        else if (health_orb->is_queued_for_deletion()) {
            health_orb = nullptr;
            health_orb_timer = 0.0f;
        }
    }

    if (!game_over) {
        if (shield_orb == nullptr) {
            shield_orb_timer += float(delta);

            if (shield_orb_timer >= shield_orb_interval) {
                spawn_shield_orb();
            }
        }
        else if (shield_orb->is_queued_for_deletion()) {
            shield_orb = nullptr;
            shield_orb_timer = 0.0f;
        }
    }

    if (!game_over) {
        check_winner();
    }

    queue_redraw();
}

void GameManager::spawn_health_orb() {
    if (health_orb != nullptr || game_over) {
        return;
    }

    Vector2 screen_size = get_viewport_rect().size;

    health_orb = memnew(HealthOrb);

    float middle = screen_size.x * 0.5f;
    float x;
    float y = UtilityFunctions::randf_range(
        150.0f,
        MAX(155.0f, screen_size.y - 60.0f)
    );

    if (UtilityFunctions::randf() < 0.5f) {
        x = UtilityFunctions::randf_range(80.0f, MAX(85.0f, middle - 70.0f));
    }
    else {
        x = UtilityFunctions::randf_range(
            MIN(screen_size.x - 80.0f, middle + 70.0f),
            MAX(85.0f, screen_size.x - 80.0f)
        );
    }

    health_orb->set_position(Vector2(x, y));
    get_parent()->add_child(health_orb);

    health_orb_timer = 0.0f;
    UtilityFunctions::print("HEALTH ORB MUNCUL!");
}

void GameManager::clear_health_orb() {
    if (health_orb != nullptr) {
        health_orb->queue_free();
        health_orb = nullptr;
    }

    health_orb_timer = 0.0f;
}

void GameManager::spawn_shield_orb() {
    if (shield_orb != nullptr || game_over) {
        return;
    }

    Vector2 screen_size = get_viewport_rect().size;

    shield_orb = memnew(ShieldOrb);

    float middle = screen_size.x * 0.5f;
    float x;
    float y = UtilityFunctions::randf_range(
        150.0f,
        MAX(155.0f, screen_size.y - 60.0f)
    );

    if (UtilityFunctions::randf() < 0.5f) {
        x = UtilityFunctions::randf_range(80.0f, MAX(85.0f, middle - 70.0f));
    }
    else {
        x = UtilityFunctions::randf_range(
            MIN(screen_size.x - 80.0f, middle + 70.0f),
            MAX(85.0f, screen_size.x - 80.0f)
        );
    }

    shield_orb->set_position(Vector2(x, y));
    get_parent()->add_child(shield_orb);

    shield_orb_timer = 0.0f;
    UtilityFunctions::print("SHIELD ORB MUNCUL!");
}

void GameManager::clear_shield_orb() {
    if (shield_orb != nullptr) {
        shield_orb->queue_free();
        shield_orb = nullptr;
    }

    shield_orb_timer = 0.0f;
}

void GameManager::check_winner() {
    if (player1 == nullptr || player2 == nullptr) {
        return;
    }

    if (!player1->is_alive()) {
        game_over = true;
        timer_running = false;

        winner_text = "PLAYER 2 WINS!";
        player2_score++;

        show_victory(winner_text, Color(1.0f, 0.2f, 0.65f));
    }
    else if (!player2->is_alive()) {
        game_over = true;
        timer_running = false;

        winner_text = "PLAYER 1 WINS!";
        player1_score++;

        show_victory(winner_text, Color(0.0f, 0.85f, 1.0f));
    }

    if (game_over) {
        clear_health_orb();
        clear_shield_orb();

        play_again_button->set_visible(true);
        back_to_menu_button->set_visible(true);

        queue_redraw();
    }
}

void GameManager::show_victory(String text, Color color) {
    if (victory_effect != nullptr) {
        victory_effect->queue_free();
        victory_effect = nullptr;
    }

    if (victory_audio != nullptr && victory_audio->get_stream().is_valid()) {
        victory_audio->stop();
        victory_audio->play();
    }

    victory_effect = memnew(VictoryEffect);
    add_child(victory_effect);
    victory_effect->play_victory(text, color);
}

String GameManager::format_time() const {
    int total_seconds = MAX(0, int(match_time));

    int minutes = total_seconds / 60;
    int seconds = total_seconds % 60;

    String minute_text =
        (minutes < 10 ? "0" : "") +
        String::num_int64(minutes);

    String second_text =
        (seconds < 10 ? "0" : "") +
        String::num_int64(seconds);

    return minute_text + ":" + second_text;
}

void GameManager::restart_game() {
    if (player1 == nullptr || player2 == nullptr) {
        return;
    }

    clear_health_orb();
    clear_shield_orb();

    player1->clear_shield();
    player2->clear_shield();

    Array children = get_parent()->get_children();

    for (int i = 0; i < children.size(); i++) {
        Node *node = Object::cast_to<Node>(children[i]);

        if (Object::cast_to<Projectile>(node) != nullptr) {
            node->queue_free();
        }
    }

    Vector2 screen_size = get_viewport_rect().size;

    player1->set_health(player1->get_max_health());
    player2->set_health(player2->get_max_health());

    player1->set_position(Vector2(screen_size.x * 0.25f, screen_size.y * 0.5f));
    player2->set_position(Vector2(screen_size.x * 0.75f, screen_size.y * 0.5f));

    player1->set_velocity(Vector2(0, 0));
    player2->set_velocity(Vector2(0, 0));

    match_time = round_duration;
    health_orb_timer = 0.0f;
    shield_orb_timer = 0.0f;

    game_over = false;
    timer_running = true;
    winner_text = "";

    play_again_button->set_visible(false);
    back_to_menu_button->set_visible(false);

    if (victory_effect != nullptr) {
        victory_effect->queue_free();
        victory_effect = nullptr;
    }

    if (victory_audio != nullptr) {
        victory_audio->stop();
    }

    update_button_positions();
    queue_redraw();
}

void GameManager::return_to_main_menu() {
    if (background_audio != nullptr) {
        background_audio->stop();
    }

    get_tree()->change_scene_to_file("res://scenes/main_menu.tscn");
}

void GameManager::flash_screen(Color color) {
    if (screen_flash != nullptr) {
        screen_flash->play_flash(color);
    }
}

void GameManager::_draw() {
    Vector2 screen_size = get_viewport_rect().size;

    Ref<Font> font =
        ThemeDB::get_singleton()->get_fallback_font();

    if (font.is_null()) {
        return;
    }

    const Color cyan(0.05f, 0.85f, 1.0f);
    const Color pink(1.0f, 0.2f, 0.65f);
    const Color dark(0.015f, 0.025f, 0.09f, 0.96f);
    const Color bar_bg(0.08f, 0.12f, 0.20f);

    // TOP HUD
    draw_rect(Rect2(0, 0, screen_size.x, 100), dark);
    draw_rect(Rect2(0, 0, screen_size.x, 3), Color(0.0f, 0.65f, 1.0f, 0.9f));
    draw_rect(Rect2(0, 97, screen_size.x, 3), Color(0.0f, 0.65f, 1.0f, 0.7f));

    // PLAYER 1 HUD
    if (player1 != nullptr) {
        float ratio = float(player1->get_health()) /
            MAX(1.0f, float(player1->get_max_health()));

        ratio = MAX(0.0f, MIN(1.0f, ratio));

        float hp_width = 280.0f * ratio;

        draw_string(font, Vector2(55, 28), "PLAYER 1",
            HORIZONTAL_ALIGNMENT_LEFT, -1, 19, cyan);

        draw_rect(Rect2(55, 40, 280, 19), bar_bg);
        draw_rect(Rect2(55, 43, hp_width, 13), cyan);
        draw_rect(Rect2(55, 40, 280, 19), cyan, false, 2.0f);

        draw_string(font, Vector2(55, 81),
            "HP: " + String::num_int64(player1->get_health()) +
            " / " + String::num_int64(player1->get_max_health()),
            HORIZONTAL_ALIGNMENT_LEFT, -1, 15, Color(0.65f, 0.9f, 1.0f));

        draw_string(font, Vector2(220, 81),
            "WINS: " + String::num_int64(player1_score),
            HORIZONTAL_ALIGNMENT_LEFT, -1, 15, cyan);
    }

    // PLAYER 2 HUD
    if (player2 != nullptr) {
        float ratio = float(player2->get_health()) /
            MAX(1.0f, float(player2->get_max_health()));

        ratio = MAX(0.0f, MIN(1.0f, ratio));

        float hp_width = 280.0f * ratio;
        float hp_x = screen_size.x - 335.0f;

        draw_string(font, Vector2(screen_size.x - 155, 28), "PLAYER 2",
            HORIZONTAL_ALIGNMENT_LEFT, -1, 19, pink);

        draw_rect(Rect2(hp_x, 40, 280, 19), bar_bg);
        draw_rect(Rect2(hp_x, 43, hp_width, 13), pink);
        draw_rect(Rect2(hp_x, 40, 280, 19), pink, false, 2.0f);

        draw_string(font, Vector2(hp_x, 81),
            "HP: " + String::num_int64(player2->get_health()) +
            " / " + String::num_int64(player2->get_max_health()),
            HORIZONTAL_ALIGNMENT_LEFT, -1, 15, Color(1.0f, 0.7f, 0.85f));

        draw_string(font, Vector2(screen_size.x - 115, 81),
            "WINS: " + String::num_int64(player2_score),
            HORIZONTAL_ALIGNMENT_LEFT, -1, 15, pink);
    }

    // CENTER TIMER
    float center_x = screen_size.x / 2.0f;

    draw_rect(Rect2(center_x - 76, 10, 152, 72),
        Color(0.0f, 0.65f, 1.0f, 0.12f));

    draw_rect(Rect2(center_x - 68, 14, 136, 62),
        Color(0.035f, 0.07f, 0.16f, 1.0f));

    draw_rect(Rect2(center_x - 68, 14, 136, 62),
        Color(0.15f, 0.65f, 1.0f, 0.9f), false, 2.0f);

    draw_string(font, Vector2(center_x - 22, 32), "TIME",
        HORIZONTAL_ALIGNMENT_LEFT, -1, 12, Color(0.5f, 0.8f, 1.0f));

    Color timer_color = Color(1.0f, 1.0f, 1.0f);

    if (match_time <= 10.0f) {
        timer_color = Color(1.0f, 0.25f, 0.25f);
    }

    draw_string(font, Vector2(center_x - 34, 62), format_time(),
        HORIZONTAL_ALIGNMENT_LEFT, -1, 25, timer_color);

    // MATCH RESULTS
    if (game_over) {
        float panel_x = center_x - 250.0f;
        float panel_y = 155.0f;

        draw_rect(Rect2(panel_x - 5, panel_y - 5, 510, 320),
            Color(0.0f, 0.65f, 1.0f, 0.12f));

        draw_rect(Rect2(panel_x, panel_y, 500, 310),
            Color(0.015f, 0.025f, 0.09f, 0.98f));

        draw_rect(Rect2(panel_x, panel_y, 500, 310), cyan, false, 3.0f);
        draw_rect(Rect2(panel_x, panel_y, 500, 5), cyan);

        draw_string(font, Vector2(panel_x, panel_y + 55), "MATCH RESULTS",
            HORIZONTAL_ALIGNMENT_CENTER, 500, 30, Color(1.0f, 1.0f, 1.0f));

        Color winner_color = Color(1.0f, 0.85f, 0.2f);

        if (winner_text == "PLAYER 1 WINS!") {
            winner_color = cyan;
        }
        else if (winner_text == "PLAYER 2 WINS!") {
            winner_color = pink;
        }

        draw_string(font, Vector2(panel_x, panel_y + 110), winner_text,
            HORIZONTAL_ALIGNMENT_CENTER, 500, 32, winner_color);

        draw_rect(Rect2(panel_x + 55, panel_y + 135, 390, 2),
            Color(0.2f, 0.35f, 0.55f));

        draw_string(font, Vector2(panel_x + 65, panel_y + 185), "PLAYER 1",
            HORIZONTAL_ALIGNMENT_LEFT, -1, 20, cyan);

        draw_string(font, Vector2(panel_x + 350, panel_y + 185),
            String::num_int64(player1_score),
            HORIZONTAL_ALIGNMENT_RIGHT, 70, 24, Color(1.0f, 1.0f, 1.0f));

        draw_string(font, Vector2(panel_x + 65, panel_y + 225), "PLAYER 2",
            HORIZONTAL_ALIGNMENT_LEFT, -1, 20, pink);

        draw_string(font, Vector2(panel_x + 350, panel_y + 225),
            String::num_int64(player2_score),
            HORIZONTAL_ALIGNMENT_RIGHT, 70, 24, Color(1.0f, 1.0f, 1.0f));

        draw_rect(Rect2(panel_x, panel_y + 305, 500, 5), pink);
    }
}


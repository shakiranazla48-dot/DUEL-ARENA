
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
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/classes/node.hpp>

using namespace godot;

// =====================================
// CONSTRUCTOR
// =====================================

GameManager::GameManager() {
}

GameManager::~GameManager() {
}

// =====================================
// BIND METHODS
// =====================================

void GameManager::_bind_methods() {

    ClassDB::bind_method(
        D_METHOD("check_winner"),
        &GameManager::check_winner
    );

    ClassDB::bind_method(
        D_METHOD("restart_game"),
        &GameManager::restart_game
    );

    ClassDB::bind_method(
        D_METHOD("flash_screen", "color"),
        &GameManager::flash_screen
    );

    ClassDB::bind_method(
        D_METHOD("show_victory", "text", "color"),
        &GameManager::show_victory
    );
}

// =====================================
// READY
// =====================================

void GameManager::_ready() {

    player1 = Object::cast_to<Player>(
        get_parent()->get_node_or_null("Player")
    );

    player2 = Object::cast_to<Player>(
        get_parent()->get_node_or_null("Player2")
    );

    if (player1 == nullptr || player2 == nullptr) {

        UtilityFunctions::printerr(
            "GAME MANAGER: Player tidak ditemukan!"
        );

        return;
    }

    // SCREEN FLASH
    screen_flash = memnew(ScreenFlash);
    add_child(screen_flash);

    // PLAY AGAIN BUTTON
    play_again_button = memnew(Button);

    play_again_button->set_text("PLAY AGAIN");
    play_again_button->set_position(Vector2(400, 390));
    play_again_button->set_size(Vector2(200, 55));
    play_again_button->set_visible(false);

    add_child(play_again_button);

    play_again_button->connect(
        "pressed",
        Callable(this, "restart_game")
    );

    // INITIAL TIMER
    match_time = round_duration;

    // RESET POWER-UP TIMERS
    health_orb_timer = 0.0f;
    shield_orb_timer = 0.0f;

    UtilityFunctions::print("HEALTH ORB SYSTEM AKTIF!");
    UtilityFunctions::print("SHIELD ORB SYSTEM AKTIF!");
    UtilityFunctions::print("NEON CYBER HUD AKTIF!");

    queue_redraw();
}

// =====================================
// PROCESS
// =====================================

void GameManager::_process(double delta) {

    // =================================
    // MATCH TIMER
    // =================================

    if (!game_over && timer_running) {

        match_time -= float(delta);

        if (match_time <= 0.0f) {

            match_time = 0.0f;

            if (player1->get_health() > player2->get_health()) {

                winner_text = "PLAYER 1 WINS!";
                player1_score++;

                show_victory(
                    winner_text,
                    Color(0.0f, 0.85f, 1.0f)
                );
            }
            else if (player2->get_health() > player1->get_health()) {

                winner_text = "PLAYER 2 WINS!";
                player2_score++;

                show_victory(
                    winner_text,
                    Color(1.0f, 0.2f, 0.65f)
                );
            }
            else {

                winner_text = "DRAW!";

                show_victory(
                    winner_text,
                    Color(1.0f, 0.85f, 0.2f)
                );
            }

            game_over = true;
            timer_running = false;

            play_again_button->set_visible(true);

            clear_health_orb();
            clear_shield_orb();
        }
    }

    // =================================
    // HEALTH ORB SPAWNING
    // =================================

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

    // =================================
    // SHIELD ORB SPAWNING
    // =================================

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

    // =================================
    // CHECK WINNER
    // =================================

    if (!game_over) {
        check_winner();
    }

    // UPDATE HUD
    queue_redraw();
}

// =====================================
// SPAWN HEALTH ORB
// =====================================

void GameManager::spawn_health_orb() {

    if (health_orb != nullptr || game_over) {
        return;
    }

    health_orb = memnew(HealthOrb);

    float x;

    float y = UtilityFunctions::randf_range(
        130.0,
        540.0
    );

    if (UtilityFunctions::randf() < 0.5) {

        x = UtilityFunctions::randf_range(
            80.0,
            430.0
        );
    }
    else {

        x = UtilityFunctions::randf_range(
            570.0,
            920.0
        );
    }

    health_orb->set_position(Vector2(x, y));

    get_parent()->add_child(health_orb);

    health_orb_timer = 0.0f;

    UtilityFunctions::print("HEALTH ORB MUNCUL!");
}

// =====================================
// CLEAR HEALTH ORB
// =====================================

void GameManager::clear_health_orb() {

    if (health_orb != nullptr) {

        health_orb->queue_free();
        health_orb = nullptr;
    }

    health_orb_timer = 0.0f;
}

// =====================================
// SPAWN SHIELD ORB
// =====================================

void GameManager::spawn_shield_orb() {

    if (shield_orb != nullptr || game_over) {
        return;
    }

    shield_orb = memnew(ShieldOrb);

    float x;

    float y = UtilityFunctions::randf_range(
        130.0,
        540.0
    );

    if (UtilityFunctions::randf() < 0.5f) {

        x = UtilityFunctions::randf_range(
            80.0,
            430.0
        );
    }
    else {

        x = UtilityFunctions::randf_range(
            570.0,
            920.0
        );
    }

    shield_orb->set_position(Vector2(x, y));

    get_parent()->add_child(shield_orb);

    shield_orb_timer = 0.0f;

    UtilityFunctions::print("SHIELD ORB MUNCUL!");
}

// =====================================
// CLEAR SHIELD ORB
// =====================================

void GameManager::clear_shield_orb() {

    if (shield_orb != nullptr) {

        shield_orb->queue_free();
        shield_orb = nullptr;
    }

    shield_orb_timer = 0.0f;
}

// =====================================
// CHECK WINNER
// =====================================

void GameManager::check_winner() {

    if (player1 == nullptr || player2 == nullptr) {
        return;
    }

    if (!player1->is_alive()) {

        game_over = true;
        timer_running = false;

        winner_text = "PLAYER 2 WINS!";
        player2_score++;

        show_victory(
            winner_text,
            Color(1.0f, 0.2f, 0.65f)
        );
    }
    else if (!player2->is_alive()) {

        game_over = true;
        timer_running = false;

        winner_text = "PLAYER 1 WINS!";
        player1_score++;

        show_victory(
            winner_text,
            Color(0.0f, 0.85f, 1.0f)
        );
    }

    if (game_over) {

        clear_health_orb();
        clear_shield_orb();

        play_again_button->set_visible(true);

        queue_redraw();
    }
}

// =====================================
// VICTORY EFFECT
// =====================================

void GameManager::show_victory(
    String text,
    Color color
) {

    if (victory_effect != nullptr) {

        victory_effect->queue_free();
        victory_effect = nullptr;
    }

    victory_effect = memnew(VictoryEffect);

    add_child(victory_effect);

    victory_effect->play_victory(
        text,
        color
    );
}

// =====================================
// FORMAT TIME
// =====================================

String GameManager::format_time() const {

    int total_seconds = MAX(
        0,
        int(match_time)
    );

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

// =====================================
// RESTART GAME
// =====================================

void GameManager::restart_game() {

    if (player1 == nullptr || player2 == nullptr) {
        return;
    }

    // CLEAR ALL POWER-UPS
    clear_health_orb();
    clear_shield_orb();

    // CLEAR ACTIVE SHIELDS
    player1->clear_shield();
    player2->clear_shield();

    // CLEAR PROJECTILES
    Array children = get_parent()->get_children();

    for (int i = 0; i < children.size(); i++) {

        Node *node = Object::cast_to<Node>(
            children[i]
        );

        if (Object::cast_to<Projectile>(node) != nullptr) {
            node->queue_free();
        }
    }

    // RESET PLAYER HEALTH
    player1->set_health(
        player1->get_max_health()
    );

    player2->set_health(
        player2->get_max_health()
    );

    // RESET PLAYER POSITIONS
    player1->set_position(
        Vector2(250, 300)
    );

    player2->set_position(
        Vector2(750, 300)
    );

    // RESET VELOCITY
    player1->set_velocity(
        Vector2(0, 0)
    );

    player2->set_velocity(
        Vector2(0, 0)
    );

    // RESET TIMERS
    match_time = round_duration;

    health_orb_timer = 0.0f;
    shield_orb_timer = 0.0f;

    // RESET GAME STATE
    game_over = false;
    timer_running = true;
    winner_text = "";

    play_again_button->set_visible(false);

    if (victory_effect != nullptr) {

        victory_effect->queue_free();
        victory_effect = nullptr;
    }

    queue_redraw();
}

// =====================================
// SCREEN FLASH
// =====================================

void GameManager::flash_screen(Color color) {

    if (screen_flash != nullptr) {
        screen_flash->play_flash(color);
    }
}

// =====================================
// DRAW NEON CYBER HUD
// =====================================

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

    // =================================
    // TOP HUD BACKGROUND
    // =================================

    draw_rect(
        Rect2(0, 0, screen_size.x, 100),
        dark
    );

    // Top neon border
    draw_rect(
        Rect2(0, 0, screen_size.x, 3),
        Color(0.0f, 0.65f, 1.0f, 0.9f)
    );

    // Bottom neon border
    draw_rect(
        Rect2(0, 97, screen_size.x, 3),
        Color(0.0f, 0.65f, 1.0f, 0.7f)
    );

    // =================================
    // PLAYER 1 HUD
    // =================================

    if (player1 != nullptr) {

        float max_hp = float(player1->get_max_health());

        float ratio = 0.0f;

        if (max_hp > 0.0f) {
            ratio = float(player1->get_health()) / max_hp;
        }

        ratio = MAX(0.0f, MIN(1.0f, ratio));

        float hp_width = 280.0f * ratio;

        // Player name
        draw_string(
            font,
            Vector2(55, 28),
            "PLAYER 1",
            HORIZONTAL_ALIGNMENT_LEFT,
            -1,
            19,
            cyan
        );

        // HP background
        draw_rect(
            Rect2(55, 40, 280, 19),
            bar_bg
        );

        // HP glow
        draw_rect(
            Rect2(55, 40, hp_width, 19),
            Color(0.0f, 0.65f, 1.0f, 0.25f)
        );

        // Main HP bar
        draw_rect(
            Rect2(55, 43, hp_width, 13),
            cyan
        );

        // HP border
        draw_rect(
            Rect2(55, 40, 280, 19),
            Color(0.2f, 0.85f, 1.0f, 0.9f),
            false,
            2.0f
        );

        // HP number
        draw_string(
            font,
            Vector2(55, 81),
            "HP: " +
            String::num_int64(player1->get_health()) +
            " / " +
            String::num_int64(player1->get_max_health()),
            HORIZONTAL_ALIGNMENT_LEFT,
            -1,
            15,
            Color(0.65f, 0.9f, 1.0f)
        );

        // Wins
        draw_string(
            font,
            Vector2(220, 81),
            "WINS: " + String::num_int64(player1_score),
            HORIZONTAL_ALIGNMENT_LEFT,
            -1,
            15,
            cyan
        );
    }

    // =================================
    // PLAYER 2 HUD
    // =================================

    if (player2 != nullptr) {

        float max_hp = float(player2->get_max_health());

        float ratio = 0.0f;

        if (max_hp > 0.0f) {
            ratio = float(player2->get_health()) / max_hp;
        }

        ratio = MAX(0.0f, MIN(1.0f, ratio));

        float hp_width = 280.0f * ratio;
        float hp_x = screen_size.x - 335.0f;

        // Player name
        draw_string(
            font,
            Vector2(screen_size.x - 155, 28),
            "PLAYER 2",
            HORIZONTAL_ALIGNMENT_LEFT,
            -1,
            19,
            pink
        );

        // HP background
        draw_rect(
            Rect2(hp_x, 40, 280, 19),
            bar_bg
        );

        // HP glow
        draw_rect(
            Rect2(hp_x, 40, hp_width, 19),
            Color(1.0f, 0.1f, 0.5f, 0.25f)
        );

        // Main HP bar
        draw_rect(
            Rect2(hp_x, 43, hp_width, 13),
            pink
        );

        // HP border
        draw_rect(
            Rect2(hp_x, 40, 280, 19),
            Color(1.0f, 0.4f, 0.75f, 0.9f),
            false,
            2.0f
        );

        // HP number
        draw_string(
            font,
            Vector2(hp_x, 81),
            "HP: " +
            String::num_int64(player2->get_health()) +
            " / " +
            String::num_int64(player2->get_max_health()),
            HORIZONTAL_ALIGNMENT_LEFT,
            -1,
            15,
            Color(1.0f, 0.7f, 0.85f)
        );

        // Wins
        draw_string(
            font,
            Vector2(screen_size.x - 115, 81),
            "WINS: " + String::num_int64(player2_score),
            HORIZONTAL_ALIGNMENT_LEFT,
            -1,
            15,
            pink
        );
    }

    // =================================
    // CENTER MATCH TIMER
    // =================================

    float center_x = screen_size.x / 2.0f;

    // Timer outer glow
    draw_rect(
        Rect2(center_x - 76, 10, 152, 72),
        Color(0.0f, 0.65f, 1.0f, 0.12f)
    );

    // Timer panel
    draw_rect(
        Rect2(center_x - 68, 14, 136, 62),
        Color(0.035f, 0.07f, 0.16f, 1.0f)
    );

    // Timer border
    draw_rect(
        Rect2(center_x - 68, 14, 136, 62),
        Color(0.15f, 0.65f, 1.0f, 0.9f),
        false,
        2.0f
    );

    // TIME label
    draw_string(
        font,
        Vector2(center_x - 22, 32),
        "TIME",
        HORIZONTAL_ALIGNMENT_LEFT,
        -1,
        12,
        Color(0.5f, 0.8f, 1.0f)
    );

    // Timer color
    Color timer_color = Color(1.0f, 1.0f, 1.0f);

    if (match_time <= 10.0f) {
        timer_color = Color(1.0f, 0.25f, 0.25f);
    }

    // Timer value
    draw_string(
        font,
        Vector2(center_x - 34, 62),
        format_time(),
        HORIZONTAL_ALIGNMENT_LEFT,
        -1,
        25,
        timer_color
    );

    // =================================
    // MATCH RESULTS
    // =================================

    if (game_over) {

        float panel_x =
            screen_size.x / 2.0f - 250.0f;

        float panel_y = 155.0f;

        // Panel glow
        draw_rect(
            Rect2(panel_x - 5, panel_y - 5, 510, 320),
            Color(0.0f, 0.65f, 1.0f, 0.12f)
        );

        // Main panel
        draw_rect(
            Rect2(panel_x, panel_y, 500, 310),
            Color(0.015f, 0.025f, 0.09f, 0.98f)
        );

        // Panel border
        draw_rect(
            Rect2(panel_x, panel_y, 500, 310),
            cyan,
            false,
            3.0f
        );

        // Top neon line
        draw_rect(
            Rect2(panel_x, panel_y, 500, 5),
            cyan
        );

        // Title
        draw_string(
            font,
            Vector2(panel_x, panel_y + 55),
            "MATCH RESULTS",
            HORIZONTAL_ALIGNMENT_CENTER,
            500,
            30,
            Color(1.0f, 1.0f, 1.0f)
        );

        // Winner color
        Color winner_color = Color(1.0f, 0.85f, 0.2f);

        if (winner_text == "PLAYER 1 WINS!") {
            winner_color = cyan;
        }
        else if (winner_text == "PLAYER 2 WINS!") {
            winner_color = pink;
        }

        // Winner text
        draw_string(
            font,
            Vector2(panel_x, panel_y + 110),
            winner_text,
            HORIZONTAL_ALIGNMENT_CENTER,
            500,
            32,
            winner_color
        );

        // Divider
        draw_rect(
            Rect2(panel_x + 55, panel_y + 135, 390, 2),
            Color(0.2f, 0.35f, 0.55f)
        );

        // Player 1 result
        draw_string(
            font,
            Vector2(panel_x + 65, panel_y + 185),
            "PLAYER 1",
            HORIZONTAL_ALIGNMENT_LEFT,
            -1,
            20,
            cyan
        );

        draw_string(
            font,
            Vector2(panel_x + 350, panel_y + 185),
            String::num_int64(player1_score),
            HORIZONTAL_ALIGNMENT_RIGHT,
            70,
            24,
            Color(1.0f, 1.0f, 1.0f)
        );

        // Player 2 result
        draw_string(
            font,
            Vector2(panel_x + 65, panel_y + 225),
            "PLAYER 2",
            HORIZONTAL_ALIGNMENT_LEFT,
            -1,
            20,
            pink
        );

        draw_string(
            font,
            Vector2(panel_x + 350, panel_y + 225),
            String::num_int64(player2_score),
            HORIZONTAL_ALIGNMENT_RIGHT,
            70,
            24,
            Color(1.0f, 1.0f, 1.0f)
        );

        // Bottom neon line
        draw_rect(
            Rect2(panel_x, panel_y + 305, 500, 5),
            pink
        );
    }
}


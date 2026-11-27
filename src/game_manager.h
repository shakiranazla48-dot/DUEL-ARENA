
#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/color.hpp>

namespace godot {

class Player;
class Button;
class ScreenFlash;
class VictoryEffect;
class HealthOrb;
class ShieldOrb;
class AudioStreamPlayer;

class GameManager : public Node2D {
    GDCLASS(GameManager, Node2D)

private:
    Player *player1 = nullptr;
    Player *player2 = nullptr;

    Button *play_again_button = nullptr;
    Button *back_to_menu_button = nullptr;

    ScreenFlash *screen_flash = nullptr;
    VictoryEffect *victory_effect = nullptr;

    AudioStreamPlayer *victory_audio = nullptr;
    AudioStreamPlayer *background_audio = nullptr;

    // HEALTH ORB SYSTEM
    HealthOrb *health_orb = nullptr;
    float health_orb_timer = 0.0f;
    float health_orb_interval = 8.0f;

    // SHIELD ORB SYSTEM
    ShieldOrb *shield_orb = nullptr;
    float shield_orb_timer = 0.0f;
    float shield_orb_interval = 12.0f;

    bool game_over = false;
    String winner_text = "";

    float match_time = 0.0f;
    bool timer_running = true;

    int player1_score = 0;
    int player2_score = 0;

    float round_duration = 120.0f;

    void restart_game();
    void return_to_main_menu();
    String format_time() const;
    void show_victory(String text, Color color);

    void spawn_health_orb();
    void clear_health_orb();

    void spawn_shield_orb();
    void clear_shield_orb();

    void update_button_positions();

protected:
    static void _bind_methods();

public:
    GameManager();
    ~GameManager();

    void _ready() override;
    void _process(double delta) override;
    void _draw() override;

    void check_winner();
    void flash_screen(Color color);
};

}

#endif


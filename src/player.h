
#ifndef PLAYER_H
#define PLAYER_H

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/vector2.hpp>

namespace godot {

class AudioStreamPlayer;

class Player : public CharacterBody2D {
    GDCLASS(Player, CharacterBody2D)

private:
    float speed = 300.0f;

    int control_scheme = 0;

    Color robot_color = Color(0.05f, 0.75f, 1.0f);

    double shoot_cooldown = 0.0;
    float shoot_delay = 0.4f;

    int max_health = 100;
    int health = 100;

    // SHIELD SYSTEM
    bool shield_active = false;
    float shield_time_left = 0.0f;

    // SOUND SYSTEM
    AudioStreamPlayer *shoot_audio = nullptr;
    AudioStreamPlayer *hit_audio = nullptr;

    void shoot();

protected:
    static void _bind_methods();

public:
    Player();
    ~Player();

    void set_control_scheme(int value);
    int get_control_scheme() const;

    void set_robot_color(Color value);
    Color get_robot_color() const;

    void set_health(int value);
    int get_health() const;

    void set_max_health(int value);
    int get_max_health() const;

    void take_damage(int amount);
    void heal(int amount);

    // SHIELD FUNCTIONS
    void activate_shield(float duration);
    void clear_shield();
    bool has_shield() const;

    bool is_alive() const;

    void _ready() override;
    void _physics_process(double delta) override;
    void _draw() override;
};

}

#endif


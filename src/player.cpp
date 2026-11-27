
#include "player.h"
#include "projectile.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/audio_stream_player.hpp>
#include <godot_cpp/classes/audio_stream.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

Player::Player() {
}

Player::~Player() {
}

void Player::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_control_scheme", "value"), &Player::set_control_scheme);
    ClassDB::bind_method(D_METHOD("get_control_scheme"), &Player::get_control_scheme);

    ClassDB::bind_method(D_METHOD("set_robot_color", "value"), &Player::set_robot_color);
    ClassDB::bind_method(D_METHOD("get_robot_color"), &Player::get_robot_color);

    ClassDB::bind_method(D_METHOD("set_health", "value"), &Player::set_health);
    ClassDB::bind_method(D_METHOD("get_health"), &Player::get_health);

    ClassDB::bind_method(D_METHOD("set_max_health", "value"), &Player::set_max_health);
    ClassDB::bind_method(D_METHOD("get_max_health"), &Player::get_max_health);

    ClassDB::bind_method(D_METHOD("take_damage", "amount"), &Player::take_damage);
    ClassDB::bind_method(D_METHOD("heal", "amount"), &Player::heal);
    ClassDB::bind_method(D_METHOD("activate_shield", "duration"), &Player::activate_shield);
    ClassDB::bind_method(D_METHOD("clear_shield"), &Player::clear_shield);
    ClassDB::bind_method(D_METHOD("has_shield"), &Player::has_shield);
    ClassDB::bind_method(D_METHOD("is_alive"), &Player::is_alive);

    ADD_PROPERTY(PropertyInfo(Variant::INT, "control_scheme"), "set_control_scheme", "get_control_scheme");
    ADD_PROPERTY(PropertyInfo(Variant::COLOR, "robot_color"), "set_robot_color", "get_robot_color");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "health"), "set_health", "get_health");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "max_health"), "set_max_health", "get_max_health");
}

void Player::set_control_scheme(int value) {
    control_scheme = value;
}

int Player::get_control_scheme() const {
    return control_scheme;
}

void Player::set_robot_color(Color value) {
    robot_color = value;
    queue_redraw();
}

Color Player::get_robot_color() const {
    return robot_color;
}

void Player::set_health(int value) {
    health = CLAMP(value, 0, max_health);
    queue_redraw();
}

int Player::get_health() const {
    return health;
}

void Player::set_max_health(int value) {
    max_health = MAX(1, value);
    health = MIN(health, max_health);
    queue_redraw();
}

int Player::get_max_health() const {
    return max_health;
}

void Player::_ready() {
    shoot_audio = memnew(AudioStreamPlayer);
    shoot_audio->set_name("ShootAudio");
    add_child(shoot_audio);

    Ref<AudioStream> shoot_sound =
        ResourceLoader::get_singleton()->load("res://audio/shoot.wav");

    if (shoot_sound.is_valid()) {
        shoot_audio->set_stream(shoot_sound);
        shoot_audio->set_volume_db(-8.0f);
    }

    hit_audio = memnew(AudioStreamPlayer);
    hit_audio->set_name("HitAudio");
    add_child(hit_audio);

    Ref<AudioStream> hit_sound =
        ResourceLoader::get_singleton()->load("res://audio/hit.wav");

    if (hit_sound.is_valid()) {
        hit_audio->set_stream(hit_sound);
        hit_audio->set_volume_db(-4.0f);
    }

    queue_redraw();
}

void Player::take_damage(int amount) {
    if (shield_active || amount <= 0 || health <= 0) {
        return;
    }

    set_health(health - amount);

    if (hit_audio != nullptr && hit_audio->get_stream().is_valid()) {
        hit_audio->stop();
        hit_audio->play();
    }
}

void Player::heal(int amount) {
    if (amount <= 0 || health <= 0) {
        return;
    }

    set_health(health + amount);
}

void Player::activate_shield(float duration) {
    shield_active = true;
    shield_time_left = MAX(0.0f, duration);
    queue_redraw();
}

void Player::clear_shield() {
    shield_active = false;
    shield_time_left = 0.0f;
    queue_redraw();
}

bool Player::has_shield() const {
    return shield_active;
}

bool Player::is_alive() const {
    return health > 0;
}

void Player::shoot() {
    Projectile *projectile = memnew(Projectile);

    projectile->set("robot_color", robot_color);
    projectile->set("owner_id", control_scheme);

    Vector2 direction;

    if (control_scheme == 0) {
        direction = Vector2(1.0f, 0.0f);
    } else {
        direction = Vector2(-1.0f, 0.0f);
    }

    projectile->set_direction(direction);
    projectile->set_global_position(get_global_position() + direction * 35.0f);

    get_tree()->get_current_scene()->add_child(projectile);

    if (shoot_audio != nullptr && shoot_audio->get_stream().is_valid()) {
        shoot_audio->stop();
        shoot_audio->play();
    }
}

void Player::_physics_process(double delta) {
    if (health <= 0) {
        set_velocity(Vector2(0.0f, 0.0f));
        return;
    }

    if (shield_active) {
        shield_time_left -= static_cast<float>(delta);

        if (shield_time_left <= 0.0f) {
            clear_shield();
        }
    }

    if (shoot_cooldown > 0.0) {
        shoot_cooldown -= delta;
    }

    Vector2 input_direction(0.0f, 0.0f);
    Input *input = Input::get_singleton();

    if (control_scheme == 0) {
        if (input->is_key_pressed(static_cast<Key>(87))) {
            input_direction.y -= 1.0f;
        }
        if (input->is_key_pressed(static_cast<Key>(83))) {
            input_direction.y += 1.0f;
        }
        if (input->is_key_pressed(static_cast<Key>(65))) {
            input_direction.x -= 1.0f;
        }
        if (input->is_key_pressed(static_cast<Key>(68))) {
            input_direction.x += 1.0f;
        }

        if (input->is_key_pressed(static_cast<Key>(70)) && shoot_cooldown <= 0.0) {
            shoot();
            shoot_cooldown = shoot_delay;
        }
    } else {
        if (input->is_key_pressed(static_cast<Key>(4194320))) {
            input_direction.y -= 1.0f;
        }
        if (input->is_key_pressed(static_cast<Key>(4194322))) {
            input_direction.y += 1.0f;
        }
        if (input->is_key_pressed(static_cast<Key>(4194319))) {
            input_direction.x -= 1.0f;
        }
        if (input->is_key_pressed(static_cast<Key>(4194321))) {
            input_direction.x += 1.0f;
        }

        if (input->is_key_pressed(static_cast<Key>(4194309)) && shoot_cooldown <= 0.0) {
            shoot();
            shoot_cooldown = shoot_delay;
        }
    }

    if (input_direction.length() > 0.0f) {
        input_direction = input_direction.normalized();
    }

    set_velocity(input_direction * speed);
    move_and_slide();

    Vector2 viewport_size = get_viewport_rect().size;
    Vector2 player_position = get_position();

    const float player_radius = 25.0f;
    const float top_boundary = 125.0f;
    const float bottom_boundary = viewport_size.y - player_radius;

    player_position.y = CLAMP(player_position.y, top_boundary, bottom_boundary);

    const float middle_x = viewport_size.x / 2.0f;

    if (control_scheme == 0) {
        player_position.x = CLAMP(player_position.x, player_radius, middle_x - player_radius);
    } else {
        player_position.x = CLAMP(player_position.x, middle_x + player_radius, viewport_size.x - player_radius);
    }

    set_position(player_position);
    queue_redraw();
}

void Player::_draw() {
    draw_circle(Vector2(0.0f, 0.0f), 24.0f, robot_color);
    draw_circle(Vector2(0.0f, 0.0f), 17.0f, Color(0.04f, 0.06f, 0.12f));

    draw_circle(Vector2(-7.0f, -5.0f), 4.0f, Color(1, 1, 1));
    draw_circle(Vector2(7.0f, -5.0f), 4.0f, Color(1, 1, 1));

    draw_line(Vector2(-8.0f, 8.0f), Vector2(8.0f, 8.0f), robot_color, 3.0f);

    if (shield_active) {
        draw_arc(
            Vector2(0.0f, 0.0f),
            34.0f,
            0.0f,
            6.28318530718f,
            48,
            Color(0.2f, 0.9f, 1.0f, 0.8f),
            3.0f
        );
    }
}


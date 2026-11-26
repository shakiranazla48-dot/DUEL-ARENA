
#include "player.h"
#include "projectile.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/input.hpp>

using namespace godot;

Player::Player() {
}

Player::~Player() {
}

void Player::_bind_methods() {

    ClassDB::bind_method(
        D_METHOD("set_control_scheme", "value"),
        &Player::set_control_scheme
    );

    ClassDB::bind_method(
        D_METHOD("get_control_scheme"),
        &Player::get_control_scheme
    );

    ClassDB::bind_method(
        D_METHOD("set_robot_color", "value"),
        &Player::set_robot_color
    );

    ClassDB::bind_method(
        D_METHOD("get_robot_color"),
        &Player::get_robot_color
    );

    ClassDB::bind_method(
        D_METHOD("set_health", "value"),
        &Player::set_health
    );

    ClassDB::bind_method(
        D_METHOD("get_health"),
        &Player::get_health
    );

    ClassDB::bind_method(
        D_METHOD("set_max_health", "value"),
        &Player::set_max_health
    );

    ClassDB::bind_method(
        D_METHOD("get_max_health"),
        &Player::get_max_health
    );

    ClassDB::bind_method(
        D_METHOD("take_damage", "amount"),
        &Player::take_damage
    );

    ClassDB::bind_method(
        D_METHOD("heal", "amount"),
        &Player::heal
    );

    ClassDB::bind_method(
        D_METHOD("is_alive"),
        &Player::is_alive
    );

    // SHIELD BINDINGS
    ClassDB::bind_method(
        D_METHOD("activate_shield", "duration"),
        &Player::activate_shield
    );

    ClassDB::bind_method(
        D_METHOD("clear_shield"),
        &Player::clear_shield
    );

    ClassDB::bind_method(
        D_METHOD("has_shield"),
        &Player::has_shield
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "control_scheme"),
        "set_control_scheme",
        "get_control_scheme"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::COLOR, "robot_color"),
        "set_robot_color",
        "get_robot_color"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "max_health"),
        "set_max_health",
        "get_max_health"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "health"),
        "set_health",
        "get_health"
    );
}

// =====================================
// CONTROL SCHEME
// =====================================

void Player::set_control_scheme(int value) {
    control_scheme = value;
}

int Player::get_control_scheme() const {
    return control_scheme;
}

// =====================================
// ROBOT COLOR
// =====================================

void Player::set_robot_color(Color value) {
    robot_color = value;
    queue_redraw();
}

Color Player::get_robot_color() const {
    return robot_color;
}

// =====================================
// HEALTH SYSTEM
// =====================================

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

// FIX: GET MAX HEALTH
int Player::get_max_health() const {
    return max_health;
}

// =====================================
// DAMAGE SYSTEM
// =====================================

void Player::take_damage(int amount) {

    if (amount <= 0 || health <= 0) {
        return;
    }

    // SHIELD BLOCKS DAMAGE
    if (shield_active) {
        return;
    }

    set_health(health - amount);
}

// =====================================
// HEAL SYSTEM
// =====================================

void Player::heal(int amount) {

    if (amount <= 0 || !is_alive()) {
        return;
    }

    set_health(health + amount);
}

// =====================================
// SHIELD SYSTEM
// =====================================

void Player::activate_shield(float duration) {

    if (!is_alive() || duration <= 0.0f) {
        return;
    }

    shield_active = true;
    shield_time_left = duration;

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

// =====================================
// CHECK PLAYER STATUS
// =====================================

bool Player::is_alive() const {
    return health > 0;
}

// =====================================
// READY
// =====================================

void Player::_ready() {
    queue_redraw();
}

// =====================================
// SHOOT SYSTEM
// =====================================

void Player::shoot() {

    if (!is_alive()) {
        return;
    }

    Node *parent = get_parent();

    if (parent == nullptr) {
        return;
    }

    Vector2 direction = (control_scheme == 0)
        ? Vector2(1, 0)
        : Vector2(-1, 0);

    Projectile *projectile = memnew(Projectile);

    projectile->set_direction(direction);
    projectile->set_projectile_color(robot_color);
    projectile->set_owner_id(control_scheme);

    parent->add_child(projectile);

    projectile->set_global_position(
        get_global_position() + direction * 35.0f
    );
}

// =====================================
// MOVEMENT SYSTEM
// =====================================

void Player::_physics_process(double delta) {

    if (!is_alive()) {
        set_velocity(Vector2(0, 0));
        return;
    }

    // SHIELD TIMER
    if (shield_active) {

        shield_time_left -= float(delta);

        if (shield_time_left <= 0.0f) {
            clear_shield();
        }

        queue_redraw();
    }

    Vector2 direction(0, 0);

    Input *input = Input::get_singleton();

    // PLAYER 1
    if (control_scheme == 0) {

        if (input->is_key_pressed(Key::KEY_W))
            direction.y -= 1.0f;

        if (input->is_key_pressed(Key::KEY_S))
            direction.y += 1.0f;

        if (input->is_key_pressed(Key::KEY_A))
            direction.x -= 1.0f;

        if (input->is_key_pressed(Key::KEY_D))
            direction.x += 1.0f;

        if (
            input->is_key_pressed(Key::KEY_F) &&
            shoot_cooldown <= 0.0
        ) {
            shoot();
            shoot_cooldown = shoot_delay;
        }
    }

    // PLAYER 2
    else {

        if (input->is_key_pressed(Key::KEY_UP))
            direction.y -= 1.0f;

        if (input->is_key_pressed(Key::KEY_DOWN))
            direction.y += 1.0f;

        if (input->is_key_pressed(Key::KEY_LEFT))
            direction.x -= 1.0f;

        if (input->is_key_pressed(Key::KEY_RIGHT))
            direction.x += 1.0f;

        if (
            input->is_key_pressed(Key::KEY_ENTER) &&
            shoot_cooldown <= 0.0
        ) {
            shoot();
            shoot_cooldown = shoot_delay;
        }
    }

    // SHOOT COOLDOWN
    if (shoot_cooldown > 0.0) {
        shoot_cooldown -= delta;
    }

    // NORMALIZE MOVEMENT
    if (direction.length() > 0.0f) {
        direction = direction.normalized();
    }

    set_velocity(direction * speed);
    move_and_slide();

    // ARENA BOUNDARIES AND CENTER WALL
    Vector2 player_position = get_position();

    const float ARENA_WIDTH = 1000.0f;
    const float ARENA_HEIGHT = 600.0f;
    const float PLAYER_RADIUS = 25.0f;
    const float MIDDLE_WALL = ARENA_WIDTH / 2.0f;

    // PLAYER 1: LEFT AREA
    if (control_scheme == 0) {

        player_position.x = CLAMP(
            player_position.x,
            PLAYER_RADIUS,
            MIDDLE_WALL - PLAYER_RADIUS
        );
    }

    // PLAYER 2: RIGHT AREA
    else {

        player_position.x = CLAMP(
            player_position.x,
            MIDDLE_WALL + PLAYER_RADIUS,
            ARENA_WIDTH - PLAYER_RADIUS
        );
    }

    // TOP AND BOTTOM BOUNDARIES
    player_position.y = CLAMP(
        player_position.y,
        PLAYER_RADIUS,
        ARENA_HEIGHT - PLAYER_RADIUS
    );

    set_position(player_position);
}

// =====================================
// ROBOT DRAWING
// =====================================

void Player::_draw() {

    // ROBOT SHADOW
    draw_circle(
        Vector2(0, 5),
        24,
        Color(0, 0, 0, 0.3f)
    );

    // ROBOT BODY
    draw_circle(
        Vector2(0, 0),
        22,
        robot_color
    );

    // ROBOT FACE
    draw_circle(
        Vector2(0, 0),
        15,
        Color(0.8f, 0.95f, 1.0f)
    );

    // EYES
    draw_circle(
        Vector2(-7, -3),
        3.5f,
        Color(0.02f, 0.1f, 0.25f)
    );

    draw_circle(
        Vector2(7, -3),
        3.5f,
        Color(0.02f, 0.1f, 0.25f)
    );

    // MOUTH
    draw_line(
        Vector2(-5, 7),
        Vector2(5, 7),
        Color(0.02f, 0.1f, 0.25f),
        2.0f
    );

    // HEALTH BAR
    float bar_width = 60.0f;
    float health_ratio =
        float(health) / float(max_health);

    draw_rect(
        Rect2(
            -bar_width / 2,
            -42,
            bar_width,
            7
        ),
        Color(0.15f, 0.05f, 0.08f)
    );

    Color health_color = Color(0.2f, 1.0f, 0.3f);

    if (health_ratio < 0.3f) {
        health_color = Color(1.0f, 0.15f, 0.15f);
    }
    else if (health_ratio < 0.6f) {
        health_color = Color(1.0f, 0.75f, 0.1f);
    }

    draw_rect(
        Rect2(
            -bar_width / 2,
            -42,
            bar_width * health_ratio,
            7
        ),
        health_color
    );

    // SHIELD VISUAL EFFECT
    if (shield_active) {

        // BLUE ENERGY GLOW
        draw_circle(
            Vector2(0, 0),
            34.0f,
            Color(0.0f, 0.65f, 1.0f, 0.12f)
        );

        // OUTER SHIELD
        draw_arc(
            Vector2(0, 0),
            31.0f,
            0.0f,
            6.2831853f,
            48,
            Color(0.1f, 0.8f, 1.0f, 0.95f),
            3.0f,
            true
        );

        // INNER SHIELD
        draw_arc(
            Vector2(0, 0),
            26.0f,
            0.0f,
            6.2831853f,
            48,
            Color(0.4f, 0.9f, 1.0f, 0.5f),
            1.5f,
            true
        );
    }
}


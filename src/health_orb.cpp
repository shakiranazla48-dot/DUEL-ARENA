
#include "health_orb.h"
#include "player.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/circle_shape2d.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include <cmath>

using namespace godot;

HealthOrb::HealthOrb() {
}

HealthOrb::~HealthOrb() {
}

void HealthOrb::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("_on_body_entered", "body"),
        &HealthOrb::_on_body_entered
    );
}

void HealthOrb::_ready() {
    animation_time = 0.0f;

    set_collision_layer(0);
    set_collision_mask(1);
    set_monitoring(true);

    // Membuat area tabrakan Health Orb.
    CollisionShape2D *collision = memnew(CollisionShape2D);

    Ref<CircleShape2D> shape;
    shape.instantiate();
    shape->set_radius(24.0f);

    collision->set_shape(shape);
    add_child(collision);

    connect(
        "body_entered",
        Callable(this, "_on_body_entered")
    );

    set_process(true);
    queue_redraw();
}

void HealthOrb::_process(double delta) {
    animation_time += float(delta);
    queue_redraw();
}

void HealthOrb::_on_body_entered(Node2D *body) {
    Player *player = Object::cast_to<Player>(body);

    if (player == nullptr) return;
    if (!player->is_alive()) return;
    if (player->get_health() >= player->get_max_health()) return;

    player->heal(heal_amount);
    queue_free();
}

void HealthOrb::_draw() {
    float pulse = (std::sin(animation_time * 4.0f) + 1.0f) / 2.0f;
    float radius = 13.0f + pulse * 3.0f;

    Color glow = orb_color;
    glow.a = 0.18f + pulse * 0.15f;

    draw_circle(Vector2(0, 0), radius + 9.0f, glow);
    draw_circle(Vector2(0, 0), radius, orb_color);
    draw_circle(
        Vector2(0, 0),
        radius * 0.55f,
        Color(0.8f, 1.0f, 0.85f)
    );

    Color symbol_color(0.0f, 0.45f, 0.15f);

    draw_rect(Rect2(-2.5f, -8.0f, 5.0f, 16.0f), symbol_color);
    draw_rect(Rect2(-8.0f, -2.5f, 16.0f, 5.0f), symbol_color);
}


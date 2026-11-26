#include "shield_orb.h"
#include "player.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/circle_shape2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include <cmath>

using namespace godot;

ShieldOrb::ShieldOrb() {
}

ShieldOrb::~ShieldOrb() {
}

void ShieldOrb::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("_on_body_entered", "body"),
        &ShieldOrb::on_body_entered
    );
}

void ShieldOrb::_ready() {
    set_collision_layer(0);
    set_collision_mask(1);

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

void ShieldOrb::on_body_entered(Node2D *body) {
    Player *player = Object::cast_to<Player>(body);

    if (player == nullptr) return;
    if (!player->is_alive()) return;

    player->activate_shield(5.0f);

    UtilityFunctions::print("SHIELD AKTIF SELAMA 5 DETIK!");

    queue_free();
}

void ShieldOrb::_process(double delta) {
    animation_time += float(delta);
    pulse_scale = 1.0f + 0.12f * std::sin(animation_time * 4.0f);
    queue_redraw();
}

void ShieldOrb::_draw() {
    draw_circle(Vector2(0, 0), 27.0f * pulse_scale,
        Color(0.0f, 0.45f, 1.0f, 0.12f));
    draw_circle(Vector2(0, 0), 21.0f * pulse_scale,
        Color(0.0f, 0.35f, 0.9f, 0.9f));
    draw_circle(Vector2(0, 0), 15.0f * pulse_scale,
        Color(0.15f, 0.75f, 1.0f, 1.0f));
    draw_circle(Vector2(0, 0), 8.0f * pulse_scale,
        Color(0.8f, 0.95f, 1.0f, 1.0f));

    PackedVector2Array shield_points;
    shield_points.push_back(Vector2(0, -11));
    shield_points.push_back(Vector2(9, -7));
    shield_points.push_back(Vector2(7, 5));
    shield_points.push_back(Vector2(0, 12));
    shield_points.push_back(Vector2(-7, 5));
    shield_points.push_back(Vector2(-9, -7));

    draw_colored_polygon(
        shield_points,
        Color(0.0f, 0.3f, 0.8f, 1.0f)
    );

    draw_line(
        Vector2(-4, -5),
        Vector2(0, -8),
        Color(0.8f, 0.95f, 1.0f),
        2.0f
    );
}

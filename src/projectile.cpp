#include "projectile.h"
#include "player.h"
#include "hit_effect.h"
#include "game_manager.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/circle_shape2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>

#include <cmath>

using namespace godot;

Projectile::Projectile() {
}

Projectile::~Projectile() {
}

void Projectile::_bind_methods() {

    ClassDB::bind_method(
        D_METHOD("set_direction", "value"),
        &Projectile::set_direction
    );

    ClassDB::bind_method(
        D_METHOD("get_direction"),
        &Projectile::get_direction
    );

    ClassDB::bind_method(
        D_METHOD("set_speed", "value"),
        &Projectile::set_speed
    );

    ClassDB::bind_method(
        D_METHOD("get_speed"),
        &Projectile::get_speed
    );

    ClassDB::bind_method(
        D_METHOD("set_projectile_color", "value"),
        &Projectile::set_projectile_color
    );

    ClassDB::bind_method(
        D_METHOD("get_projectile_color"),
        &Projectile::get_projectile_color
    );

    ClassDB::bind_method(
        D_METHOD("set_owner_id", "value"),
        &Projectile::set_owner_id
    );

    ClassDB::bind_method(
        D_METHOD("get_owner_id"),
        &Projectile::get_owner_id
    );

    ClassDB::bind_method(
        D_METHOD("_on_body_entered", "body"),
        &Projectile::_on_body_entered
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::VECTOR2, "direction"),
        "set_direction",
        "get_direction"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "speed"),
        "set_speed",
        "get_speed"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::COLOR, "projectile_color"),
        "set_projectile_color",
        "get_projectile_color"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "owner_id"),
        "set_owner_id",
        "get_owner_id"
    );
}

void Projectile::set_direction(Vector2 value) {
    if (value.length() > 0.0f) {
        direction = value.normalized();
    }
}

Vector2 Projectile::get_direction() const {
    return direction;
}

void Projectile::set_speed(float value) {
    speed = value;
}

float Projectile::get_speed() const {
    return speed;
}

void Projectile::set_projectile_color(Color value) {
    projectile_color = value;
    queue_redraw();
}

Color Projectile::get_projectile_color() const {
    return projectile_color;
}

void Projectile::set_owner_id(int value) {
    owner_id = value;
}

int Projectile::get_owner_id() const {
    return owner_id;
}

void Projectile::_ready() {

    elapsed_time = 0.0;

    // =================================
    // COLLISION PROYEKTIL
    // =================================

    Ref<CircleShape2D> shape = memnew(CircleShape2D);
    shape->set_radius(12.0f);

    CollisionShape2D *collision = memnew(CollisionShape2D);
    collision->set_shape(shape);

    add_child(collision);

    // =================================
    // LAYER DAN MASK
    // =================================

    set_collision_layer_value(2, true);
    set_collision_mask_value(1, true);

    set_monitoring(true);
    set_monitorable(true);

    // =================================
    // DETEKSI TABRAKAN
    // =================================

    connect(
        "body_entered",
        Callable(this, "_on_body_entered")
    );

    queue_redraw();
}

void Projectile::_physics_process(double delta) {

    // =================================
    // GERAK PROYEKTIL
    // =================================

    Vector2 current_position = get_position();

    set_position(
        current_position + direction * speed * delta
    );

    // =================================
    // BATAS WAKTU PROYEKTIL
    // =================================

    elapsed_time += delta;

    if (elapsed_time >= lifetime) {
        queue_free();
        return;
    }

    // PERBARUI ANIMASI VISUAL
    queue_redraw();
}

void Projectile::_on_body_entered(Node2D *body) {

    Player *player = Object::cast_to<Player>(body);

    if (player == nullptr) {
        return;
    }

    // TIDAK MENYERANG PEMILIK PROYEKTIL
    if (player->get_control_scheme() == owner_id) {
        return;
    }

    Node *parent = get_parent();

    if (parent != nullptr) {

        // =================================
        // EFEK LEDAKAN DAN FLOATING DAMAGE
        // =================================

        HitEffect *effect = memnew(HitEffect);

        effect->set_effect_color(projectile_color);
        effect->set_damage_amount(float(damage));

        parent->add_child(effect);

        effect->set_global_position(
            player->get_global_position()
        );

        // =================================
        // EFEK KEDIPAN LAYAR
        // =================================

        GameManager *manager =
            Object::cast_to<GameManager>(
                parent->get_node_or_null("GameManager")
            );

        if (manager != nullptr) {

            Color flash_color;

            if (player->get_control_scheme() == 0) {

                flash_color = Color(
                    1.0f,
                    0.1f,
                    0.55f
                );

            } else {

                flash_color = Color(
                    0.0f,
                    0.8f,
                    1.0f
                );
            }

            manager->flash_screen(flash_color);
        }
    }

    // =================================
    // MEMBERIKAN DAMAGE
    // =================================

    player->take_damage(damage);

    // =================================
    // HAPUS PROYEKTIL
    // =================================

    queue_free();
}

void Projectile::_draw() {

    // Arah belakang peluru
    Vector2 backward = -direction;

    // Animasi energi
    float pulse = 0.5f + 0.5f *
        std::sin(float(elapsed_time) * 18.0f);

    // =================================
    // BULLET TRAIL
    // =================================

    Vector2 tail_start = backward * 8.0f;
    Vector2 tail_middle = backward * 20.0f;
    Vector2 tail_end = backward * 38.0f;

    // Cahaya trail luar
    draw_line(
        tail_end,
        Vector2(0, 0),
        Color(
            projectile_color.r,
            projectile_color.g,
            projectile_color.b,
            0.12f
        ),
        12.0f
    );

    // Trail utama
    draw_line(
        tail_middle,
        Vector2(0, 0),
        Color(
            projectile_color.r,
            projectile_color.g,
            projectile_color.b,
            0.4f
        ),
        6.0f
    );

    // Trail inti
    draw_line(
        tail_start,
        Vector2(0, 0),
        Color(0.8f, 0.95f, 1.0f, 0.8f),
        2.5f
    );

    // =================================
    // CAHAYA LUAR
    // =================================

    draw_circle(
        Vector2(0, 0),
        17.0f + pulse * 2.0f,
        Color(
            projectile_color.r,
            projectile_color.g,
            projectile_color.b,
            0.12f
        )
    );

    // =================================
    // GLOW UTAMA
    // =================================

    draw_circle(
        Vector2(0, 0),
        12.0f + pulse * 1.5f,
        Color(
            projectile_color.r,
            projectile_color.g,
            projectile_color.b,
            0.35f
        )
    );

    // =================================
    // INTI PROYEKTIL
    // =================================

    draw_circle(
        Vector2(0, 0),
        7.0f,
        projectile_color
    );

    // =================================
    // INTI PUTIH
    // =================================

    draw_circle(
        Vector2(0, 0),
        3.5f,
        Color(1.0f, 1.0f, 1.0f)
    );

    // =================================
    // KILATAN ENERGI KECIL
    // =================================

    draw_circle(
        tail_start,
        2.0f,
        Color(
            projectile_color.r,
            projectile_color.g,
            projectile_color.b,
            0.65f
        )
    );
}

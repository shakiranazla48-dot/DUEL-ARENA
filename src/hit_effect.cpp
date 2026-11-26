
#include "hit_effect.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/theme_db.hpp>
#include <godot_cpp/classes/font.hpp>

#include <cmath>

using namespace godot;

HitEffect::HitEffect() {
}

HitEffect::~HitEffect() {
}

void HitEffect::_bind_methods() {

    ClassDB::bind_method(
        D_METHOD("set_effect_color", "value"),
        &HitEffect::set_effect_color
    );

    ClassDB::bind_method(
        D_METHOD("get_effect_color"),
        &HitEffect::get_effect_color
    );

    ClassDB::bind_method(
        D_METHOD("set_damage_amount", "value"),
        &HitEffect::set_damage_amount
    );

    ClassDB::bind_method(
        D_METHOD("get_damage_amount"),
        &HitEffect::get_damage_amount
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::COLOR, "effect_color"),
        "set_effect_color",
        "get_effect_color"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "damage_amount"),
        "set_damage_amount",
        "get_damage_amount"
    );
}

void HitEffect::set_effect_color(Color value) {
    effect_color = value;
    queue_redraw();
}

Color HitEffect::get_effect_color() const {
    return effect_color;
}

void HitEffect::set_damage_amount(float value) {
    damage_amount = value;
    queue_redraw();
}

float HitEffect::get_damage_amount() const {
    return damage_amount;
}

void HitEffect::_ready() {
    elapsed_time = 0.0f;
    queue_redraw();
}

void HitEffect::_process(double delta) {

    elapsed_time += float(delta);

    if (elapsed_time >= duration) {
        queue_free();
        return;
    }

    queue_redraw();
}

void HitEffect::_draw() {

    constexpr float FULL_TURN = 6.28318530718f;

    float progress = elapsed_time / duration;

    float alpha = 1.0f - progress;

    // =================================
    // ENERGY BURST
    // =================================

    float radius = 10.0f + progress * 35.0f;

    Color glow = effect_color;
    glow.a = alpha * 0.25f;

    Color core = effect_color;
    core.a = alpha;

    draw_circle(
        Vector2(0, 0),
        radius,
        glow
    );

    draw_arc(
        Vector2(0, 0),
        radius,
        0.0f,
        FULL_TURN,
        48,
        core,
        3.0f
    );

    draw_circle(
        Vector2(0, 0),
        radius * 0.35f,
        core
    );

    // =================================
    // PARTICLE ENERGY
    // =================================

    for (int i = 0; i < 8; i++) {

        float angle = i * FULL_TURN / 8.0f;

        Vector2 particle_position(
            std::cos(angle) * radius,
            std::sin(angle) * radius
        );

        draw_circle(
            particle_position,
            3.0f * alpha,
            core
        );
    }

    // =================================
    // FLOATING DAMAGE
    // =================================

    Ref<Font> font =
        ThemeDB::get_singleton()->get_fallback_font();

    if (font.is_null()) {
        return;
    }

    float float_height = progress * 55.0f;

    Vector2 text_position(
        -35.0f,
        -35.0f - float_height
    );

    String damage_text =
        "-" + String::num_int64(int(damage_amount));

    Color damage_color = effect_color;
    damage_color.a = alpha;

    // BAYANGAN TEKS
    draw_string(
        font,
        text_position + Vector2(2, 2),
        damage_text,
        HORIZONTAL_ALIGNMENT_CENTER,
        70,
        24,
        Color(0.0f, 0.0f, 0.0f, alpha)
    );

    // TEKS DAMAGE
    draw_string(
        font,
        text_position,
        damage_text,
        HORIZONTAL_ALIGNMENT_CENTER,
        70,
        24,
        damage_color
    );
}



#include "victory_effect.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/theme_db.hpp>
#include <godot_cpp/classes/font.hpp>

#include <cmath>

using namespace godot;

VictoryEffect::VictoryEffect() {
}

VictoryEffect::~VictoryEffect() {
}

void VictoryEffect::_bind_methods() {

    ClassDB::bind_method(
        D_METHOD("play_victory", "text", "color"),
        &VictoryEffect::play_victory
    );
}

void VictoryEffect::_ready() {

    set_z_index(200);
    set_process(false);
}

void VictoryEffect::play_victory(String text, Color color) {

    winner_text = text;
    winner_color = color;

    elapsed_time = 0.0f;
    playing = true;

    set_process(true);
    queue_redraw();
}

void VictoryEffect::_process(double delta) {

    if (!playing) {
        return;
    }

    elapsed_time += float(delta);

    if (elapsed_time >= duration) {

        playing = false;
        queue_free();
        return;
    }

    queue_redraw();
}

void VictoryEffect::_draw() {

    if (!playing) {
        return;
    }

    constexpr float PI = 3.14159265359f;
    constexpr float FULL_TURN = PI * 2.0f;

    Vector2 screen_size = get_viewport_rect().size;
    Vector2 center = screen_size / 2.0f;

    float progress = elapsed_time / duration;

    // ANIMASI MEMBESAR
    float scale = 0.5f + progress * 0.5f;

    if (progress < 0.2f) {
        scale = 0.5f + progress * 2.5f;
    }

    // TRANSPARANSI
    float alpha = 1.0f;

    if (progress > 0.75f) {
        alpha = 1.0f - (progress - 0.75f) / 0.25f;
    }

    // CAHAYA DI BELAKANG
    Color glow = winner_color;
    glow.a = alpha * 0.15f;

    float glow_radius = 100.0f + progress * 120.0f;

    draw_circle(
        center,
        glow_radius,
        glow
    );

    // LINGKARAN ENERGI
    Color ring_color = winner_color;
    ring_color.a = alpha;

    float ring_radius = 80.0f + progress * 130.0f;

    draw_arc(
        center,
        ring_radius,
        0.0f,
        FULL_TURN,
        80,
        ring_color,
        4.0f
    );

    // PARTIKEL CAHAYA
    for (int i = 0; i < 16; i++) {

        float angle = i * FULL_TURN / 16.0f;

        float distance = ring_radius + 15.0f;

        Vector2 particle(
            center.x + std::cos(angle) * distance,
            center.y + std::sin(angle) * distance
        );

        Color particle_color = winner_color;
        particle_color.a = alpha;

        draw_circle(
            particle,
            4.0f,
            particle_color
        );
    }

    // TEKS KEMENANGAN
    Ref<Font> font =
        ThemeDB::get_singleton()->get_fallback_font();

    if (font.is_null()) {
        return;
    }

    int font_size = int(42.0f * scale);

    font_size = MAX(20, font_size);

    Color text_color = winner_color;
    text_color.a = alpha;

    // BAYANGAN TEKS
    draw_string(
        font,
        Vector2(center.x - 400 + 4, center.y + 24),
        winner_text,
        HORIZONTAL_ALIGNMENT_CENTER,
        800,
        font_size,
        Color(0.0f, 0.0f, 0.0f, alpha * 0.8f)
    );

    // TEKS UTAMA
    draw_string(
        font,
        Vector2(center.x - 400, center.y + 20),
        winner_text,
        HORIZONTAL_ALIGNMENT_CENTER,
        800,
        font_size,
        text_color
    );

    // SUBTITLE
    draw_string(
        font,
        Vector2(center.x - 400, center.y + 65),
        "VICTORY!",
        HORIZONTAL_ALIGNMENT_CENTER,
        800,
        20,
        Color(1.0f, 0.9f, 0.4f, alpha)
    );
}


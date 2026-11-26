#include "arena.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/color.hpp>

#include <cmath>

using namespace godot;

Arena::Arena() {
}

Arena::~Arena() {
}

void Arena::_bind_methods() {
}

void Arena::_ready() {
    animation_time = 0.0f;
    set_process(true);
    queue_redraw();
}

void Arena::_process(double delta) {
    animation_time += float(delta);
    queue_redraw();
}

void Arena::_draw() {

    const float width = 1000.0f;
    const float height = 600.0f;
    const float full_circle = 6.28318530718f;

    float pulse = (std::sin(animation_time * 3.0f) + 1.0f) / 2.0f;

    // =================================
    // BACKGROUND UTAMA
    // =================================

    draw_rect(
        Rect2(0, 0, width, height),
        Color(0.012f, 0.018f, 0.055f),
        true
    );

    // Cahaya sisi Player 1
    draw_rect(
        Rect2(0, 0, 490, height),
        Color(0.0f, 0.12f, 0.35f, 0.16f + pulse * 0.05f),
        true
    );

    // Cahaya sisi Player 2
    draw_rect(
        Rect2(510, 0, 490, height),
        Color(0.3f, 0.015f, 0.16f, 0.13f + (1.0f - pulse) * 0.05f),
        true
    );

    // =================================
    // LINGKARAN CAHAYA DEKORATIF
    // =================================

    for (int i = 0; i < 5; i++) {

        float radius = 90.0f + i * 35.0f;
        float alpha = 0.025f + pulse * 0.015f;

        draw_arc(
            Vector2(250, 300),
            radius,
            0.0f,
            full_circle,
            80,
            Color(0.0f, 0.55f, 1.0f, alpha),
            2.0f
        );

        draw_arc(
            Vector2(750, 300),
            radius,
            0.0f,
            full_circle,
            80,
            Color(1.0f, 0.05f, 0.55f, alpha),
            2.0f
        );
    }

    // =================================
    // GRID FUTURISTIK
    // =================================

    for (int x = 0; x <= 1000; x += 50) {

        draw_line(
            Vector2(x, 0),
            Vector2(x, 600),
            Color(0.12f, 0.35f, 0.55f, 0.22f),
            1.0f
        );
    }

    for (int y = 0; y <= 600; y += 50) {

        draw_line(
            Vector2(0, y),
            Vector2(1000, y),
            Color(0.12f, 0.35f, 0.55f, 0.22f),
            1.0f
        );
    }

    // =================================
    // PARTIKEL BACKGROUND
    // =================================

    for (int i = 0; i < 45; i++) {

        float x = float((i * 137) % 960) + 20.0f;

        float y = std::fmod(
            float(i * 83) + animation_time * (18.0f + (i % 4) * 7.0f),
            560.0f
        ) + 20.0f;

        float glow = 0.35f + 0.45f *
            std::sin(animation_time * 2.0f + float(i));

        Color particle_color;

        if (x < 500.0f) {
            particle_color = Color(0.0f, 0.7f, 1.0f, glow);
        } else {
            particle_color = Color(1.0f, 0.15f, 0.65f, glow);
        }

        draw_circle(
            Vector2(x, y),
            1.5f + (i % 3) * 0.5f,
            particle_color
        );
    }

    // =================================
    // ANIMASI CAHAYA SEKAT
    // =================================

    float blue_alpha = 0.08f + pulse * 0.20f;
    float pink_alpha = 0.08f + (1.0f - pulse) * 0.20f;

    // Glow biru
    draw_rect(
        Rect2(485, 10, 15, 580),
        Color(0.0f, 0.65f, 1.0f, blue_alpha),
        true
    );

    // Glow pink
    draw_rect(
        Rect2(500, 10, 15, 580),
        Color(1.0f, 0.1f, 0.65f, pink_alpha),
        true
    );

    // Garis biru
    draw_line(
        Vector2(495, 10),
        Vector2(495, 590),
        Color(0.0f, 0.75f, 1.0f, 0.7f + pulse * 0.3f),
        2.0f
    );

    // Garis pink
    draw_line(
        Vector2(505, 10),
        Vector2(505, 590),
        Color(1.0f, 0.2f, 0.65f, 1.0f - pulse * 0.3f),
        2.0f
    );

    // Garis utama
    draw_line(
        Vector2(500, 10),
        Vector2(500, 590),
        Color(0.85f, 0.95f, 1.0f),
        2.5f
    );

    // =================================
    // PARTIKEL SEKAT
    // =================================

    for (int i = 0; i < 12; i++) {

        float particle_y = std::fmod(
            float(i * 55) + animation_time * 70.0f,
            580.0f
        ) + 10.0f;

        float particle_alpha = 0.4f + 0.6f * pulse;

        draw_circle(
            Vector2(500, particle_y),
            3.0f,
            Color(0.5f, 0.9f, 1.0f, particle_alpha)
        );
    }

    // =================================
    // GARIS PEMBATAS ARENA
    // =================================

    draw_rect(
        Rect2(5, 5, 990, 590),
        Color(0.0f, 0.85f, 1.0f),
        false,
        5.0f
    );

    // =================================
    // DEKORASI SUDUT
    // =================================

    Color corner_color(0.3f, 0.4f, 1.0f);

    draw_circle(Vector2(25, 25), 7, corner_color);
    draw_circle(Vector2(975, 25), 7, corner_color);
    draw_circle(Vector2(25, 575), 7, corner_color);
    draw_circle(Vector2(975, 575), 7, corner_color);
}

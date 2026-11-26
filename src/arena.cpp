
#include "arena.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/vector2.hpp>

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

    // Mengambil ukuran layar secara otomatis
    Vector2 viewport_size = get_viewport_rect().size;

    const float width = viewport_size.x;
    const float height = viewport_size.y;
    const float center_x = width / 2.0f;

    if (width <= 0.0f || height <= 0.0f) {
        return;
    }

    const float full_circle = 6.28318530718f;

    float pulse = (std::sin(animation_time * 3.0f) + 1.0f) / 2.0f;

    // BACKGROUND UTAMA
    draw_rect(
        Rect2(0, 0, width, height),
        Color(0.012f, 0.018f, 0.055f),
        true
    );

    // CAHAYA PLAYER 1
    draw_rect(
        Rect2(0, 0, center_x - 10, height),
        Color(0.0f, 0.12f, 0.35f, 0.16f + pulse * 0.05f),
        true
    );

    // CAHAYA PLAYER 2
    draw_rect(
        Rect2(center_x + 10, 0, center_x - 10, height),
        Color(0.3f, 0.015f, 0.16f, 0.13f + (1.0f - pulse) * 0.05f),
        true
    );

    // LINGKARAN CAHAYA DEKORATIF
    for (int i = 0; i < 5; i++) {

        float radius = height * 0.15f + i * height * 0.055f;
        float alpha = 0.025f + pulse * 0.015f;

        draw_arc(
            Vector2(width * 0.25f, height * 0.5f),
            radius,
            0.0f,
            full_circle,
            80,
            Color(0.0f, 0.55f, 1.0f, alpha),
            2.0f
        );

        draw_arc(
            Vector2(width * 0.75f, height * 0.5f),
            radius,
            0.0f,
            full_circle,
            80,
            Color(1.0f, 0.05f, 0.55f, alpha),
            2.0f
        );
    }

    // GRID FUTURISTIK
    for (float x = 0.0f; x <= width; x += 50.0f) {
        draw_line(
            Vector2(x, 0),
            Vector2(x, height),
            Color(0.12f, 0.35f, 0.55f, 0.22f),
            1.0f
        );
    }

    for (float y = 0.0f; y <= height; y += 50.0f) {
        draw_line(
            Vector2(0, y),
            Vector2(width, y),
            Color(0.12f, 0.35f, 0.55f, 0.22f),
            1.0f
        );
    }

    // PARTIKEL BACKGROUND
    for (int i = 0; i < 45; i++) {

        float x = std::fmod(
            float(i * 137) + 20.0f,
            width
        );

        float y = std::fmod(
            float(i * 83) + animation_time * (18.0f + (i % 4) * 7.0f),
            height
        );

        float glow = 0.35f + 0.45f *
            std::sin(animation_time * 2.0f + float(i));

        Color particle_color;

        if (x < center_x) {
            particle_color = Color(0.0f, 0.7f, 1.0f, glow);
        }
        else {
            particle_color = Color(1.0f, 0.15f, 0.65f, glow);
        }

        draw_circle(
            Vector2(x, y),
            1.5f + (i % 3) * 0.5f,
            particle_color
        );
    }

    // ANIMASI CAHAYA SEKAT
    float blue_alpha = 0.08f + pulse * 0.20f;
    float pink_alpha = 0.08f + (1.0f - pulse) * 0.20f;

    draw_rect(
        Rect2(center_x - 15, 10, 15, height - 20),
        Color(0.0f, 0.65f, 1.0f, blue_alpha),
        true
    );

    draw_rect(
        Rect2(center_x, 10, 15, height - 20),
        Color(1.0f, 0.1f, 0.65f, pink_alpha),
        true
    );

    draw_line(
        Vector2(center_x - 5, 10),
        Vector2(center_x - 5, height - 10),
        Color(0.0f, 0.75f, 1.0f, 0.7f + pulse * 0.3f),
        2.0f
    );

    draw_line(
        Vector2(center_x + 5, 10),
        Vector2(center_x + 5, height - 10),
        Color(1.0f, 0.2f, 0.65f, 1.0f - pulse * 0.3f),
        2.0f
    );

    draw_line(
        Vector2(center_x, 10),
        Vector2(center_x, height - 10),
        Color(0.85f, 0.95f, 1.0f),
        2.5f
    );

    // PARTIKEL SEKAT
    for (int i = 0; i < 12; i++) {

        float particle_y = std::fmod(
            float(i * 55) + animation_time * 70.0f,
            height - 20.0f
        ) + 10.0f;

        float particle_alpha = 0.4f + 0.6f * pulse;

        draw_circle(
            Vector2(center_x, particle_y),
            3.0f,
            Color(0.5f, 0.9f, 1.0f, particle_alpha)
        );
    }

    // GARIS PEMBATAS ARENA
    draw_rect(
        Rect2(5, 5, width - 10, height - 10),
        Color(0.0f, 0.85f, 1.0f),
        false,
        5.0f
    );

    // DEKORASI SUDUT
    Color corner_color(0.3f, 0.4f, 1.0f);

    draw_circle(Vector2(25, 25), 7, corner_color);
    draw_circle(Vector2(width - 25, 25), 7, corner_color);
    draw_circle(Vector2(25, height - 25), 7, corner_color);
    draw_circle(Vector2(width - 25, height - 25), 7, corner_color);
}


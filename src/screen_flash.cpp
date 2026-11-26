
#include "screen_flash.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/viewport.hpp>

using namespace godot;

ScreenFlash::ScreenFlash() {
}

ScreenFlash::~ScreenFlash() {
}

void ScreenFlash::_bind_methods() {

    ClassDB::bind_method(
        D_METHOD("play_flash", "value"),
        &ScreenFlash::play_flash
    );
}

void ScreenFlash::_ready() {

    set_z_index(100);
}

void ScreenFlash::play_flash(Color value) {

    flash_color = value;
    flash_color.a = 0.35f;

    elapsed_time = 0.0f;
    playing = true;

    queue_redraw();
}

void ScreenFlash::_process(double delta) {

    if (!playing) {
        return;
    }

    elapsed_time += float(delta);

    if (elapsed_time >= duration) {

        elapsed_time = duration;
        playing = false;
    }

    queue_redraw();
}

void ScreenFlash::_draw() {

    if (!playing) {
        return;
    }

    float progress = elapsed_time / duration;

    Color current_color = flash_color;

    current_color.a =
        flash_color.a * (1.0f - progress);

    Vector2 screen_size =
        get_viewport_rect().size;

    draw_rect(
        Rect2(
            Vector2(0, 0),
            screen_size
        ),
        current_color,
        true
    );
}


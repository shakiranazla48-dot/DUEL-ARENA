
#include "health_orb.h"
#include "player.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/audio_stream_player.hpp>
#include <godot_cpp/classes/audio_stream.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/node.hpp>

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
    connect("body_entered", Callable(this, "_on_body_entered"));
    set_monitoring(true);
    queue_redraw();
}

void HealthOrb::_process(double delta) {
    animation_time += static_cast<float>(delta);
    queue_redraw();
}

void HealthOrb::_on_body_entered(Node2D *body) {
    Player *player = Object::cast_to<Player>(body);

    if (player == nullptr || !player->is_alive()) {
        return;
    }

    player->heal(heal_amount);

    Node *current_scene = get_tree()->get_current_scene();

    if (current_scene != nullptr) {
        AudioStreamPlayer *audio = memnew(AudioStreamPlayer);
        current_scene->add_child(audio);

        Ref<AudioStream> sound =
            ResourceLoader::get_singleton()->load("res://audio/pickup.wav");

        if (sound.is_valid()) {
            audio->set_stream(sound);
            audio->set_volume_db(-5.0f);
            audio->connect("finished", Callable(audio, "queue_free"));
            audio->play();
        } else {
            audio->queue_free();
        }
    }

    set_monitoring(false);
    queue_free();
}

void HealthOrb::_draw() {
    float pulse = 1.0f + 0.12f * sin(animation_time * 4.0f);

    draw_circle(
        Vector2(0.0f, 0.0f),
        19.0f * pulse,
        Color(0.1f, 1.0f, 0.4f, 0.18f)
    );

    draw_circle(
        Vector2(0.0f, 0.0f),
        12.0f * pulse,
        orb_color
    );

    draw_rect(
        Rect2(-3.0f, -8.0f, 6.0f, 16.0f),
        Color(1, 1, 1)
    );

    draw_rect(
        Rect2(-8.0f, -3.0f, 16.0f, 6.0f),
        Color(1, 1, 1)
    );

    draw_arc(
        Vector2(0.0f, 0.0f),
        20.0f * pulse,
        0.0f,
        6.28318530718f,
        40,
        Color(0.2f, 1.0f, 0.5f, 0.8f),
        2.0f
    );
}


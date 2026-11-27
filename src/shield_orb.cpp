
#include "shield_orb.h"
#include "player.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/audio_stream_player.hpp>
#include <godot_cpp/classes/audio_stream.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/node.hpp>

using namespace godot;

ShieldOrb::ShieldOrb() {
}

ShieldOrb::~ShieldOrb() {
}

void ShieldOrb::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("on_body_entered", "body"),
        &ShieldOrb::on_body_entered
    );
}

void ShieldOrb::_ready() {
    connect("body_entered", Callable(this, "on_body_entered"));
    set_monitoring(true);
    queue_redraw();
}

void ShieldOrb::_process(double delta) {
    animation_time += static_cast<float>(delta);

    pulse_scale = 1.0f + 0.12f * sin(animation_time * 4.0f);

    queue_redraw();
}

void ShieldOrb::on_body_entered(Node2D *body) {
    Player *player = Object::cast_to<Player>(body);

    if (player == nullptr || !player->is_alive()) {
        return;
    }

    player->activate_shield(5.0f);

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

void ShieldOrb::_draw() {
    draw_circle(
        Vector2(0.0f, 0.0f),
        20.0f * pulse_scale,
        Color(0.1f, 0.7f, 1.0f, 0.18f)
    );

    draw_circle(
        Vector2(0.0f, 0.0f),
        13.0f * pulse_scale,
        Color(0.1f, 0.65f, 1.0f)
    );

    draw_arc(
        Vector2(0.0f, 0.0f),
        18.0f * pulse_scale,
        0.0f,
        6.28318530718f,
        48,
        Color(0.4f, 0.9f, 1.0f),
        3.0f
    );

    PackedVector2Array points;
    points.push_back(Vector2(0.0f, -9.0f));
    points.push_back(Vector2(8.0f, -5.0f));
    points.push_back(Vector2(7.0f, 5.0f));
    points.push_back(Vector2(0.0f, 10.0f));
    points.push_back(Vector2(-7.0f, 5.0f));
    points.push_back(Vector2(-8.0f, -5.0f));

    draw_colored_polygon(points, Color(1, 1, 1));
}



#ifndef VICTORY_EFFECT_H
#define VICTORY_EFFECT_H

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class VictoryEffect : public Node2D {
    GDCLASS(VictoryEffect, Node2D)

private:
    String winner_text = "PLAYER WINS!";
    Color winner_color = Color(0.0f, 0.85f, 1.0f);

    float elapsed_time = 0.0f;
    float duration = 3.0f;

    bool playing = false;

protected:
    static void _bind_methods();

public:
    VictoryEffect();
    ~VictoryEffect();

    void play_victory(String text, Color color);

    void _ready() override;
    void _process(double delta) override;
    void _draw() override;
};

}

#endif


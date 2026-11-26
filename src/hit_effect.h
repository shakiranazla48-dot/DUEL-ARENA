
#ifndef HIT_EFFECT_H
#define HIT_EFFECT_H

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/vector2.hpp>

namespace godot {

class HitEffect : public Node2D {
    GDCLASS(HitEffect, Node2D)

private:
    Color effect_color = Color(0.0f, 0.8f, 1.0f);

    float elapsed_time = 0.0f;
    float duration = 0.7f;

    float damage_amount = 20.0f;

protected:
    static void _bind_methods();

public:
    HitEffect();
    ~HitEffect();

    void set_effect_color(Color value);
    Color get_effect_color() const;

    void set_damage_amount(float value);
    float get_damage_amount() const;

    void _ready() override;
    void _process(double delta) override;
    void _draw() override;
};

}

#endif


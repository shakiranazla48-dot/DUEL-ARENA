
#ifndef SHIELD_ORB_H
#define SHIELD_ORB_H

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/variant/color.hpp>

namespace godot {

class ShieldOrb : public Area2D {
    GDCLASS(ShieldOrb, Area2D)

private:
    float animation_time = 0.0f;
    float pulse_scale = 1.0f;

    void on_body_entered(Node2D *body);

protected:
    static void _bind_methods();

public:
    ShieldOrb();
    ~ShieldOrb();

    void _ready() override;
    void _process(double delta) override;
    void _draw() override;
};

}

#endif



#ifndef HEALTH_ORB_H
#define HEALTH_ORB_H

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/variant/color.hpp>

namespace godot {

class HealthOrb : public Area2D {
    GDCLASS(HealthOrb, Area2D)

private:
    int heal_amount = 25;

    float animation_time = 0.0f;

    Color orb_color = Color(0.1f, 1.0f, 0.4f);

    void _on_body_entered(Node2D *body);

protected:
    static void _bind_methods();

public:
    HealthOrb();
    ~HealthOrb();

    void _ready() override;
    void _process(double delta) override;
    void _draw() override;
};

}

#endif


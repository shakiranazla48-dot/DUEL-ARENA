
#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/vector2.hpp>

namespace godot {

class Projectile : public Area2D {
    GDCLASS(Projectile, Area2D)

private:
    Vector2 direction = Vector2(1, 0);

    float speed = 600.0f;

    Color projectile_color = Color(0.05f, 0.75f, 1.0f);

    double lifetime = 2.0;
    double elapsed_time = 0.0;

    int damage = 20;

    int owner_id = 0;

protected:
    static void _bind_methods();

public:
    Projectile();
    ~Projectile();

    void set_direction(Vector2 value);
    Vector2 get_direction() const;

    void set_speed(float value);
    float get_speed() const;

    void set_projectile_color(Color value);
    Color get_projectile_color() const;

    void set_owner_id(int value);
    int get_owner_id() const;

    void _ready() override;
    void _physics_process(double delta) override;

    void _on_body_entered(Node2D *body);

    void _draw() override;
};

}

#endif


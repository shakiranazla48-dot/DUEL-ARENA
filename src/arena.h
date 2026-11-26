
#ifndef ARENA_H
#define ARENA_H

#include <godot_cpp/classes/node2d.hpp>

namespace godot {

class Arena : public Node2D {
    GDCLASS(Arena, Node2D)

private:
    float animation_time = 0.0f;

protected:
    static void _bind_methods();

public:
    Arena();
    ~Arena();

    void _ready() override;
    void _process(double delta) override;
    void _draw() override;
};

}

#endif


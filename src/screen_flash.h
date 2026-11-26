
#ifndef SCREEN_FLASH_H
#define SCREEN_FLASH_H

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/variant/color.hpp>

namespace godot {

class ScreenFlash : public Node2D {
    GDCLASS(ScreenFlash, Node2D)

private:
    Color flash_color = Color(0.0f, 0.8f, 1.0f, 0.0f);

    float elapsed_time = 0.0f;
    float duration = 0.18f;

    bool playing = false;

protected:
    static void _bind_methods();

public:
    ScreenFlash();
    ~ScreenFlash();

    void play_flash(Color value);

    void _ready() override;
    void _process(double delta) override;
    void _draw() override;
};

}

#endif


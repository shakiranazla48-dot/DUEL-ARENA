
#include "register_types.h"

#include "arena.h"
#include "player.h"
#include "projectile.h"
#include "game_manager.h"
#include "hit_effect.h"
#include "screen_flash.h"
#include "victory_effect.h"
#include "health_orb.h"
#include "shield_orb.h"

#include <godot_cpp/godot.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void initialize_duel_arena(ModuleInitializationLevel p_level) {

    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }

    ClassDB::register_class<Arena>();
    ClassDB::register_class<Player>();
    ClassDB::register_class<Projectile>();
    ClassDB::register_class<GameManager>();
    ClassDB::register_class<HitEffect>();
    ClassDB::register_class<ScreenFlash>();
    ClassDB::register_class<VictoryEffect>();

    // HEALTH ORB
    ClassDB::register_class<HealthOrb>();

    // SHIELD ORB
    ClassDB::register_class<ShieldOrb>();

    UtilityFunctions::print("DUEL ARENA C++ BERHASIL TERHUBUNG!");
    UtilityFunctions::print("PROJECTILE BERHASIL DIDAFTARKAN!");
    UtilityFunctions::print("GAME MANAGER BERHASIL DIDAFTARKAN!");
    UtilityFunctions::print("HIT EFFECT BERHASIL DIDAFTARKAN!");
    UtilityFunctions::print("SCREEN FLASH BERHASIL DIDAFTARKAN!");
    UtilityFunctions::print("VICTORY EFFECT BERHASIL DIDAFTARKAN!");
    UtilityFunctions::print("HEALTH ORB BERHASIL DIDAFTARKAN!");
    UtilityFunctions::print("SHIELD ORB BERHASIL DIDAFTARKAN!");
}

void uninitialize_duel_arena(ModuleInitializationLevel p_level) {

    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }
}

extern "C" {

GDExtensionBool GDE_EXPORT duel_arena_library_init(
    GDExtensionInterfaceGetProcAddress p_get_proc_address,
    GDExtensionClassLibraryPtr p_library,
    GDExtensionInitialization *r_initialization
) {

    GDExtensionBinding::InitObject init_obj(
        p_get_proc_address,
        p_library,
        r_initialization
    );

    init_obj.register_initializer(initialize_duel_arena);
    init_obj.register_terminator(uninitialize_duel_arena);

    init_obj.set_minimum_library_initialization_level(
        MODULE_INITIALIZATION_LEVEL_SCENE
    );

    return init_obj.init();
}

}


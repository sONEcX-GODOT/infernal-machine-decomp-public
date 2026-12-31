#include "JonesCore.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>
#include <cmath>

using namespace godot;

void JonesCore::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_engine_info"), &JonesCore::get_engine_info);
	ClassDB::bind_method(D_METHOD("reset_player", "pos"), &JonesCore::reset_player);
	ClassDB::bind_method(D_METHOD("step_physics", "delta", "wish_dir", "jump_pressed", "crouch_pressed"), &JonesCore::step_physics);
	ClassDB::bind_method(D_METHOD("get_player_state"), &JonesCore::get_player_state);
}

JonesCore::JonesCore() {
	player_pos = Vector3(0.0f, 0.0f, 0.0f);
	player_vel = Vector3(0.0f, 0.0f, 0.0f);
	player_yaw = 0.0f;
	is_grounded = true;
	current_anim = "in_stand";
}

JonesCore::~JonesCore() {
}

String JonesCore::get_engine_info() const {
	return "Jones3D Native Core (64-bit) connected to Godot!";
}

void JonesCore::reset_player(const Vector3 &pos) {
	player_pos = pos;
	player_vel = Vector3(0.0f, 0.0f, 0.0f);
	is_grounded = true;
	current_anim = "in_stand";
}

void JonesCore::step_physics(float delta, const Vector3 &wish_dir, bool jump_pressed, bool crouch_pressed) {
	const float move_speed = crouch_pressed ? 1.45f : 6.0f;
	player_vel.x = wish_dir.x * move_speed;
	player_vel.z = wish_dir.z * move_speed;

	if (wish_dir.length_squared() > 0.01f) {
		player_yaw = std::atan2(-wish_dir.x, -wish_dir.z);
		current_anim = crouch_pressed ? "in_crawl_fwd" : "in_run_fwd";
	} else {
		current_anim = crouch_pressed ? "in_crawl_idle" : "in_stand";
	}

	if (is_grounded && jump_pressed && !crouch_pressed) {
		player_vel.y = 6.4f;
		is_grounded = false;
		current_anim = "in_jump_up";
	}

	if (!is_grounded) {
		player_vel.y -= 15.0f * delta;
	}

	player_pos += player_vel * delta;

	if (player_pos.y <= 0.0f) {
		player_pos.y = 0.0f;
		player_vel.y = 0.0f;
		is_grounded = true;
	}
}

Dictionary JonesCore::get_player_state() const {
	Dictionary state;
	state["pos"] = player_pos;
	state["vel"] = player_vel;
	state["yaw"] = player_yaw;
	state["grounded"] = is_grounded;
	state["anim"] = current_anim;
	return state;
}

extern "C" {
GDExtensionBool GDE_EXPORT jones3d_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
	godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);
	init_obj.register_initializer([](ModuleInitializationLevel p_level) {
		if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
			return;
		}
		ClassDB::register_class<JonesCore>();
	});
	init_obj.register_terminator([](ModuleInitializationLevel p_level) {});
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);
	return init_obj.init();
}
}

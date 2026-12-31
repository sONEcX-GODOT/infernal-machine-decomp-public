#ifndef JONES_CORE_H
#define JONES_CORE_H

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

class JonesCore : public RefCounted {
	GDCLASS(JonesCore, RefCounted)

private:
	Vector3 player_pos;
	Vector3 player_vel;
	float player_yaw;
	bool is_grounded;
	String current_anim;

protected:
	static void _bind_methods();

public:
	JonesCore();
	~JonesCore();

	String get_engine_info() const;
	void reset_player(const Vector3 &pos);
	void step_physics(float delta, const Vector3 &wish_dir, bool jump_pressed, bool crouch_pressed);
	Dictionary get_player_state() const;
};

}

#endif

#pragma once

#include <cstdint>
#include <functional>
#include <utility>

#include <glm/vec2.hpp>

class GameObject;

namespace Physics {
enum class CollisionDirection : uint8_t {
	Top,
	Bottom,
	Left,
	Right
};

//Axes Aligned Bounding Box
struct AABB {
	AABB(const glm::vec2 &a_bottom_left, const glm::vec2 &a_top_right)
		: bottom_left(a_bottom_left)
		, top_right(a_top_right) {}
	glm::vec2 bottom_left;
	glm::vec2 top_right;
};

struct Collider {
	using Callback = std::function<void(const GameObject &, const CollisionDirection)>;

	Collider(const AABB &a_bounding_box, Callback a_collision_callback = {})
		: bounding_box(a_bounding_box)
		, is_active(true)
		, collision_callback(a_collision_callback) {}

	Collider(const glm::vec2 &bottom_left, const glm::vec2 &top_right, Callback a_collision_callback = {})
		: bounding_box(bottom_left, top_right)
		, is_active(true)
		, collision_callback(a_collision_callback) {}

	AABB bounding_box;
	bool is_active;
	Callback collision_callback;
};

// Checks whether two colliders overlap once their owning objects are placed at
// the given positions. Touching edges are not treated as an intersection.
inline bool CheckIntersection(const Collider &collider1, const glm::vec2 &position1,
							  const Collider &collider2, const glm::vec2 &position2) {
	const glm::vec2 collider1_bottom_left_world = collider1.bounding_box.bottom_left + position1;
	const glm::vec2 collider1_top_right_world = collider1.bounding_box.top_right + position1;

	const glm::vec2 collider2_bottom_left_world = collider2.bounding_box.bottom_left + position2;
	const glm::vec2 collider2_top_right_world = collider2.bounding_box.top_right + position2;

	if (collider1_bottom_left_world.x >= collider2_top_right_world.x) {
		return false;
	}
	if (collider1_top_right_world.x <= collider2_bottom_left_world.x) {
		return false;
	}
	if (collider1_bottom_left_world.y >= collider2_top_right_world.y) {
		return false;
	}
	if (collider1_top_right_world.y <= collider2_bottom_left_world.y) {
		return false;
	}
	return true;
}

// Returns {direction the moving object faces, direction facing the obstacle}.
inline std::pair<CollisionDirection, CollisionDirection> GetOppositeCollisionDirections(const glm::vec2 &direction) {
	CollisionDirection main_collision_direction = CollisionDirection::Right;
	CollisionDirection opposite_collision_direction = CollisionDirection::Left;
	if (direction.x < 0) {
		main_collision_direction = CollisionDirection::Left;
		opposite_collision_direction = CollisionDirection::Right;
	} else if (direction.y > 0) {
		main_collision_direction = CollisionDirection::Bottom;
		opposite_collision_direction = CollisionDirection::Top;
	} else if (direction.y < 0) {
		main_collision_direction = CollisionDirection::Top;
		opposite_collision_direction = CollisionDirection::Bottom;
	}
	return { main_collision_direction, opposite_collision_direction };
}
}  // namespace Physics

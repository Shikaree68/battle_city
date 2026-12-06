#include "physics_engine.h"
#include "../Game/GameObjects/game_object_interface.h"
#include "../Game/GameStates/level.h"

namespace Physics {
std::unordered_set<std::shared_ptr<GameObject>> PhysicsEngine::dynamic_objects_;
std::shared_ptr<Level> PhysicsEngine::level_;

void PhysicsEngine::Initialize() {}

void PhysicsEngine::Terminate() {
	dynamic_objects_.clear();
	level_.reset();
}

void PhysicsEngine::Update(const double delta) {
	for (auto &dynamic_object : dynamic_objects_) {
		if (!(dynamic_object->GetVelocity() > 0.)) {
			continue;
		}

		AlignDynamicObject(dynamic_object);

		auto [dynamic_object_collision_direction, object_collision_direction] =
			GetOppositeCollisionDirections(dynamic_object->GetDirection());

		bool has_collision = false;
		const auto new_position = dynamic_object->GetPosition() +
			dynamic_object->GetDirection() * static_cast<float>(dynamic_object->GetVelocity() * delta);
		const auto &colliders = dynamic_object->GetColliders();
		auto near_objects_to_check = level_->GetObjectsInArea(new_position, new_position + dynamic_object->GetSize());

		for (const auto &dynamic_object_collider : colliders) {
			for (const auto &near_object : near_objects_to_check) {
				const auto &colliders_to_check = near_object->GetColliders();
				if (near_object->CheckCanCollide(dynamic_object->GetType()) && !colliders_to_check.empty()) {
					for (const auto &near_object_collider : colliders_to_check) {
						if (near_object_collider.is_active && CheckIntersection(dynamic_object_collider, new_position, near_object_collider, near_object->GetPosition())) {
							has_collision = true;
							if (near_object_collider.collision_callback) {
								near_object_collider.collision_callback(*dynamic_object, object_collision_direction);
							}
							if (dynamic_object_collider.collision_callback) {
								dynamic_object_collider.collision_callback(*near_object, dynamic_object_collision_direction);
							}
						}
					}
				}
			}
		}

		if (!has_collision) {
			dynamic_object->SetPosition(new_position);
		} else {
			AlignDynamicObject(dynamic_object);
		}
	}
}

void PhysicsEngine::AddDynamicGameObject(std::shared_ptr<GameObject> game_object) {
	dynamic_objects_.insert(std::move(game_object));
}

void PhysicsEngine::SetCurrentLevel(std::shared_ptr<Level> level) {
	level_.swap(level);
	dynamic_objects_.clear();
	level_->InitPhysics();
}

void PhysicsEngine::AlignDynamicObject(std::shared_ptr<GameObject> dynamic_object) {
	if (dynamic_object->GetDirection().x != 0.f) {
		dynamic_object->SetPosition({ dynamic_object->GetPosition().x,
									static_cast<uint32_t>(dynamic_object->GetPosition().y / 4.f + 0.5f) * 4.f });
	} else if (dynamic_object->GetDirection().y != 0.f) {
		dynamic_object->SetPosition({ static_cast<uint32_t>(dynamic_object->GetPosition().x / 4.f + 0.5f) * 4.f,
									dynamic_object->GetPosition().y });
	}
}
}  // namespace Physics

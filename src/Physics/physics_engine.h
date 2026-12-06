#pragma once

#include "collision.h"

#include <memory>
#include <unordered_set>

class GameObject;
class Level;

namespace Physics {
class PhysicsEngine {
public:
	~PhysicsEngine() = delete;
	PhysicsEngine() = delete;
	PhysicsEngine(const PhysicsEngine &) = delete;
	PhysicsEngine &operator=(const PhysicsEngine &) = delete;
	PhysicsEngine &operator=(PhysicsEngine &&) = delete;
	PhysicsEngine(PhysicsEngine &&) = delete;

	static void Initialize();
	static void Terminate();

	static void Update(const double delta);
	static void AddDynamicGameObject(std::shared_ptr<GameObject> game_object);
	static void SetCurrentLevel(std::shared_ptr<Level> level);

private:
	static std::unordered_set<std::shared_ptr<GameObject>> dynamic_objects_;
	static std::shared_ptr<Level> level_;
	static void AlignDynamicObject(std::shared_ptr<GameObject> dynamic_object);
};
}  // namespace Physics

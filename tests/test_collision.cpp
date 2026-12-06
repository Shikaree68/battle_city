#include <gtest/gtest.h>

#include "Physics/collision.h"

namespace {
using Physics::CheckIntersection;
using Physics::Collider;
using Physics::CollisionDirection;

Collider Box(float left, float bottom, float right, float top) {
	return Collider(glm::vec2{left, bottom}, glm::vec2{right, top});
}
}  // namespace

TEST(Collision, SamePositionIntersects) {
	const Collider box = Box(0.f, 0.f, 16.f, 16.f);
	EXPECT_TRUE(CheckIntersection(box, glm::vec2{0.f, 0.f}, box, glm::vec2{0.f, 0.f}));
}

TEST(Collision, PartialOverlapIntersects) {
	const Collider first = Box(0.f, 0.f, 16.f, 16.f);
	const Collider second = Box(8.f, 8.f, 24.f, 24.f);
	EXPECT_TRUE(CheckIntersection(first, glm::vec2{0.f, 0.f}, second, glm::vec2{0.f, 0.f}));
}

TEST(Collision, TouchingEdgesDoNotIntersect) {
	const Collider first = Box(0.f, 0.f, 16.f, 16.f);
	const Collider right_neighbour = Box(16.f, 0.f, 32.f, 16.f);
	const Collider top_neighbour = Box(0.f, 16.f, 16.f, 32.f);

	EXPECT_FALSE(CheckIntersection(first, glm::vec2{0.f, 0.f}, right_neighbour, glm::vec2{0.f, 0.f}));
	EXPECT_FALSE(CheckIntersection(first, glm::vec2{0.f, 0.f}, top_neighbour, glm::vec2{0.f, 0.f}));
}

TEST(Collision, DisjointBoxesDoNotIntersect) {
	const Collider first = Box(0.f, 0.f, 16.f, 16.f);
	const Collider second = Box(100.f, 100.f, 116.f, 116.f);
	EXPECT_FALSE(CheckIntersection(first, glm::vec2{0.f, 0.f}, second, glm::vec2{0.f, 0.f}));
}

TEST(Collision, ContainedBoxIntersects) {
	const Collider outer = Box(0.f, 0.f, 32.f, 32.f);
	const Collider inner = Box(8.f, 8.f, 16.f, 16.f);
	EXPECT_TRUE(CheckIntersection(outer, glm::vec2{0.f, 0.f}, inner, glm::vec2{0.f, 0.f}));
}

TEST(Collision, ObjectPositionIsAppliedToCollider) {
	const Collider first = Box(0.f, 0.f, 16.f, 16.f);
	const Collider second = Box(0.f, 0.f, 16.f, 16.f);

	EXPECT_TRUE(CheckIntersection(first, glm::vec2{10.f, 0.f}, second, glm::vec2{0.f, 0.f}));
	EXPECT_FALSE(CheckIntersection(first, glm::vec2{32.f, 0.f}, second, glm::vec2{0.f, 0.f}));
}

TEST(CollisionDirections, HorizontalMovement) {
	auto right = Physics::GetOppositeCollisionDirections(glm::vec2{1.f, 0.f});
	EXPECT_EQ(right.first, CollisionDirection::Right);
	EXPECT_EQ(right.second, CollisionDirection::Left);

	auto left = Physics::GetOppositeCollisionDirections(glm::vec2{-1.f, 0.f});
	EXPECT_EQ(left.first, CollisionDirection::Left);
	EXPECT_EQ(left.second, CollisionDirection::Right);
}

TEST(CollisionDirections, VerticalMovement) {
	auto down = Physics::GetOppositeCollisionDirections(glm::vec2{0.f, 1.f});
	EXPECT_EQ(down.first, CollisionDirection::Bottom);
	EXPECT_EQ(down.second, CollisionDirection::Top);

	auto up = Physics::GetOppositeCollisionDirections(glm::vec2{0.f, -1.f});
	EXPECT_EQ(up.first, CollisionDirection::Top);
	EXPECT_EQ(up.second, CollisionDirection::Bottom);
}

TEST(CollisionDirections, StillObjectFallsBackToRight) {
	auto none = Physics::GetOppositeCollisionDirections(glm::vec2{0.f, 0.f});
	EXPECT_EQ(none.first, CollisionDirection::Right);
	EXPECT_EQ(none.second, CollisionDirection::Left);
}

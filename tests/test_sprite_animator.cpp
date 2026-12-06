#include <gtest/gtest.h>

#include <vector>

#include "Renderer/sprite_animator.h"

namespace {
RenderEngine::SpriteAnimator MakeAnimator(std::vector<double> durations) {
	return RenderEngine::SpriteAnimator(std::move(durations));
}
}  // namespace

TEST(SpriteAnimator, TotalDurationIsTheSumOfFrames) {
	auto animator = MakeAnimator({0.1, 0.2, 0.3});
	EXPECT_DOUBLE_EQ(animator.GetTotalDuration(), 0.6);
}

TEST(SpriteAnimator, StartsAtTheFirstFrame) {
	auto animator = MakeAnimator({0.1, 0.2, 0.3});
	EXPECT_EQ(animator.GetCurrentFrame(), 0u);
}

TEST(SpriteAnimator, AdvancesUsingTheDurationOfTheNextFrame) {
	// Regression test: the animator used to read the duration of frame 0 forever.
	auto animator = MakeAnimator({0.5, 0.05});

	animator.Update(0.5);
	EXPECT_EQ(animator.GetCurrentFrame(), 1u);

	animator.Update(0.03);
	EXPECT_EQ(animator.GetCurrentFrame(), 1u);

	animator.Update(0.03);
	EXPECT_EQ(animator.GetCurrentFrame(), 0u);
}

TEST(SpriteAnimator, WrapsAroundAfterTheLastFrame) {
	auto animator = MakeAnimator({0.1, 0.1});

	animator.Update(0.25);
	EXPECT_EQ(animator.GetCurrentFrame(), 0u);
}

TEST(SpriteAnimator, ResetReturnsToTheFirstFrame) {
	auto animator = MakeAnimator({0.1, 0.1});
	animator.Update(0.15);
	ASSERT_EQ(animator.GetCurrentFrame(), 1u);

	animator.Reset();
	EXPECT_EQ(animator.GetCurrentFrame(), 0u);
}

TEST(SpriteAnimator, ZeroDurationDoesNotHang) {
	auto animator = MakeAnimator({0.0});
	animator.Update(1.0);
	EXPECT_EQ(animator.GetCurrentFrame(), 0u);
}

TEST(SpriteAnimator, EmptyAnimationIsIgnored) {
	auto animator = MakeAnimator({});
	animator.Update(1.0);
	EXPECT_EQ(animator.GetCurrentFrame(), 0u);
	EXPECT_DOUBLE_EQ(animator.GetTotalDuration(), 0.0);
}

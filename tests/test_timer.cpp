#include <gtest/gtest.h>

#include "System/timer.h"

TEST(Timer, DoesNotFireBeforeStart) {
	int calls = 0;
	Timer timer;
	timer.SetCallback([&calls] { ++calls; });

	timer.Update(1.0);

	EXPECT_EQ(calls, 0);
}

TEST(Timer, FiresOnceAfterDuration) {
	int calls = 0;
	Timer timer;
	timer.SetCallback([&calls] { ++calls; });

	timer.Start(1.0);
	timer.Update(0.4);
	EXPECT_EQ(calls, 0);

	timer.Update(0.6);
	EXPECT_EQ(calls, 1);
}

TEST(Timer, DoesNotFireAgainWithoutRestart) {
	int calls = 0;
	Timer timer;
	timer.SetCallback([&calls] { ++calls; });

	timer.Start(0.5);
	timer.Update(0.5);
	timer.Update(10.0);

	EXPECT_EQ(calls, 1);
}

TEST(Timer, EmptyCallbackDoesNotThrow) {
	Timer timer;
	timer.Start(0.1);

	EXPECT_NO_THROW(timer.Update(1.0));
}

TEST(Timer, RestartResetsCountdown) {
	int calls = 0;
	Timer timer;
	timer.SetCallback([&calls] { ++calls; });

	timer.Start(1.0);
	timer.Update(0.9);
	timer.Start(1.0);
	timer.Update(0.9);
	EXPECT_EQ(calls, 0);

	timer.Update(0.1);
	EXPECT_EQ(calls, 1);
}

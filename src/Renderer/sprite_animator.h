#pragma once

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

namespace RenderEngine {
class Sprite;

class SpriteAnimator {
public:
	explicit SpriteAnimator(std::shared_ptr<Sprite> sprite);
	explicit SpriteAnimator(std::vector<double> frame_durations)
		: frame_durations_(std::move(frame_durations))
		, current_frame_(0)
		, current_frame_duration_(frame_durations_.empty() ? 0. : frame_durations_.front())
		, current_animation_time_(0.) {
		for (const double duration : frame_durations_) {
			total_duration_ += duration;
		}
	}

	size_t GetCurrentFrame() const {
		return current_frame_;
	}

	double GetTotalDuration() const {
		return total_duration_;
	}

	void Update(const double delta) {
		if (frame_durations_.empty()) {
			return;
		}

		current_animation_time_ += delta;
		while (current_animation_time_ >= current_frame_duration_) {
			// A zero-length frame would never let the animation advance.
			if (current_frame_duration_ <= 0.) {
				break;
			}
			current_animation_time_ -= current_frame_duration_;
			current_frame_ = (current_frame_ + 1) % frame_durations_.size();
			current_frame_duration_ = frame_durations_[current_frame_];
		}
	}

	void Reset() {
		current_frame_ = 0;
		current_frame_duration_ = frame_durations_.empty() ? 0. : frame_durations_.front();
		current_animation_time_ = 0.;
	}

private:
	std::vector<double> frame_durations_;
	size_t current_frame_ = 0;
	double current_frame_duration_ = 0.;
	double current_animation_time_ = 0.;
	double total_duration_ = 0.;
};
}  // namespace RenderEngine

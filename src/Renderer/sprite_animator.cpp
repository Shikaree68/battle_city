#include "sprite_animator.h"
#include "sprite.h"

namespace RenderEngine {
namespace {
std::vector<double> GetFrameDurations(const Sprite &sprite) {
	std::vector<double> durations;
	durations.reserve(sprite.GetFramesCount());
	for (size_t frame_id = 0; frame_id < sprite.GetFramesCount(); ++frame_id) {
		durations.push_back(sprite.GetFrameDuration(frame_id));
	}
	return durations;
}
}  // namespace

SpriteAnimator::SpriteAnimator(std::shared_ptr<Sprite> sprite)
	: SpriteAnimator(GetFrameDurations(*sprite)) {}
}  // namespace RenderEngine

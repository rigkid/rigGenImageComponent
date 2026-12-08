#pragma once

#include <cstdint>
#include <entt/entt.hpp>
#include <string>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Authored image-generation job. Speaks `rig.genimage.request`.
 * @details Portable fields only. PNG bytes, tokens, `sd-cli` paths, sampler/VAE
 * flags, and live worker progress stay host-side on **rigGenImage**.
 * `trigger` rising above 0.5 queues a job when idle and past `cooldownSec`.
 * `strength` drives img2img denoise (chaos maps here at 60 fps via Float Ref).
 */
struct CGenImageJob {
	enum class Mode : int { TextToImage = 0, ImageToImage = 1, Inpaint = 2 };

	Mode mode = Mode::ImageToImage;
	std::string prompt;
	std::string negativePrompt;
	std::string modelId;
	int width = 128;
	int height = 128;
	int steps = 2;
	float cfgScale = 0.f; ///< <= 0 = backend default
	int64_t seed = -1;	  ///< -1 = random / derived
	float strength = 0.55f;
	entt::entity source{entt::null};
	entt::entity target{entt::null};
	float cooldownSec = 5.f;
	float trigger = 0.f;

	std::vector<sProp> GetProperties() {
		static const char* const kMode[] = {"text_to_image", "image_to_image", "inpaint"};
		return {{0, "mode", EPT_ENUM, reinterpret_cast<int*>(&mode), kMode, 3},
				{1, "prompt", EPT_STRING, &prompt},
				{2, "negativePrompt", EPT_STRING, &negativePrompt},
				{3, "modelId", EPT_STRING, &modelId},
				{4, "width", EPT_INT, &width},
				{5, "height", EPT_INT, &height},
				{6, "steps", EPT_INT, &steps},
				{7, "cfgScale", EPT_FLOAT, &cfgScale},
				{8, "strength", EPT_FLOAT, &strength},
				{9, "cooldownSec", EPT_FLOAT, &cooldownSec},
				{10, "trigger", EPT_FLOAT, &trigger}};
	}
};

} // namespace ecs
} // namespace rigkit

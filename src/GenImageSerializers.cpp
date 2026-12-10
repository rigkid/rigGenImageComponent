#include "GenImageSerializers.h"

#include "ecs/AddSerializer.h"
#include "ecs/EntityIdRemap.h"
#include "CGenImageJob.h"

#include <string>
#include <unordered_map>

namespace rigkit {
namespace genimage {
namespace {

using project::entityIdFromString;
using project::EntityIdMap;
using project::entityIdString;
using project::ordered_json;

std::unordered_map<entt::entity, std::string> gPendingSource;
std::unordered_map<entt::entity, std::string> gPendingTarget;

void remapEntityField(entt::entity& e, const EntityIdMap& idMap) {
	if (e == entt::null) {
		return;
	}
	const auto it = idMap.find(static_cast<std::uint32_t>(e));
	e = (it != idMap.end()) ? it->second : entt::null;
}

const char* modeToString(ecs::CGenImageJob::Mode m) {
	switch (m) {
	case ecs::CGenImageJob::Mode::TextToImage:
		return "text_to_image";
	case ecs::CGenImageJob::Mode::Inpaint:
		return "inpaint";
	default:
		return "image_to_image";
	}
}

ecs::CGenImageJob::Mode modeFromString(const std::string& s) {
	if (s == "text_to_image") {
		return ecs::CGenImageJob::Mode::TextToImage;
	}
	if (s == "inpaint") {
		return ecs::CGenImageJob::Mode::Inpaint;
	}
	return ecs::CGenImageJob::Mode::ImageToImage;
}

bool serializeJob(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CGenImageJob>(e)) {
		return false;
	}
	const auto& c = reg.get<ecs::CGenImageJob>(e);
	j["mode"] = modeToString(c.mode);
	j["prompt"] = c.prompt;
	if (!c.negativePrompt.empty()) {
		j["negativePrompt"] = c.negativePrompt;
	}
	if (!c.modelId.empty()) {
		j["modelId"] = c.modelId;
	}
	j["width"] = c.width;
	j["height"] = c.height;
	j["steps"] = c.steps;
	if (c.cfgScale > 0.f) {
		j["cfgScale"] = c.cfgScale;
	}
	j["seed"] = c.seed;
	j["strength"] = c.strength;
	j["cooldownSec"] = c.cooldownSec;
	j["trigger"] = c.trigger;
	if (c.source != entt::null) {
		j["source"] = entityIdString(c.source);
	}
	if (c.target != entt::null) {
		j["target"] = entityIdString(c.target);
	}
	return true;
}

bool deserializeJob(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CGenImageJob c;
	if (j.contains("mode") && j["mode"].is_string()) {
		c.mode = modeFromString(j["mode"].get<std::string>());
	}
	c.prompt = j.value("prompt", c.prompt);
	c.negativePrompt = j.value("negativePrompt", c.negativePrompt);
	c.modelId = j.value("modelId", c.modelId);
	c.width = j.value("width", c.width);
	c.height = j.value("height", c.height);
	c.steps = j.value("steps", c.steps);
	c.cfgScale = j.value("cfgScale", c.cfgScale);
	c.seed = j.value("seed", c.seed);
	c.strength = j.value("strength", c.strength);
	c.cooldownSec = j.value("cooldownSec", c.cooldownSec);
	c.trigger = j.value("trigger", c.trigger);
	if (j.contains("source") && j["source"].is_string()) {
		const auto id = j["source"].get<std::string>();
		c.source = entityIdFromString(id);
		if (c.source == entt::null && !id.empty()) {
			gPendingSource[e] = id;
		}
	}
	if (j.contains("target") && j["target"].is_string()) {
		const auto id = j["target"].get<std::string>();
		c.target = entityIdFromString(id);
		if (c.target == entt::null && !id.empty()) {
			gPendingTarget[e] = id;
		}
	}
	reg.emplace_or_replace<ecs::CGenImageJob>(e, c);
	return true;
}

void remapJob(entt::registry& reg, const EntityIdMap& idMap) {
	for (auto e : reg.view<ecs::CGenImageJob>()) {
		auto& c = reg.get<ecs::CGenImageJob>(e);
		remapEntityField(c.source, idMap);
		remapEntityField(c.target, idMap);
	}
}

void resolveJob(entt::registry& reg, const std::unordered_map<std::string, entt::entity>& byDoc) {
	for (auto it = gPendingSource.begin(); it != gPendingSource.end();) {
		if (reg.valid(it->first) && reg.all_of<ecs::CGenImageJob>(it->first)) {
			const auto found = byDoc.find(it->second);
			if (found != byDoc.end()) {
				reg.get<ecs::CGenImageJob>(it->first).source = found->second;
			}
		}
		it = gPendingSource.erase(it);
	}
	for (auto it = gPendingTarget.begin(); it != gPendingTarget.end();) {
		if (reg.valid(it->first) && reg.all_of<ecs::CGenImageJob>(it->first)) {
			const auto found = byDoc.find(it->second);
			if (found != byDoc.end()) {
				reg.get<ecs::CGenImageJob>(it->first).target = found->second;
			}
		}
		it = gPendingTarget.erase(it);
	}
}

void clearPending() {
	gPendingSource.clear();
	gPendingTarget.clear();
}

} // namespace

void registerProjectSerializers(project::ComponentSerializerRegistry& registry) {
	project::addSerializer<ecs::CGenImageJob>(registry, "GenImageJob", "rig.genimage.request",
											  serializeJob, deserializeJob, remapJob, {},
											  resolveJob, [](entt::registry&) { clearPending(); });
}

} // namespace genimage
} // namespace rigkit

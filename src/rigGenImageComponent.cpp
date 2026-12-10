#include "rigGenImageComponent.h"

#include <memory>
#include <spdlog/spdlog.h>
#include "core/RigKitEngine.h"
#include "core/pack/MPack.h"
#include "core/pack/PackRegistry.h"
#include "ecs/MEcs.h"
#include "CGenImageJob.h"
#include "GenImageSerializers.h"

namespace rigkit {

rigGenImageComponent::rigGenImageComponent() : IPack("rigGenImageComponent") {}

bool rigGenImageComponent::init() {
	spdlog::info("[rigGenImageComponent] init (data-only)");
	return true;
}

void rigGenImageComponent::setup() {
	auto* engine = getEngine();
	if (!engine) {
		return;
	}
	auto* ecs = engine->getECSManager();
	if (!ecs) {
		return;
	}

	ecs->registerComponent<ecs::CGenImageJob>("GenImageJob", true);

	genimage::registerProjectSerializers(ecs->serializers());
	spdlog::info("[rigGenImageComponent] filed CGenImageJob .rig codec");

	spdlog::info("[rigGenImageComponent] announced GenImageJob");
}

} // namespace rigkit

namespace {
struct rigGenImageComponentRegistrar {
	rigGenImageComponentRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigGenImageComponent", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigGenImageComponent>());
		});
	}
};
static rigGenImageComponentRegistrar rigGenImageComponent_auto_reg;
} // namespace

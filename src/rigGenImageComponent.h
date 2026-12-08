#pragma once

#include "core/pack/IPack.h"

namespace rigkit {

/**
 * @brief Image-generation request PODs. Data only.
 * @details Registers `CGenImageJob` (`rig.genimage.request`). Does not link
 * curl, diffusion engines, or GPU. **rigGenImage** files the `.rig` codec and
 * runs backends.
 */
class rigGenImageComponent : public IPack {
  public:
	rigGenImageComponent();
	bool init() override;
	void setup() override;
};

} // namespace rigkit

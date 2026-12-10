#pragma once

/**
 * @file
 * @brief Register `CGenImageJob` codecs on a document serializer registry.
 * @details Call from **rigGenImageComponent** setup with `ecs->serializers()`.
 */

namespace rigkit {
namespace project {
class ComponentSerializerRegistry;
}

namespace genimage {

void registerProjectSerializers(project::ComponentSerializerRegistry& registry);

} // namespace genimage
} // namespace rigkit

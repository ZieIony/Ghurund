#include "ghe2dpch.h"
#include "SpriteRenderingSystem.h"

#include "engine/2d/graphics/camera/CameraSystem2D.h"
#include "engine/2d/graphics/sprite/SpriteComponent.h"
#include "engine/2d/graphics/transform/TransformComponent2D.h"
#include "engine/2d/graphics/transform/TransformSystem2D.h"
#include "engine/ecs/World.h"
#include "engine/graphics/rendering/ObjectParameters.h"

namespace Ghurund::Engine::_2D {
    const Ghurund::Core::Type& SpriteRenderingSystem::GET_TYPE() {
        static const Ghurund::Core::Type TYPE = TypeBuilder<SpriteRenderingSystem>()
            .withSupertype(__super::GET_TYPE());

        return TYPE;
    }

    const Array<std::reference_wrapper<const Ghurund::Core::Type>>& SpriteRenderingSystem::getDependencies_internal() const {
        static Array<std::reference_wrapper<const Ghurund::Core::Type>> dependencies = { TransformSystem2D::TYPE, CameraSystem2D::TYPE };
        return dependencies;
    }

    void SpriteRenderingSystem::queueDraw(RenderingContext& renderingContext) {
        RenderGroup group = DrawGroup();
        group.Camera = camera;

        auto view = world.Scene->entityRegistry.view<const TransformComponent2D, SpriteComponent>().each();
        for (auto [id, transform, sprite] : view) {
            if (!sprite.Mesh || !sprite.Material)
                continue;

            ObjectParameters objParameters;
			sprite.update(transform, objParameters);

			sprite.cull(camera->ViewBox);

			if (sprite.IsCulled)
				continue;

			auto& object = sprite;
			renderingContext.setParameters(object.Id, objParameters);
			BatchId batchId = { object.Mesh->id, object.Material->id };
			auto it = group.batches.find(batchId);
			if (it == group.batches.end()) {
				DrawBatch batch = { object.Mesh, object.Material };
				batch.objectIds.add(object.Id);
				group.batches.put(batchId, batch);
			} else {
				it->value.objectIds.add(object.Id);
			}
		}

		if (!group.batches.IsEmpty)
			renderingContext.draw(group, MaterialVariantType::UNLIT);
	}
}

#pragma once

#include "core/coroutine/CoroutineTask.h"
#include "engine/2d/audio/component/SoundComponent2D.h"
#include "engine/2d/graphics/sprite/SpriteComponent.h"
#include "engine/2d/graphics/sprite/animation/SpriteAnimationComponent.h"
#include "engine/2d/graphics/transform/TransformComponent2D.h"
#include "engine/2d/physics/RigidBodyComponent2D.h"
#include "engine/2d/World2D.h"
#include "engine/ecs/Entity.h"

namespace Sample {
	using namespace Ghurund::Core;
	using namespace Ghurund::Engine;
	using namespace Ghurund::Engine::_2D;

	class Captain:public Entity {
	public:
		Captain() {}

		Captain(entt::registry& registry, entt::entity id):Entity(registry, id) {}

		CoroutineTask<void> init(
			Scene& scene,
			PhysicsSystem2D& physicsSystem,
			IGraphicsResourceFactory& resourceFactory,
			ResourceManager& resourceManager,
			World2D& world
		);

		inline TransformComponent2D& getTransform() {
			return getComponent<TransformComponent2D>();
		}

		__declspec(property(get = getTransform)) TransformComponent2D& Transform;

		inline SpriteComponent& getSpriteComponent() {
			return getComponent<Ghurund::Engine::_2D::SpriteComponent>();
		}

		__declspec(property(get = getSpriteComponent)) SpriteComponent& SpriteComponent;

		inline SpriteAnimationComponent& getAnimatedSprite() {
			return getComponent<SpriteAnimationComponent>();
		}

		__declspec(property(get = getAnimatedSprite)) SpriteAnimationComponent& AnimatedSprite;

		inline RigidBodyComponent2D& getCapsuleComponent() {
			return getComponent<RigidBodyComponent2D>();
		}

		__declspec(property(get = getCapsuleComponent)) RigidBodyComponent2D& CapsuleComponent;

		inline void playSound() {
			getComponent<SoundComponent2D>().play();
		}

		inline void jump() {
			CapsuleComponent.applyImpulse({0, 3});
		}

		inline void moveLeft() {
			CapsuleComponent.applyImpulse({-1, 0});
			SpriteComponent.FlipHorizontally = true;
		}

		inline void moveRight() {
			CapsuleComponent.applyImpulse({ 1, 0 });
			SpriteComponent.FlipHorizontally = false;
		}

		void update(const Timer& timer);
	};
}

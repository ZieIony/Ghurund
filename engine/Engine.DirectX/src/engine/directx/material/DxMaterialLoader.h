#pragma once

#include "DxMaterial.h"

#include "engine/graphics/material/MaterialLoader.h"

namespace Ghurund::Engine::DirectX {

	class DxMaterialLoader:public MaterialLoader {
#pragma region reflection
	protected:
		virtual const Ghurund::Core::Type& getTypeImpl() const override {
			return GET_TYPE();
		}

	public:
		static const Ghurund::Core::Type& GET_TYPE();

		inline static const Ghurund::Core::Type& TYPE = MaterialLoader::GET_TYPE();
#pragma endregion

	protected:
		virtual const Ghurund::Core::Type& getResourceType() const override {
			return DxMaterial::TYPE;
		}

	public:
		DxMaterialLoader(
			ResourceManager& resourceManager,
			IGraphicsResourceFactory& resourceFactory
		):MaterialLoader(resourceManager, resourceFactory) {
		}

		~DxMaterialLoader() {}

		[[nodiscard]]
		virtual IntrusivePointer<Resource> makeResource() const override {
			return makeIntrusive<DxMaterial>();
		}
	};
}

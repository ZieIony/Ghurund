#pragma once

#include "engine/graphics/material/Material.h"
#include "engine/directx/CommandList.h"

namespace Ghurund::Engine::DirectX {
	class DxMaterial:public Material {
#pragma region reflection
	protected:
		virtual const Ghurund::Core::Type& getTypeImpl() const override {
			return GET_TYPE();
		}

	public:
		static const Ghurund::Core::Type& GET_TYPE();

		inline static const Ghurund::Core::Type& TYPE = DxMaterial::GET_TYPE();
#pragma endregion

	protected:
		DxMaterial(const DxMaterial& other):Material(other) {}

	public:
		DxMaterial() {}

		inline void load() {
			dataSize.system = sizeof(*this);
			State = ResourceState::LOADED;
		}

		virtual void apply(CommandList& commandList, MaterialVariantType variant);

		virtual DxMaterial* clone() const override {
			return ghnew DxMaterial(*this);
		}
	};
}

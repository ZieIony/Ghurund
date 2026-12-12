#include "ghepch.h"
#include "Material.h"

namespace Ghurund::Engine {
	const Ghurund::Core::Type& Material::GET_TYPE() {
		static const auto CONSTRUCTOR = Constructor<Material>();

		static const Ghurund::Core::Type TYPE = Ghurund::Core::TypeBuilder<Material>()
			.withSupertype(__super::GET_TYPE());

		return TYPE;
	}

	void Material::init(IGraphicsResourceFactory& resourceFactory, InRange<uint8_t, 1, 3> frames) {
		for (size_t i = 0; i < shaders.Size; i++) {
			auto& shader = shaders[i];
			auto& input = inputs[i];
			for (auto& bc : shader->Constants.BufferConstants) {
				input.bufferConstants.add(&bc);
				auto cb = resourceFactory.makeConstantBuffer(bc.size, frames);
				input.constantBuffers.add(cb);
				for (auto& vc : bc.valueConstants)
					input.valueInputs.add(ValueInput(vc, cb));
			}
			for (auto& tc : shader->Constants.TextureConstants)
				input.textureInputs.add(TextureInput(tc));
			for (auto& cmc : shader->Constants.CubeMapConstants)
				input.cubeMapInputs.add(CubeMapInput(cmc));
		}
		State = ResourceState::INITIALIZED;
	}
}

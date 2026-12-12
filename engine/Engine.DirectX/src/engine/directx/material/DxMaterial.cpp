#include "ghedxpch.h"
#include "DxMaterial.h"

#include "engine/directx/cubemap/DxCubeMap.h"
#include "engine/directx/shader/DxConstantBuffer.h"
#include "engine/directx/texture/DxTexture.h"

namespace Ghurund::Engine::DirectX {
	const Ghurund::Core::Type& DxMaterial::GET_TYPE() {
		static const auto CONSTRUCTOR = Constructor<DxMaterial>();

		static const Ghurund::Core::Type TYPE = Ghurund::Core::TypeBuilder<DxMaterial>()
			.withConstructor(CONSTRUCTOR)
			.withSupertype(__super::GET_TYPE());

		return TYPE;
	}

	void DxMaterial::apply(CommandList& commandList, MaterialVariantType variant) {
		auto& input = inputs.get((int)variant);
		for (size_t i = 0; i < input.constantBuffers.Size; i++)
			((DxConstantBuffer*)input.constantBuffers[i])->apply(commandList, input.bufferConstants[i]->bindSlot);
		for (auto& ti : input.textureInputs) {
			if (ti.Texture)
				((DxTexture*)ti.Texture)->apply(commandList, ti.constant.bindSlot);
		}
		for (auto& cmi : input.cubeMapInputs)
			if (cmi.CubeMap)
				((DxCubeMap*)cmi.CubeMap)->apply(commandList, cmi.constant.bindSlot);
	}
}

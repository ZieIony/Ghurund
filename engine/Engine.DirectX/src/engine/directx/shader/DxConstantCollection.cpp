#include "ghedxpch.h"
#include "DxConstantCollection.h"

#include "DxConstantBuffer.h"

#include "engine/directx/cubemap/DxCubeMap.h"
#include "engine/directx/texture/DxTexture.h"
#include "engine/graphics/rendering/GlobalParameters.h"

namespace Ghurund::Engine::DirectX {
	void DxConstantCollection::init(
		const List<DxBufferConstantInfo*>& bufferConstantInfos,
		const List<DxTextureConstantInfo*>& textureConstantInfos,
		const List<DxBufferConstantInfo*>& srvConstantInfos,
		const List<DxTextureConstantInfo*>& uavConstantInfos
	) {
		for (auto& cb : bufferConstantInfos) {
			if (cb->Name == GlobalParameters::CB_NAME) {
				globalParametersSlot = cb->BindSlot;
				continue;
			}
			List<ValueConstant> cbInputs;
			for (auto& v : cb->Fields)
				cbInputs.add(ValueConstant(v.name, v.makeConstantType(), v.size, v.offset, v.defaultValue));
			bufferConstants.add(BufferConstant(cb->Name, cb->BindSlot, cb->Size, cbInputs));
		}
		for (auto& t : textureConstantInfos) {
			if (t->dimension == D3D_SRV_DIMENSION_TEXTURE2D) {
				textureConstants.add(TextureConstant(t->Name, t->BindSlot));
			} else {
				cubeMapConstants.add(CubeMapConstant(t->Name, t->BindSlot));
			}
		}
		for (auto& srv : srvConstantInfos) {
			if (srv->Name == ObjectParameters::SRV_NAME) {
				objectParametersSlot = srv->BindSlot;
				continue;
			}
			List<ValueConstant> cbInputs;
			for (auto& v : srv->Fields)
				cbInputs.add(ValueConstant(v.name, v.makeConstantType(), v.size, v.offset, v.defaultValue));
			bufferConstants.add(BufferConstant(srv->Name, srv->BindSlot, srv->Size, cbInputs));
		}
		for (auto& t : uavConstantInfos)
			uavConstants.add(TextureConstant(t->Name, t->BindSlot));
	}

	void DxConstantCollection::apply(
		CommandList& commandList,
		DxConstantBuffer& globalParameters,
		DxObjectParametersBuffer& objectParameters
	) {
		if (globalParametersSlot != INVALID_SLOT)
			globalParameters.apply(commandList, globalParametersSlot);
		if (objectParametersSlot != INVALID_SLOT)
			objectParameters.apply(commandList, objectParametersSlot);

		apply(commandList);
	}

	void DxConstantCollection::apply(CommandList& commandList) {
		for (size_t i = 0; i < bufferConstants.Size; i++) {
			DxConstantBuffer* buffer = (DxConstantBuffer*)bufferConstants[i].constantBuffer;
#ifdef _DEBUG
			if (!buffer) {
				auto text = std::format(_T("No value for constant '{}'.\n"), bufferConstants[i].name);
				Logger::logOnce(LogType::WARNING, text.c_str(), (uint32_t)i);
				continue;
			}
#endif
			if (buffer)
				buffer->apply(commandList, bufferConstants[i].bindSlot);
		}

		for (size_t i = 0; i < textureConstants.Size; i++) {
			DxTexture* texture = (DxTexture*)textureConstants[i].Value;
#ifdef _DEBUG
			if (!texture) {
				auto text = std::format(_T("No value for constant '{}'.\n"), textureConstants[i].name);
				Logger::logOnce(LogType::WARNING, text.c_str(), (uint32_t)i);
				continue;
			}
#endif
			if (texture)
				texture->apply(commandList, textureConstants[i].bindSlot);
		}

		for (size_t i = 0; i < cubeMapConstants.Size; i++) {
			DxCubeMap* cubeMap = (DxCubeMap*)cubeMapConstants[i].Value;
#ifdef _DEBUG
			if (!cubeMap) {
				auto text = std::format(_T("No value for constant '{}'.\n"), cubeMapConstants[i].name);
				Logger::logOnce(LogType::WARNING, text.c_str(), (uint32_t)i);
				continue;
			}
#endif
			if (cubeMap)
				cubeMap->apply(commandList, cubeMapConstants[i].bindSlot);
		}

		for (size_t i = 0; i < uavConstants.Size; i++) {
			DxTexture* texture = (DxTexture*)uavConstants[i].Value;
#ifdef _DEBUG
			if (!texture) {
				auto text = std::format(_T("No value for constant '{}'.\n"), uavConstants[i].name);
				Logger::logOnce(LogType::WARNING, text.c_str(), (uint32_t)i);
				continue;
			}
#endif
			if (texture)
				texture->apply(commandList, uavConstants[i].bindSlot);
		}
	}
}

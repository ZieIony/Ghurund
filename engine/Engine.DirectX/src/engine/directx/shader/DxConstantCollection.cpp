#include "ghedxpch.h"
#include "DxConstantCollection.h"

#include "DxConstantBuffer.h"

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
}

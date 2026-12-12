#pragma once

#include "DxConstantBuffer.h"

#include "variables/DxBufferConstantInfo.h"
#include "variables/DxTextureConstantInfo.h"
#include "engine/directx/CommandList.h"
#include "engine/graphics/shader/ConstantCollection.h"
#include "engine/directx/rendering/DxObjectParametersBuffer.h"
#include "engine/directx/memory/DxGPUMemoryManager.h"

namespace Ghurund::Engine::DirectX {
    class DxConstantCollection:public ConstantCollection {
    private:
        uint32_t globalParametersSlot = INVALID_SLOT, objectParametersSlot = INVALID_SLOT;

    public:
        static inline const uint32_t INVALID_SLOT = std::numeric_limits<uint32_t>::max();

        DxConstantCollection() {}

        void init(
            const List<DxBufferConstantInfo*>& bufferConstantInfos,
            const List<DxTextureConstantInfo*>& textureConstantInfos,
            const List<DxBufferConstantInfo*>& srvConstantInfos,
            const List<DxTextureConstantInfo*>& uavConstantInfos
        );

        inline uint32_t getGlobalParametersSlot() const {
            return globalParametersSlot;
        }

        __declspec(property(get = getGlobalParametersSlot)) uint32_t GlobalParametersSlot;

        inline uint32_t getObjectParametersSlot() const {
            return objectParametersSlot;
        }

        __declspec(property(get = getObjectParametersSlot)) uint32_t ObjectParametersSlot;
    };
}

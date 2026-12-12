#pragma once

#include "core/Buffer.h"
#include "engine/directx/CommandList.h"
#include "engine/graphics/rendering/ObjectParameters.h"

namespace Ghurund::Engine::DirectX {
    class DxObjectParametersBuffer {
    private:
        Buffer* buffer = nullptr;
        List<ID3D12Resource*> resources; // this is the memory on the gpu where our constant buffer will be placed.
        uint8_t frame = 0;

        DxObjectParametersBuffer(const DxObjectParametersBuffer& other) = delete;

    public:
        DxObjectParametersBuffer() {}

        ~DxObjectParametersBuffer() {
            deinit();
        }

        void init(List<ComPtr<ID3D12Resource>> uploadHeaps);

        void deinit();

        void setValue(const ObjectParameters& value, size_t index);

        void apply(CommandList& commandList, uint32_t bindSlot);

        inline void finishFrame() {
            frame = (frame + 1) % resources.Size;
        }
    };
}

#pragma once

#include "engine/directx/CommandList.h"
#include "engine/graphics/shader/ConstantBuffer.h"

namespace Ghurund::Engine::DirectX {
    class DxConstantBuffer:public ConstantBuffer {
    private:
        List<ID3D12Resource*> resources; // this is the memory on the gpu where our constant buffer will be placed.
        uint8_t frame = 0;

        DxConstantBuffer(const DxConstantBuffer& other) = delete;

        void deinitDxContantBuffer();

    public:
        DxConstantBuffer() {}

        ~DxConstantBuffer() {
            deinitDxContantBuffer();
        }

        void init(List<ComPtr<ID3D12Resource>> uploadHeaps);

        void deinit();

        void apply(CommandList& commandList, uint32_t bindSlot);

        inline void finishFrame() {
            frame = (frame + 1) % resources.Size;
        }
    };
}

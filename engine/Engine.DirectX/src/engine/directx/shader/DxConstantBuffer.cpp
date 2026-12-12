#include "ghedxpch.h"
#include "DxConstantBuffer.h"

#pragma warning(push, 0)
#include <d3dx12.h>
#pragma warning(pop)

namespace Ghurund::Engine::DirectX {
    using namespace ::DirectX;

    void DxConstantBuffer::deinitDxContantBuffer() {
        // constantBufferUploadHeap and resourcePointer are basically the same resource in the same memory block
        for (auto& resource : resources)
            resource->Release();
        resources.clear();
    }

    void DxConstantBuffer::init(List<ComPtr<ID3D12Resource>> uploadHeaps) {
        _ASSERTE(uploadHeaps.Size > 0);

        for (auto& uploadHeap : uploadHeaps) {
            uploadHeap->AddRef();
            resources.add(uploadHeap.Get());
        }

        __super::init(uploadHeaps[0]->GetDesc().Width);
    }

    void DxConstantBuffer::deinit() {
        deinitDxContantBuffer();
        __super::deinit();
    }

    void DxConstantBuffer::apply(CommandList& commandList, uint32_t bindSlot) {
        CD3DX12_RANGE readRange(0, 0);
        void* gpuAddress = nullptr;
        resources[frame]->Map(0, &readRange, (void**)&gpuAddress);

        memcpy(gpuAddress, buffer->Data, buffer->Size);
        CD3DX12_RANGE writeRange(0, buffer->Size);
        resources[frame]->Unmap(0, &writeRange);

        commandList.get()->SetGraphicsRootConstantBufferView(bindSlot, resources[frame]->GetGPUVirtualAddress());
        commandList.addResourceRef(resources[frame]);
    }
}

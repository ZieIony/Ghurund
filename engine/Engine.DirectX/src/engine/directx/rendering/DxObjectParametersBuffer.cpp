#include "ghedxpch.h"
#include "DxObjectParametersBuffer.h"

#pragma warning(push, 0)
#include <d3dx12.h>
#pragma warning(pop)

namespace Ghurund::Engine::DirectX {
    using namespace ::DirectX;

    void DxObjectParametersBuffer::init(List<ComPtr<ID3D12Resource>> uploadHeaps) {
        _ASSERTE(uploadHeaps.Size > 0);

        for (auto& uploadHeap : uploadHeaps) {
            uploadHeap->AddRef();
            resources.add(uploadHeap.Get());
        }

        buffer = ghnew Buffer(resources[0]->GetDesc().Width);
    }

    void DxObjectParametersBuffer::deinit() {
        // resource and resourcePointer are basically the same resource in the same memory block
        for (auto& resource : resources)
            resource->Release();
        resources.clear();
        delete buffer;
        buffer = nullptr;
    }

    void DxObjectParametersBuffer::setValue(const ObjectParameters& value, size_t index) {
#ifdef _DEBUG
        _ASSERTE(sizeof(ObjectParameters) * (index + 1) <= buffer->Size);
#endif
        memcpy((uint8_t*)buffer->Data + sizeof(ObjectParameters) * index, &value, sizeof(ObjectParameters));
    }

    void DxObjectParametersBuffer::apply(CommandList& commandList, uint32_t bindSlot) {
        CD3DX12_RANGE readRange(0, 0);
        void* gpuAddress = nullptr;
        resources[frame]->Map(0, &readRange, (void**)&gpuAddress);

        memcpy(gpuAddress, buffer->Data, buffer->Size);
        CD3DX12_RANGE writeRange(0, buffer->Size);
        resources[frame]->Unmap(0, &writeRange);

        commandList.get()->SetGraphicsRootShaderResourceView(bindSlot, resources[frame]->GetGPUVirtualAddress());
        commandList.addResourceRef(resources[frame]);
    }
}

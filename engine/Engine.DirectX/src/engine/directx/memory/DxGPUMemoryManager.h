#pragma once

#include "GPUResourcePointer.h"
#include "HeapAllocator.h"

#include "core/collection/Map.h"
#include "core/image/Image.h"
#include "core/InRange.h"
#include "core/object/IntrusivePointer.h"
#include "engine/directx/buffer/DescriptorHeap.h"
#include "engine/directx/CommandList.h"
#include "engine/directx/rendering/DxObjectParametersBuffer.h"
#include "engine/directx/shader/DxConstantBuffer.h"

#pragma warning(push, 0)
#include <d3d12.h>
#include <d3dx12.h>
#include <wrl.h>
#pragma warning(pop)

namespace Ghurund::Engine::DirectX {
    using namespace Microsoft::WRL;

	class DxGPUMemoryManager:public Noncopyable {
    private:
        DxGraphics& graphics;
        CommandList& uploadCommandList;

        // for placed resources:
        Map<D3D12_HEAP_TYPE, HeapAllocator*> allocators;

        D3D12_CLEAR_VALUE depthClearValue = {};

    public:
        DxGPUMemoryManager(DxGraphics& graphics, CommandList& uploadCommandList);

        ~DxGPUMemoryManager() {
            for (auto& [heapType, allocator] : allocators)
                delete allocator;
        }

        // placed resources are light and fast, but require manual GPU memory management - too complicated for now
        GPUResourcePointer* makePlacedResource(D3D12_HEAP_TYPE heapType, CD3DX12_RESOURCE_DESC resourceDesc, D3D12_RESOURCE_STATES initialState, ID3D12Resource** resource);

        ComPtr<ID3D12Resource> makeUploadResource(size_t size, CommandList& commandList, D3D12_RESOURCE_STATES resourceType);

        ComPtr<ID3D12Resource> makeCommitedResource(
            CommandList& commandList,
            CD3DX12_RESOURCE_DESC resourceDesc,
            D3D12_SUBRESOURCE_DATA* subresourceData,
            size_t numSubresources,
            D3D12_RESOURCE_STATES resourceType
        );

        uint64_t getSize() {
            uint64_t size = 0;
            for (auto& [heapType, allocator] : allocators)
                size += allocator->Size;
            return size;
        }

        __declspec(property(get = getSize)) uint64_t Size;

        uint64_t getAllocated() {
            uint64_t allocated = 0;
            for (auto& [heapType, allocator] : allocators)
                allocated += allocator->Allocated;
            return allocated;
        }

        __declspec(property(get = getAllocated)) uint64_t Allocated;

        [[nodiscard]]
        DxConstantBuffer* makeConstantBuffer(InRange<size_t, 1> size, InRange<uint8_t, 1, 3> frames);

        [[nodiscard]]
        DxObjectParametersBuffer* makeParametersBuffer(InRange<size_t, 1> itemCount, InRange<uint8_t, 1, 3> frames);
            
        ComPtr<ID3D12Resource> makeTexture(const Array<IntrusivePointer<Image>>& images);

        ComPtr<ID3D12Resource> makeCubeMap(Array<List<IntrusivePointer<Ghurund::Core::Image>>>& images);

        DescriptorHandle makeTextureRV(ComPtr<ID3D12Resource> textureResource, DXGI_FORMAT format, uint32_t mipLevels);

        DescriptorHandle makeCubeMapRV(ComPtr<ID3D12Resource> textureResource, DXGI_FORMAT format, uint32_t mipLevels);

        ComPtr<ID3D12Resource> makeVertexBuffer(const void* data, size_t size);

        ComPtr<ID3D12Resource> makeIndexBuffer(const void* data, size_t size);

        inline void resetUpload() {
            // uploading shouldn't be this manual
            if (uploadCommandList.State == CommandListState::FINISHED)
                uploadCommandList.reset();
        }

        inline void executeUploads() {
            uploadCommandList.finish();
            uploadCommandList.wait();
        }
    };
}

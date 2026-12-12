#include "ghedxpch.h"
#include "DxRenderingContext.h"

#include "DxGraphicsShader.h"
#include "DxObjectParametersBuffer.h"

#include "engine/directx/material/DxMaterial.h"
#include "engine/directx/mesh/DxMesh.h"

namespace Ghurund::Engine::DirectX {
	void DxRenderingContext::onInit() {
		swapChain = ghnew Ghurund::Engine::DirectX::SwapChain();
		swapChain->init(graphics, window.Handle, window.Size, FRAME_COUNT);
		globalParameters = memoryManager.makeConstantBuffer(sizeof(GlobalParameters), FRAME_COUNT + 1);
		objectParameters = (DxObjectParametersBuffer*)memoryManager.makeParametersBuffer(100, FRAME_COUNT + 1);
	}

	void DxRenderingContext::onDeinit() {
		uninitDxRenderingContext();
	}

	void DxRenderingContext::startFrame() {
		swapChain->CurrentFrame.start();

		graphics.DescriptorAllocator.apply(swapChain->CurrentFrame.StartCommandList->get());   // TODO: apply allocator properly
		stats.startFrame();
	}

	void DxRenderingContext::finishFrame() {
		stats.finishFrame();
		swapChain->CurrentFrame.finish();
		swapChain->present();
	}

	void DxRenderingContext::setSize(Ghurund::Core::IntSize size) {
		if (swapChain)
			swapChain->uninitBuffers();
		__super::setSize(size);
		if (swapChain && size.Width > 0 && size.Height > 0) {
			swapChain->Size = size;
			swapChain->initBuffers();
		}
	}

	void DxRenderingContext::setParameters(uint32_t id, const ObjectParameters& parameters) {
		objectParameters->setValue(parameters, id);
	}

	void DxRenderingContext::draw(RenderGroup& renderGroup, MaterialVariantType variantType) {
		auto commandList = swapChain->CurrentFrame.RenderCommandList;
		if (renderGroup.Camera) {
			GlobalParameters p;
			renderGroup.Camera->apply(p);
			globalParameters->setValue(&p, sizeof(GlobalParameters), 0);
		}

		for (auto& batch : renderGroup.batches) {
			stats.materialChanges++;
			auto materialVariant = batch.value.material->Shaders.get((int)variantType).get();
			auto shader = (DxGraphicsShader*)materialVariant;
			bool shaderChanged = shader->apply(*commandList, *globalParameters, *objectParameters);
			((DxMaterial*)batch.value.material)->apply(*commandList, variantType);
			stats.objectsRendered += batch.value.objectIds.Size;
			auto mesh = (DxMesh*)batch.value.mesh;
			mesh->draw(*commandList, shader->Layout, batch.value.objectIds);
			stats.modelsRendered++;	// this mesh could have been rendered earlier with another material already
		}

		globalParameters->finishFrame();
		objectParameters->finishFrame();
	}
}

#pragma once

#include "core/InRange.h"
#include "core/image/Image.h"
#include "engine/graphics/mesh/Mesh.h"
#include "engine/graphics/mesh/MeshData.h"
#include "engine/graphics/texture/ITexture.h"
#include "engine/graphics/cubemap/ICubeMap.h"
#include "engine/graphics/shader/ConstantBuffer.h"

namespace Ghurund::Engine {
	using namespace Ghurund::Core;

	class IGraphicsResourceFactory:public Noncopyable {
	public:
		[[nodiscard]]
		virtual Mesh* makeMesh(NotNull<MeshData> meshData) = 0;

		[[nodiscard]]
		virtual ITexture* makeTexture(Image& image, bool generateMips = false) = 0;

		[[nodiscard]]
		virtual ITexture* makeTexture(List<IntrusivePointer<Image>>& image) = 0;

		[[nodiscard]]
		virtual ConstantBuffer* makeConstantBuffer(size_t size, InRange<uint8_t, 1, 3> frames = 1) = 0;
	};
}

#pragma once

#include "core/Colors.h"
#include "core/math/Size.h"
#include "engine/2d/graphics/transform/TransformComponent2D.h"
#include "engine/2d/Graphics2DFeature.h"
#include "engine/graphics/material/Material.h"
#include "engine/graphics/mesh/Mesh.h"
#include "engine/graphics/rendering/ObjectParameters.h"
#include "engine/graphics/texture/ITexture.h"

#include <DirectXCollision.h>

namespace Ghurund::Engine::_2D {
	using namespace Ghurund::Core;

	class SpriteComponent {
	private:
		BoundingBox boundingBox;
		BoundingOrientedBox transformedBoundingBox;
		bool culled = false;

		uint32_t id;
		Mesh* mesh = nullptr;

		Material* material = nullptr;
		TextureInput* colorTextureInput = nullptr;
		ValueInput* topLeftTCInput = nullptr;
		ValueInput* sizeTCInput = nullptr;
		ValueInput* tintInput = nullptr;
		ValueInput* alphaInput = nullptr;
		ValueInput* flipInput = nullptr;

		ITexture* colorTexture = nullptr;
		XMFLOAT2 topLeftTC, sizeTC;
		Color tint = Colors::WHITE;
		float alpha = 1.0f;
		bool flipHorizontally = false, flipVertically = false;

	public:
		XMFLOAT2 offset = { 0, 0 };
		FloatSize size = { 1, 1 };
		bool selectable = true, visible = true, cullingEnabled = true;

		~SpriteComponent() {
			deinit();
		}

		inline void init(uint32_t id, IGraphicsResourceFactory& resourceFactory) {
			this->id = id;
			Mesh = Graphics2DFeature::MESH_SPRITE;
			auto m = (Ghurund::Engine::Material*)Graphics2DFeature::MATERIAL_SPRITE->clone();
			m->init(resourceFactory, 3);
			Material = m;
			m->release();
		}

		inline void deinit() {
			safeRelease(colorTexture);
			safeRelease(mesh);
			safeRelease(material);
		};

		inline uint32_t getId() const {
			return id;
		}

		__declspec(property(get = getId)) uint32_t Id;

		inline Mesh* getMesh() const {
			return mesh;
		}

		inline void setMesh(Mesh* mesh) {
			setPointer(this->mesh, mesh);
		}

		__declspec(property(get = getMesh, put = setMesh)) Mesh* Mesh;

		inline Material* getMaterial() const {
			return material;
		}

		void setMaterial(Material* material);

		__declspec(property(get = getMaterial, put = setMaterial)) Material* Material;

		inline ITexture* getColorTexture() const {
			return colorTexture;
		}

		inline void setColorTexture(ITexture* colorTexture) {
			setPointer(this->colorTexture, colorTexture);
			topLeftTC = { 0, 0 };
			sizeTC = { 1, 1 };
			if (colorTextureInput)
				colorTextureInput->setTexture(colorTexture);
			if (topLeftTCInput)
				topLeftTCInput->setValue(&topLeftTC);
			if (sizeTCInput)
				sizeTCInput->setValue(&sizeTC);
		}

		__declspec(property(get = getColorTexture, put = setColorTexture)) ITexture* ColorTexture;

		inline void setColorTexture(ITexture* colorTexture, XMFLOAT2 topLeftTC, XMFLOAT2 sizeTC) {
			setPointer(this->colorTexture, colorTexture);
			this->topLeftTC = topLeftTC;
			this->sizeTC = sizeTC;
			if (colorTextureInput)
				colorTextureInput->setTexture(colorTexture);
			if (topLeftTCInput)
				topLeftTCInput->setValue(&topLeftTC);
			if (sizeTCInput)
				sizeTCInput->setValue(&sizeTC);
		}

		inline const Color& getTint() const {
			return tint;
		}

		inline void setTint(const Color& color) {
			this->tint = color;
			auto shaderTint = tint.toFloat3();
			if (tintInput)
				tintInput->Value = &shaderTint;
		}

		__declspec(property(get = getTint, put = setTint)) const Color& Tint;

		inline float getAlpha() const {
			return alpha;
		}

		inline void setAlpha(float alpha) {
			this->alpha = alpha;
			if (alphaInput)
				alphaInput->Value = &alpha;
		}

		__declspec(property(get = getAlpha, put = setAlpha)) float Alpha;

		inline bool getFlipHorizontally() const {
			return flipHorizontally;
		}

		inline void setFlipHorizontally(bool flip) {
			this->flipHorizontally = flip;
			if (flipInput) {
				XMFLOAT2 v = { flipHorizontally ? -1.0f : 1.0f, flipVertically ? -1.0f : 1.0f };
				flipInput->Value = &v;
			}
		}

		__declspec(property(get = getFlipHorizontally, put = setFlipHorizontally)) bool FlipHorizontally;

		inline bool getFlipVertically() const {
			return flipVertically;
		}

		inline void setFlipVertically(bool flip) {
			this->flipVertically = flip;
			if (flipInput) {
				XMFLOAT2 v = { flipHorizontally ? -1.0f : 1.0f, flipVertically ? -1.0f : 1.0f };
				flipInput->Value = &v;
			}
		}

		__declspec(property(get = getFlipVertically, put = setFlipVertically)) bool FlipVertically;

		/*bool intersects(XMFLOAT3& pos, XMFLOAT3& dir, float& dist) {
			return mesh->intersects(pos, dir, dist);
		}*/

		inline bool getIsCulled() const {
			return culled;
		}

		__declspec(property(get = getIsCulled)) bool IsCulled;

		void update(const TransformComponent2D& transform, ObjectParameters& parameters);

		inline void cull(const BoundingOrientedBox& viewBox) {
			culled = cullingEnabled && viewBox.Contains(transformedBoundingBox) == ContainmentType::DISJOINT;
		}
	};
}

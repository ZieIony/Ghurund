#include "ghe2dpch.h"
#include "SpriteComponent.h"

namespace Ghurund::Engine::_2D {
	void SpriteComponent::setMaterial(Ghurund::Engine::Material* material) {
		setPointer(this->material, material);
		if (material) {
			colorTextureInput = material->getTextureInput("colorTexture");
			if (colorTextureInput)
				colorTextureInput->Texture = colorTexture;
			tintInput = material->getValueInput("tint");
			auto shaderTint = tint.toFloat3();
			if (tintInput)
				tintInput->Value = &shaderTint;
			alphaInput = material->getValueInput("alpha");
			if (alphaInput)
				alphaInput->Value = &alpha;
			flipInput = material->getValueInput("flip");
			if (flipInput) {
				XMFLOAT2 v = { flipHorizontally ? -1.0f : 1.0f, flipVertically ? -1.0f : 1.0f };
				flipInput->Value = &v;
			}
			topLeftTCInput = material->getValueInput("topLeftTC");
			if (topLeftTCInput)
				topLeftTCInput->setValue(&topLeftTC);
			sizeTCInput = material->getValueInput("sizeTC");
			if (sizeTCInput)
				sizeTCInput->setValue(&sizeTC);
		}
	}

	void SpriteComponent::update(const TransformComponent2D& transform, ObjectParameters& parameters) {
		auto w = XMMatrixTranslation(offset.x, offset.y, 0) *
			XMMatrixScaling(size.Width, size.Height, 1) *
			XMLoadFloat4x4(&transform.WorldTransformation);
		XMFLOAT4X4 world;
		XMStoreFloat4x4(&world, XMMatrixTranspose(w));

		parameters.world = world;

		auto bw = XMMatrixTranslation(offset.x, offset.y, 0) *
			XMMatrixScaling(abs(size.Width), abs(size.Height), 1) *
			XMLoadFloat4x4(&transform.WorldTransformation);
		XMFLOAT4X4 boxWorld;
		XMStoreFloat4x4(&boxWorld, XMMatrixTranspose(bw));
		BoundingOrientedBox::CreateFromBoundingBox(transformedBoundingBox, boundingBox);
		transformedBoundingBox.Transform(transformedBoundingBox, bw);
	}
}

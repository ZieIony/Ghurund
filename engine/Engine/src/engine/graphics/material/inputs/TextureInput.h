#pragma once

#include "engine/graphics/shader/TextureConstant.h"
#include "engine/graphics/texture/ITexture.h"

namespace Ghurund::Engine {
	class TextureInput {
	private:
		ITexture* texture = nullptr;

	public:
		const TextureConstant& constant;

		TextureInput(const TextureConstant& constant):constant(constant) {}

		TextureInput(const TextureInput& other):
			texture(other.texture),
			constant(other.constant) {
		}

		TextureInput(TextureInput&& other) noexcept:
			texture(std::move(other.texture)),
			constant(other.constant) {
			other.texture = nullptr;
		}

		~TextureInput() {
			if (texture)
				texture->release();
		}

		inline ITexture* getTexture() const {
			return texture;
		}

		inline void setTexture(ITexture* texture) {
			setPointer(this->texture, texture);
		}

		__declspec(property(get = getTexture, put = setTexture)) ITexture* Texture;
	};
}

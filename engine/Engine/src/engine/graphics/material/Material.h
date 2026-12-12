#pragma once

#include "core/object/IntrusivePointer.h"
#include "core/resource/Resource.h"
#include "engine/graphics/material/MaterialVariantType.h"
#include "engine/graphics/rendering/GraphicsShader.h"
#include "engine/resource/IGraphicsResourceFactory.h"
#include "inputs/CubeMapInput.h"
#include "inputs/TextureInput.h"
#include "inputs/ValueInput.h"

namespace Ghurund::Engine {

	class Material:public Ghurund::Core::Resource {
#pragma region reflection
	protected:
		virtual const Ghurund::Core::Type& getTypeImpl() const override {
			return GET_TYPE();
		}

	public:
		static const Ghurund::Core::Type& GET_TYPE();

		inline static const Ghurund::Core::Type& TYPE = Material::GET_TYPE();
#pragma endregion

	private:
		struct StaticShaderInputs {
			List<ConstantBuffer*> constantBuffers;
			List<BufferConstant*> bufferConstants;
			List<ValueInput> valueInputs;
			List<TextureInput> textureInputs;
			List<CubeMapInput> cubeMapInputs;
		};

	protected:
		Array<IntrusivePointer<GraphicsShader>> shaders = (int)MaterialVariantType::NUM_VARIANTS;
		Array<StaticShaderInputs> inputs = (int)MaterialVariantType::NUM_VARIANTS;

		Material(const Material& other):Resource(other) {
			shaders = other.shaders;
		}

		~Material() {
			deinit();
			unload();
		}

	public:
		Material() {}

		inline void load() {
			dataSize.system = sizeof(*this);
			State = ResourceState::LOADED;
		}

		void init(IGraphicsResourceFactory& resourceFactory, InRange<uint8_t, 1, 3> frames);

		inline void deinit() {
			for (auto& shader : shaders)
				shader.set(nullptr);
			for (auto& input : inputs)
				input.constantBuffers.deleteItems();
		}

		inline void unload() {
			State = ResourceState::EMPTY;	// TODO: fix this
		}

		inline Array<IntrusivePointer<GraphicsShader>>& getShaders() {
			return shaders;
		}

		__declspec(property(get = getShaders)) Array<IntrusivePointer<GraphicsShader>>& Shaders;

		inline TextureInput* getTextureInput(const AString& parameterName) {
			for (auto& input : inputs) {
				for (auto& ti : input.textureInputs) {
					if (ti.constant.name == parameterName)
						return &ti;
				}
			}
			return nullptr;
		}

		inline void setTexture(const AString& parameterName, ITexture* texture) {
			for (auto& input : inputs) {
				for (auto& ti : input.textureInputs) {
					if (ti.constant.name == parameterName) {
						ti.setTexture(texture);
						break;
					}
				}
			}
		}

		inline CubeMapInput* getCubeMap(const AString& parameterName) {
			for (auto& input : inputs) {
				for (auto& cmi : input.cubeMapInputs) {
					if (cmi.constant.name == parameterName)
						return &cmi;
				}
			}
			return nullptr;
		}

		inline void setCubeMap(const AString& parameterName, ICubeMap* cubeMap) {
			for (auto& input : inputs) {
				for (auto& cmi : input.cubeMapInputs) {
					if (cmi.constant.name == parameterName) {
						cmi.setCubeMap(cubeMap);
						break;
					}
				}
			}
		}

		inline ValueInput* getValueInput(const AString& parameterName) {
			for (auto& input : inputs) {
				for (auto& vi : input.valueInputs) {
					if (vi.constant.name == parameterName)
						return &vi;
				}
			}
			return nullptr;
		}

		inline void setValue(const AString& parameterName, const void* value) {
			for (auto& input : inputs) {
				for (auto& vi : input.valueInputs) {
					if (vi.constant.name == parameterName) {
						vi.setValue(value);
						break;
					}
				}
			}
		}

#pragma region formats
	protected:
		virtual const Array<ResourceFormat>& getFormatsImpl() const override {
			return Material::FORMATS;
		}

	public:
		static const inline ResourceFormat FORMAT_XML = ResourceFormat(L"xml", ResourceFormatOptions::CAN_SAVE | ResourceFormatOptions::CAN_LOAD, 3);

		inline static const Array<ResourceFormat>& FORMATS = { FORMAT_XML };
#pragma endregion
	};
}

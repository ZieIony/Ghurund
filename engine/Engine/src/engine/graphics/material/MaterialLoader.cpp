#include "ghepch.h"
#include "MaterialLoader.h"

#include "core/Color.h"
#include "engine/graphics/cubemap/ICubeMap.h"
#include "engine/graphics/rendering/GraphicsShader.h"

namespace Ghurund::Engine {
	const Ghurund::Core::Type& MaterialLoader::GET_TYPE() {
		static const Ghurund::Core::Type TYPE = TypeBuilder<MaterialLoader>()
			.withSupertype(__super::GET_TYPE());

		return TYPE;
	}

	CoroutineTask<void> MaterialLoader::onLoadConstant(Material& material, const DirectoryPath& workingDir, ValueConstant& constant, const AString& value) {
		// TODO: load theme attributes or do binding
		if (value.startsWith("#")) {
			if (constant.type == ConstantType::FLOAT3) {
				auto v = Color::parse(value).toFloat3();
				material.setValue(constant.name, &v);
			} else if (constant.type == ConstantType::FLOAT4) {
				auto v = Color::parse(value).toFloat4();
				material.setValue(constant.name, &v);
			}
		}
		co_return;
	}

	CoroutineTask<void> MaterialLoader::onLoadConstant(Material& material, const DirectoryPath& workingDir, TextureConstant& constant, const AString& value) {
		FilePath texturePath = FilePath(convertText<char, wchar_t>(value));
		auto texture = co_await resourceManager.load<ITexture>(texturePath, workingDir);
		material.setTexture(constant.name, texture.get());
	}

	CoroutineTask<void> MaterialLoader::onLoadConstant(Material& material, const DirectoryPath& workingDir, CubeMapConstant& constant, const AString& value) {
		FilePath cubeMapPath = FilePath(convertText<char, wchar_t>(value));
		auto cubeMap = co_await resourceManager.load<ICubeMap>(cubeMapPath, workingDir);
		material.setCubeMap(constant.name, cubeMap.get());
	}

	CoroutineTask<void> MaterialLoader::load_internal(
		Material& resource,
		const XMLElement& xml,
		const DirectoryPath& workingDir,
		const ResourceFormat& format,
		LoadOptions options
	) {
		checkXmlRoot(xml, L"Material", Material::FORMAT_XML);

		auto shadersElement = xml.requireElement(L"Shaders");
		for (auto& shaderElement : shadersElement.children) {
			WString shaderVariantAttribute = shaderElement->requireAttribute(L"variant");
			MaterialVariantType variant = parse<MaterialVariantType>(shaderVariantAttribute);
			WString shaderPathAttribute = shaderElement->requireAttribute(L"path");
			FilePath path = FilePath(shaderPathAttribute);
			auto shader = co_await resourceManager.load<GraphicsShader>(path, workingDir);
			for (const auto& child : shaderElement->children) {
				if (child->name == L"Constant") {
					auto nameAttribute = child->findAttribute(L"name");
					auto valueAttribute = child->findAttribute(L"value");
					if (nameAttribute && valueAttribute) {
						AString name = convertText<wchar_t, char>(*nameAttribute);
						ValueConstant* constant = [&]->ValueConstant* {
							for (auto& bc : shader->Constants.BufferConstants) {
								for (auto& vc : bc.valueConstants) {
									if (vc.name == name)
										return &vc;
								}
							}
							return nullptr;
						}();
						if (constant) {
							AString value = convertText<wchar_t, char>(*valueAttribute);
							co_await onLoadConstant(resource, workingDir, *constant, value);
							continue;
						}
						auto textureConstant = shader->Constants.getTextureConstant(name);
						if (textureConstant) {
							AString value = convertText<wchar_t, char>(*valueAttribute);
							co_await onLoadConstant(resource, workingDir, *textureConstant, value);
							continue;
						}
						auto cubeMapConstant = shader->Constants.getCubeMapConstant(name);
						if (cubeMapConstant) {
							AString value = convertText<wchar_t, char>(*valueAttribute);
							co_await onLoadConstant(resource, workingDir, *cubeMapConstant, value);
							continue;
						}
						auto text = std::format(_T("Shader {} doesn't specify a constant named '{}'\n"), path.toString(), convertText<char, tchar>(name));
						Logger::log(LogType::WARNING, text.c_str());
					}
				}
			}
			resource.Shaders[(size_t)variant] = shader;
		}
		for (size_t i = 0; i < (size_t)MaterialVariantType::NUM_VARIANTS; i++) {
			if (resource.Shaders[(size_t)i] == nullptr)
				resource.Shaders[(size_t)i] = defaultMaterial->Shaders[(size_t)i];
		}
		resource.load();
	}

	void MaterialLoader::save_internal(
		Material& resource,
		MemoryOutputStream& stream,
		const DirectoryPath& workingDir,
		const ResourceFormat& format,
		SaveOptions options
	) const {
		//shaderLoader.save(stream, workingDir, *material.Shader, format, options);
	}
}

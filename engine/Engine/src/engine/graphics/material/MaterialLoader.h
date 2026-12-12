#pragma once

#include "Material.h"

#include "core/loading/Loader.h"

namespace Ghurund::Engine {

	class MaterialLoader:public Ghurund::Core::Loader<Material> {
#pragma region reflection
	protected:
		virtual const Ghurund::Core::Type& getTypeImpl() const override {
			return GET_TYPE();
		}

	public:
		static const Ghurund::Core::Type& GET_TYPE();

		inline static const Ghurund::Core::Type& TYPE = MaterialLoader::GET_TYPE();
#pragma endregion

	private:
		ResourceManager& resourceManager;
		IGraphicsResourceFactory& resourceFactory;
		Material* defaultMaterial = nullptr;

	protected:
		virtual CoroutineTask<void> load_internal(
			Material& resource,
			const XMLElement& xml,
			const DirectoryPath& workingDir,
			const ResourceFormat& format,
			LoadOptions options
		) override;

		virtual CoroutineTask<void> onLoadConstant(Material& material, const DirectoryPath& workingDir, ValueConstant& constant, const AString& value);

		virtual CoroutineTask<void> onLoadConstant(Material& material, const DirectoryPath& workingDir, TextureConstant& constant, const AString& value);

		virtual CoroutineTask<void> onLoadConstant(Material& material, const DirectoryPath& workingDir, CubeMapConstant& constant, const AString& value);

		[[nodiscard]]
		virtual CoroutineTask<void> init_internal(Material& material) override {
			material.init(resourceFactory, 1);
			co_return;
		}

		[[nodiscard]]
		virtual CoroutineTask<void> unload_internal(Material& resource) {
			resource.unload();
			co_return;
		}

		virtual void save_internal(
			Material& resource,
			MemoryOutputStream& stream,
			const DirectoryPath& workingDir,
			const ResourceFormat& format,
			SaveOptions options
		) const override;

	public:
		MaterialLoader(
			ResourceManager& resourceManager,
			IGraphicsResourceFactory& resourceFactory
		):resourceManager(resourceManager), resourceFactory(resourceFactory) {
		}

		~MaterialLoader() = 0 {
			if (defaultMaterial)
				defaultMaterial->release();
		}

		inline void setDefaultMaterial(Material* material) {
			setPointer(defaultMaterial, material);
		}

		inline Material* getDefaultMaterial() const {
			return defaultMaterial;
		}

		__declspec(property(get = getDefaultMaterial, put = setDefaultMaterial)) Material* DefaultMaterial;
	};
}

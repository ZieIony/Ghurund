#include "ghedxpch.h"
#include "DxMaterialLoader.h"

namespace Ghurund::Engine::DirectX {
	const Ghurund::Core::Type& DxMaterialLoader::GET_TYPE() {
		static const Ghurund::Core::Type TYPE = TypeBuilder<DxMaterialLoader>()
			.withSupertype(__super::GET_TYPE());

		return TYPE;
	}
}

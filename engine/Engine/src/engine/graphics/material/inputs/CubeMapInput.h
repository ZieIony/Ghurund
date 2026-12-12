#pragma once

#include "engine/graphics/shader/CubeMapConstant.h"
#include "engine/graphics/cubemap/ICubeMap.h"

namespace Ghurund::Engine {
	class CubeMapInput {
	private:
		ICubeMap* cubeMap = nullptr;

	public:
		const CubeMapConstant& constant;

		CubeMapInput(const CubeMapConstant& constant):constant(constant) {}

		CubeMapInput(const CubeMapInput& other):
			constant(other.constant),
			cubeMap(other.cubeMap) {
		}

		CubeMapInput(CubeMapInput&& other) noexcept:
			constant(other.constant),
			cubeMap(std::move(other.cubeMap)) {
			other.cubeMap = nullptr;
		}

		~CubeMapInput() {
			if (cubeMap)
				cubeMap->release();
		}

		inline ICubeMap* getCubeMap() const {
			return cubeMap;
		}

		inline void setCubeMap(ICubeMap* cubeMap) {
			setPointer(this->cubeMap, cubeMap);
		}

		__declspec(property(get = getCubeMap, put = setCubeMap)) ICubeMap* CubeMap;
	};
}

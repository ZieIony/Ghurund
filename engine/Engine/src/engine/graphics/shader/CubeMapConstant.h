#pragma once

#include "core/string/String.h"

#include <cstdint>

namespace Ghurund::Engine {
	struct CubeMapConstant {
		const AString name;
		const uint32_t bindSlot;
	};
}

#pragma once

#include "core/string/String.h"

#include <cstdint>

namespace Ghurund::Engine {
	struct TextureConstant {
		const AString name;
		const uint32_t bindSlot;
	};
}

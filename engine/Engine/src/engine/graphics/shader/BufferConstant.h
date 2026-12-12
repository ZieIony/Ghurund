#pragma once

#include "ValueConstant.h"

#include "core/collection/Array.h"
#include "core/string/String.h"

namespace Ghurund::Engine {
	using namespace Ghurund::Core;

	struct BufferConstant {
		const AString name;
		const uint32_t bindSlot;
		const uint32_t size;
		const Array<ValueConstant> valueConstants;
	};
}

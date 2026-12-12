#pragma once

#include "core/InRange.h"

namespace Ghurund::Engine {
	using namespace Ghurund::Core;

	class ConstantBuffer {
	protected:
		Buffer* buffer = nullptr;

	public:
		virtual ~ConstantBuffer() = 0 {
			deinit();
		}

		inline void init(InRange<size_t, 1> size) {
			buffer = ghnew Buffer(size);
		}

		inline void deinit() {
			delete buffer;
			buffer = nullptr;
		}

		inline size_t getSize() const {
			return buffer->Size;
		}

		__declspec(property(get = getSize)) size_t Size;

		inline void setData(const void* data) {
			memcpy((uint8_t*)buffer->Data, data, buffer->Size);
		}

		inline void setValue(const void* value, size_t size, size_t offset) {
#ifdef _DEBUG
			_ASSERTE(offset + size <= Size);
#endif
			memcpy((uint8_t*)buffer->Data + offset, value, size);
		}
	};
}

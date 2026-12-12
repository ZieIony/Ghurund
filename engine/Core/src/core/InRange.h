#pragma once

#include "math/MathUtils.h"

#include <limits.h>

namespace Ghurund::Core {
	template<typename T, T min, T max = std::numeric_limits<T>::max()>
	class InRange {
	private:
		T value;

	public:
		InRange(T value):value(minMax<T>(min, value, max)) {}

		InRange(const InRange& other) = default;

		InRange(InRange&& other) = default;

		inline operator T() const {
			return value;
		}

		inline T operator=(const T value) {
			this->value = value;
		}

		inline InRange& operator=(const InRange& other) = default;

		inline InRange& operator=(InRange&& other) = default;
	};
}

#pragma once

#include "ConstantType.h"

#include "core/string/String.h"

#include <memory>

namespace Ghurund::Engine {
	using namespace Ghurund::Core;

	class ValueConstant {
	private:
		const void* defaultValue;

	public:
		const AString name;
		const ConstantType type;
		const size_t size, offset;

		ValueConstant(
			const AString& name,
			ConstantType type,
			size_t size,
			size_t offset,
			const void* defaultValue
		):
			name(name),
			type(type),
			size(size),
			offset(offset),
			defaultValue([&]->const void* {
				if (defaultValue != nullptr) {
					void* copy = ghnew int8_t[size];
					memcpy(copy, defaultValue, size);
					return copy;
				} else {
					return nullptr;
				}
			}()) {
		}

		ValueConstant(const ValueConstant& other):
			name(other.name),
			type(other.type),
			size(other.size),
			offset(other.offset),
			defaultValue([&]->const void* {
			if (other.defaultValue != nullptr) {
				void* copy = ghnew int8_t[other.size];
				memcpy(copy, other.defaultValue, other.size);
				return copy;
			} else {
				return nullptr;
			}
		}()) {
		}

		ValueConstant(ValueConstant&& other) noexcept:
			name(other.name),
			type(other.type),
			size(other.size),
			offset(other.offset),
			defaultValue(other.defaultValue) {
			other.defaultValue = nullptr;
		}

		~ValueConstant() {
			delete defaultValue;
		}

		inline const void* getDefaultValue() const {
			return defaultValue;
		}

		__declspec(property(get = getDefaultValue)) const void* DefaultValue;
	};
}

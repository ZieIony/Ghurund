#pragma once

#include "engine/graphics/shader/ValueConstant.h"
#include "engine/graphics/shader/ConstantBuffer.h"

namespace Ghurund::Engine {
	class ValueInput {
	private:
		ConstantBuffer* constantBuffer;

	public:
		const ValueConstant& constant;	// don't release here - it's just a view

		ValueInput(
			const ValueConstant& constant,
			ConstantBuffer* constantBuffer
		):constant(constant), constantBuffer(constantBuffer) {}

		ValueInput(const ValueInput& other):
			constant(other.constant),
			constantBuffer(other.constantBuffer) {
		}

		ValueInput(ValueInput&& other) noexcept:
			constant(other.constant),
			constantBuffer(std::move(other.constantBuffer)) {
			other.constantBuffer = nullptr;
		}

		inline void setValue(const void* data) {
			constantBuffer->setValue(data, constant.size, constant.offset);
		}

		__declspec(property(put = setValue)) const void* Value;
	};
}

#include "ghuipch.h"
#include "CheckBox.h"

namespace Ghurund::UI {
	Property<CheckBox, bool> CheckBox::PROPERTY_IS_CHECKED = Property<CheckBox, bool>("IsChecked", &setIsChecked);

	void CheckBox::onStateChanged() {
		__super::onStateChanged();
		auto v = checked ? 1.0f : 0.0f;
		if (checkedParameter)
			checkedParameter->Value = &v;
		if (checkedParameter2)
			checkedParameter2->Value = &v;
	}

	const Ghurund::Core::Type& CheckBox::GET_TYPE() {
		static const Ghurund::Core::Type TYPE = TypeBuilder<CheckBox>()
			.withProperty(PROPERTY_IS_CHECKED)
			.withSupertype(__super::GET_TYPE());

		return TYPE;
	}
}
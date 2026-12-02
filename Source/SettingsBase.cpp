#include "SettingsBase.h"

String SettingsBase::getSignature() const {

	initialiseParameters();
	String signature;

	for (int i = 0; i < descriptors.size(); i++) {

		if (i > 0) {
			signature << ";";
		}
		signature << descriptors[i].id << "=" << values[i];
	}

	return signature;
}

void SettingsBase::initialiseParameters() const {

	if (initialised) { return; }

	descriptors = describeParameters();
	const int n = descriptors.size();
	values.resize(n);

	for (int i = 0; i < n; i++) {
		values[i] = descriptors[i].defaultValue;
	}

	initialised = true;

}
double SettingsBase::getValue(const juce::String& id) const {

	const int index = getIndex(id);

	if (index >= 0) {
		return values[index];
	}

	return 0.0;

}

bool SettingsBase::setValue(const juce::String& id, double value)
{
	const int index = getIndex(id);

	if (index < 0) {
		return false;
	}

	values[index] = value;
	return true;
}


int SettingsBase::getIndex(const juce::String& id) const {

	initialiseParameters();

	for (int i = 0; i < descriptors.size(); ++i) {
		if (descriptors[i].id == id) {

			return i;
		}
	}

	return -1;
}


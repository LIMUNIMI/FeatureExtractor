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

juce::ValueTree SettingsBase::toValueTree() const
{
	initialiseParameters();

	juce::ValueTree vt("Settings");

	for (int i = 0; i < descriptors.size(); ++i) {
		vt.setProperty(descriptors[i].id, String(values[i]), nullptr);
	}
	return vt;
}

void SettingsBase::fromValueTree(const juce::ValueTree& vt)
{
	initialiseParameters();

	if (!vt.isValid()) {
		setDefaultValues();
		return;
	}

	for (int i = 0; i < descriptors.size(); ++i) {

		const auto& descriptor = descriptors[i];

		if (vt.hasProperty(descriptor.id)) {

			double val = vt.getProperty(descriptor.id).toString().getDoubleValue();
			if (descriptor.type == ParameterType::Int) {
				val = std::round(val);
			}

			values[i] = juce::jlimit(descriptor.minValue, descriptor.maxValue, val);
		}

		else {

			values[i] = descriptor.defaultValue;
		}
	}
}

void SettingsBase::setDefaultValues()
{
	initialiseParameters();

	for (int i = 0; i < descriptors.size(); ++i) {
		values[i] = descriptors[i].defaultValue;
	}
}

double SettingsBase::get(const juce::String& id) const {

	const int index = getIndex(id);

	if (index >= 0) {
		return values[index];
	}

	return 0.0;

}

bool SettingsBase::set(const juce::String& id, double value)
{
	const int index = getIndex(id);

	if (index < 0) {
		return false;
	}

	values[index] = value;
	return true;
}


const std::vector<ParameterDescriptor>& SettingsBase::parameters() const
{
	initialiseParameters();
	return descriptors;
}
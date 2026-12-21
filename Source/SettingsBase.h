#pragma once
#include <JuceHeader.h>
#include "ParameterDescriptor.h"

class SettingsBase {
public:

	SettingsBase() {};
	virtual ~SettingsBase() {};

	virtual std::vector<ParameterDescriptor> describeParameters() const = 0;
	String getSignature() const;

	double getValue(const juce::String& id) const;
	bool setValue(const juce::String& id, double value);
	void setDefaultValues();

	juce::ValueTree toValueTree() const;
	void fromValueTree(const juce::ValueTree& tree);

	double get(const juce::String& id) const;
	bool set(const juce::String& id, double value);
	const std::vector<ParameterDescriptor>& parameters() const;

private:
	void initialiseParameters() const;
	int getIndex(const juce::String& name) const;

	mutable std::vector<ParameterDescriptor> descriptors;
	mutable std::vector<double> values;
	mutable bool initialised = false;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SettingsBase);
};
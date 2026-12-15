#pragma once
#include <JuceHeader.h>
#include "Setup.h"

const juce::String SETUP_FILE_EXTENSION = ".xml";

struct LoadedSetup {
	Setup setup;
	bool error = true;
	juce::String message;
};

juce::ValueTree setupToValueTree(const Setup& setup);
LoadedSetup setupFromValueTree(const juce::ValueTree& vt);

bool saveSetup(const Setup& setup, const juce::File& file);
LoadedSetup loadSetup(const juce::File& file);

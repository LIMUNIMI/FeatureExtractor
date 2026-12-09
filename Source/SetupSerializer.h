#pragma once
#include <JuceHeader.h>
#include "Setup.h"

constexpr const char* SETUP_FILE_EXTENSION = ".xml";

struct LoadedSetup {
	Setup setup;
	bool error = true;
	juce::String message;
};

juce::ValueTree setupToValueTree(const Setup& setup);
LoadedSetup setupFromValueTree(const juce::ValueTree& vt);

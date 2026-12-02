#pragma once
#include <JuceHeader.h>
#include "SettingsBase.h"
#include "Features.h"
#include "Functionals.h"
#include "Setup.h"

std::unique_ptr<SettingsBase> makeSettings(const juce::String& featureName);
std::unique_ptr<Feature> makeFeature(const juce::String& name, const SettingsBase& settings);
std::unique_ptr<Functional> makeFunctional(const juce::String& name);

bool instantiateFeatures(const Setup& setup, std::vector<std::unique_ptr<Feature>>& features);
bool instantiateFunctionals(const Setup& setup, std::vector<std::unique_ptr<Functional>>& functionals);

juce::StringArray getFeatures();
juce::StringArray getFunctionals();

Setup makeSetup();

std::unique_ptr<SettingsBase> makeDefaultSettings(const juce::String& featureName);
Setup makeDefaultSetup();

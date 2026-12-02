#pragma once
#include <JuceHeader.h>
#include "SettingsBase.h"
#include "CsvFormat.h"

struct FeatureRequest { juce::String name; std::unique_ptr<SettingsBase> settings; };

struct CsvOptions {
    CsvFormat format;
    Export exportMode = Export::Aggregate;
};

struct Setup {
    int version = 1;
    std::vector<FeatureRequest>  features;
    std::vector<juce::String>    functionals;
    CsvOptions                   csv;

    void addFeature(juce::String name, std::unique_ptr<SettingsBase> settings);
    juce::String getSignature() const;
    // cresce nelle fasi successive
};

juce::String exportModeToString(Export mode);
Export exportModeFromString(const juce::String& mode);




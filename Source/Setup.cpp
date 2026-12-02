#include "Setup.h"

void Setup::addFeature(juce::String name, std::unique_ptr<SettingsBase> settings) {

    FeatureRequest request;
    request.name = name;
    request.settings = std::move(settings);
    features.push_back(std::move(request));
}

juce::String Setup::getSignature() const {

    juce::String s;
    s << "{version = " << version;

    s << "\nFeatures: ";
    for (int i = 0; i < features.size(); i++) {
        if (i > 0) {
            s << ", ";
        }

        s << features[i].name << "{";

        if (features[i].settings != nullptr) {
            s << features[i].settings->getSignature();
        }
        else {
            s << "";
        }

        s << "}";
    }

    s << "\nFunctionals: ";
    for (int j = 0; j < functionals.size(); j++) {
        if (j > 0) {
            s << ", ";
        }
        s << functionals[j];
    }
    s << "\nCSVOptions: ";
    s << "sep = \"" << csv.format.sep << "\", decimalSep = \"" << csv.format.decimalSep
        << "\", precision = " << csv.format.precision << ", exportMode = " << exportModeToString(csv.exportMode) << "}";

    return s;
}

juce::String exportModeToString(Export exportMode) {

    switch (exportMode) {
    case Export::Aggregate: return "Aggregate";
    case Export::Frame:     return "Frame";
    case Export::Both:      return "Both";
    }

    return "Aggregate";
}

Export exportModeFromString(const juce::String& mode) {

    if (mode == "Aggregate") {
        return Export::Aggregate;
    }

    if (mode == "Frame") {
        return Export::Frame;
    }

    if (mode == "Both") {
        return Export::Both;
    }

    return Export::Aggregate;

}
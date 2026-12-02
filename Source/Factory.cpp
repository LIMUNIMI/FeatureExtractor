#include "Factory.h"
#include "TemporalFeatures.h"
#include "SpectralFeatures.h"
#include "FeaturesSettings.h"

std::unique_ptr<SettingsBase> makeSettings(const juce::String& featureName) {

	if (featureName == "RRMS") {

		return std::make_unique<RRMSSettings>();

	}
	if (featureName == "PAN") {

		return std::make_unique<PANSettings>();

	}
	if (featureName == "Brightness") {

		return std::make_unique<BrightnessSettings>();

	}
	if (featureName == "ZCR") {

		return std::make_unique<ZCRSettings>();

	}
	if (featureName == "Spectral Moments") {

		return std::make_unique<SpectralMomentsSettings>();

	}
	if (featureName == "Fundamental frequency") {

		return std::make_unique<F0Settings>();

	}
	if (featureName == "Chromagram") {

		return std::make_unique<ChromagramSettings>();

	}

	return nullptr;
}

std::unique_ptr<Feature> makeFeature(const juce::String& name, const SettingsBase& settings) {

	if (name == "RRMS") {
		auto* typed = dynamic_cast<const RRMSSettings*>(&settings);
		if (typed == nullptr) { return nullptr;	}
		return std::make_unique<RRMS>(*typed);
	}
	if (name == "PAN") {
		auto* typed = dynamic_cast<const PANSettings*>(&settings);
		if (typed == nullptr) { return nullptr; }
		return std::make_unique<PAN>(*typed);
	}
	if (name == "Brightness") {
		auto* typed = dynamic_cast<const BrightnessSettings*>(&settings);
		if (typed == nullptr) { return nullptr; }
		return std::make_unique<Brightness>(*typed);
	}
	if (name == "ZCR") {
		auto* typed = dynamic_cast<const ZCRSettings*>(&settings);
		if (typed == nullptr) { return nullptr; }
		return std::make_unique<ZCR>(*typed);
	}
	if (name == "Spectral Moments") {
		auto* typed = dynamic_cast<const SpectralMomentsSettings*>(&settings);
		if (typed == nullptr) { return nullptr; }
		return std::make_unique<SpectralMoments>(*typed);
	}
	if (name == "Fundamental frequency") {
		auto* typed = dynamic_cast<const F0Settings*>(&settings);
		if (typed == nullptr) { return nullptr; }
		return std::make_unique<F0>(*typed);
	}
	if (name == "Chromagram") {
		auto* typed = dynamic_cast<const ChromagramSettings*>(&settings);
		if (typed == nullptr) { return nullptr; }
		return std::make_unique<Chromagram>(*typed);
	}

	return nullptr;
}

std::unique_ptr<Functional> makeFunctional(const juce::String& name) {

	if (name == "Average") {

		return std::make_unique<Average>();

	}
	if (name == "Median") {

		return std::make_unique<Median>();

	}
	if (name == "Standard deviation") {

		return std::make_unique<StdDev>();

	}
	if (name == "IQR") {

		return std::make_unique<IQR>();

	}
	if (name == "Max") {

		return std::make_unique<Max>();

	}
	if (name == "Min") {

		return std::make_unique<Min>();

	}

	return nullptr;

}

bool instantiateFeatures(const Setup& setup, std::vector<std::unique_ptr<Feature>>& features) {

	features.clear();

	for (const auto& request : setup.features) {
		if (request.settings == nullptr) {
			features.clear();
			return false;
		}

		auto feature = makeFeature(request.name, *request.settings);

		if (feature == nullptr) {
			features.clear();
			return false;
		}

		features.push_back(std::move(feature));
	}

	return true;

}

bool instantiateFunctionals(const Setup& setup, std::vector<std::unique_ptr<Functional>>& functionals) {

	functionals.clear();

	for (const auto& name : setup.functionals) {

		auto functional = makeFunctional(name);

		if (functional == nullptr) {
			functionals.clear();
			return false;
		}

		functionals.push_back(std::move(functional));
	}

	return true;

}

juce::StringArray getFeatures() {

	return { "RRMS", "PAN", "Brightness", "ZCR", "Spectral Moments", "Chromagram", "Fundamental frequency" };
};

juce::StringArray getFunctionals() {

	return { "Average", "Median", "Standard deviation", "IQR", "Max", "Min" };
};

Setup makeSetup() {

	Setup setup;

	for (const auto& feature : getFeatures()) {

		setup.addFeature(feature, makeSettings(feature));

	}

	for (const auto& functional : getFunctionals()) {

		setup.functionals.push_back(functional);

	}

	return setup;
}


Setup makeDefaultSetup()
{
	Setup setup;

	for (const auto& name : getFeatures())
		setup.addFeature(name, makeDefaultSettings(name));

	for (const auto& name : getFunctionals())
		setup.functionals.push_back(name);

	return setup;       
}

std::unique_ptr<SettingsBase> makeDefaultSettings(const juce::String& featureName)
{
	if (featureName == "RRMS")                   return std::make_unique<RRMSSettings>();
	if (featureName == "PAN")                    return std::make_unique<PANSettings>();
	if (featureName == "Brightness")             return std::make_unique<BrightnessSettings>();
	if (featureName == "ZCR")                    return std::make_unique<ZCRSettings>();
	if (featureName == "Spectral Moments")       return std::make_unique<SpectralMomentsSettings>();
	if (featureName == "Chromagram")             return std::make_unique<ChromagramSettings>();
	if (featureName == "Fundamental frequency")  return std::make_unique<F0Settings>();

	return nullptr;
}




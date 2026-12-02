#pragma once
#include <JuceHeader.h>
#include "Features.h"
#include "FeaturesSettings.h"

class RRMS : public Feature {
public:
	RRMS(const RRMSSettings& settings = RRMSSettings()) : RRMS(settings.windowSize(), 1.0f) {}
	RRMS(float windowSeconds, float maxSeconds) : maxTime(maxSeconds), rmsTime(windowSeconds) {} // usato da Brigthness
	~RRMS() {}

	String getName() const override { return "RRMS"; }

	void prepareToPlay(double, int) override;

	void releaseResources() override;

	void processBlock(AudioBuffer<float>& buffer) override;

	juce::StringArray outputNames() const override { return "RMS"; };   
	const std::vector<float>& values() const override { return rmsValue; };

private:
	void reset();

	AudioBuffer<float> aux;
	std::vector<float> rmsValue = { 0.0f };
	float avg = 0;
	AudioBuffer<float> history;
	int historyIndex = 0;
	float maxTime;
	double sampleRate = 44100.;
	float rmsTime;
	int windowSize = 1543;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RRMS)
};

class PAN : public Feature {
public:
	PAN(const PANSettings& settings = PANSettings()) : silenceThreshold(settings.silenceThreshold()) {}

	~PAN() {}

	String getName() const override { return "PAN"; }

	void prepareToPlay(double, int) override { panValue = { 0.0f }; };

	void releaseResources() override {};

	void processBlock(AudioBuffer<float>& buffer) override;

	juce::StringArray outputNames() const override { return "PAN"; };
	const std::vector<float>& values() const override { return panValue; };

private:
	std::vector<float> panValue = { 0.0f };
	float silenceThreshold;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PAN)
};

class Brightness : public Feature {
public:
	Brightness(const BrightnessSettings& settings = BrightnessSettings()) : envelope(settings.windowSize(), 1.0f),
		filterEnvelope(settings.windowSize(), 1.0f), silenceThreshold(settings.silenceThreshold()) {}
	~Brightness() {}

	String getName() const override { return "Brightness"; }

	void prepareToPlay(double sr, int samplesPerBlock) override;

	void releaseResources() override;

	void processBlock(AudioBuffer<float>& buffer) override;

	juce::StringArray outputNames() const override { return "Brightness"; };
	const std::vector<float>& values() const override { return brightValue; };

private:
	AudioBuffer<float> filterBuffer;
	std::vector<float> brightValue = { 0.0f };
	double sampleRate = 44100.;
	RRMS envelope, filterEnvelope;
	float lastSample = 0.0f;
	float silenceThreshold;


	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Brightness)
};

class ZCR : public Feature {
public:
	ZCR(const ZCRSettings& settings = ZCRSettings()) : crossThreshold(settings.crossThreshold()) {}

	~ZCR() {}

	String getName() const override { return "ZCR"; }

	void prepareToPlay(double, int) override { lastSign = 0; zcrValue = { 0.0f }; };

	void releaseResources() override {};

	void processBlock(AudioBuffer<float>& buffer) override;

	juce::StringArray outputNames() const override { return "ZCR"; };
	const std::vector<float>& values() const override { return zcrValue; };

private:
	std::vector<float> zcrValue = { 0.0f };
	int lastSign = 0;
	float crossThreshold;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ZCR)
};
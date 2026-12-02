#pragma once
#include <JuceHeader.h>
#include "Features.h"
#include "FeaturesSettings.h"


class SpectralMoments : public SpectralFeature {
public:
	SpectralMoments(const SpectralMomentsSettings& settings = SpectralMomentsSettings()) :
		SpectralFeature(settings.fftOrder()), magnitudeThreshold(settings.magnitudeThreshold()) {}
	~SpectralMoments() {};

	void prepareToPlay(double sr, int samplesPerBlock) override {
		SpectralFeature::prepareToPlay(sr, samplesPerBlock);
		centroid = 0.0f;
		spread = 0.0f;
		skewness = 0.0f;
		kurtosis = 0.0f;
		moments = { 0.0f, 0.0f, 0.0f, 0.0f };
	}

	String getName() const override { return "Spectral Moments"; }

	juce::StringArray outputNames() const override { return { "Centroid", "Spread", "Skewness", "Kurtosis" }; };
	const std::vector<float>& values() const override { return moments; };

	void calculateSpectralFeatures(const std::vector<float>& magnitudes, int fftSize, int numBins) override;

private:
	float centroid = 0.0f;
	float spread = 0.0f;
	float skewness = 0.0f;
	float kurtosis = 0.0f;
	std::vector<float> moments = { 0.0f, 0.0f, 0.0f, 0.0f };

	float magnitudeThreshold;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SpectralMoments)
};

class F0 : public SpectralFeature {
public:
	F0(const F0Settings& settings = F0Settings()) :SpectralFeature(settings.fftOrder()), minFreq(settings.minFreq()),
		maxFreq(settings.minFreq()), strengthThreshold(settings.strengthThreshold()), numCandidates(settings.numCandidates()) {}
	~F0() {};

	void prepareToPlay(double sr, int samplesPerBlock) override {
		SpectralFeature::prepareToPlay(sr, samplesPerBlock);
		sampleRate = sampleRate;
		blockSize = samplesPerBlock; 
		setupAlgorithmParameters(); 
		currentPitchHz = 0.0f;
		currentStrength = 0.0f;
		f0 = { 0.0f };
	}

	String getName() const override { return "Fundamental frequency"; }

	juce::StringArray outputNames() const override { return "Fundamental Frequency"; };
	const std::vector<float>& values() const override { return f0; };

	void calculateSpectralFeatures(const std::vector<float>& magnitudes, int fftSize, int numBins) override;

private:

	// Parametri base 
	double sampleRate = 44100.0;
	int blockSize = 512;
	float currentPitchHz = 0.0f;
	float currentStrength = 0.0f;
	std::vector<float> f0 = { 0.0f };
	int numCandidates;

	// Parametri algoritmo SWIPE 
	double minFreq = 80.0;
	double maxFreq = 2000.0;
	double strengthThreshold = 0.15; // DEBUG !!!! 0.5 

	// Strutture dati SWIPE
	std::vector<double> pitchCandidates;
	std::vector<double> erbFrequencies;
	std::vector<int> primes;

	// Matrici per analisi 
	std::vector<std::vector<float>> loudnessMatrix;
	std::vector<float> strengthVector;

	//setup
	void setupAlgorithmParameters();
	void generatePitchCandidates();
	void generatePrimes(int maxHarmonic);

	//analisi
	void calculateStrength();
	void findPitch();

	// Funzioni matematiche 
	double hzToErb(double hz);
	double erbToHz(double erb);
	std::vector<int> sieve(int n);

	float interpolatePeak(const std::vector<float>& data, int peakIndex);

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(F0)
};

class Chromagram : public SpectralFeature {
public:
	Chromagram(const ChromagramSettings& settings = ChromagramSettings()) :SpectralFeature(settings.fftOrder()),
		minFreq(settings.minFreq()), energyThreshold(settings.energyThreshold()) {}
	~Chromagram() {};

	void prepareToPlay(double sr, int samplesPerBlock) override;

	String getName() const override { return "Chromagram"; }

	void releaseResources() override {
		SpectralFeature::releaseResources();
		std::fill(chroma.begin(), chroma.end(), 0.0f);
	}

	juce::StringArray outputNames() const override { return { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }; };
	const std::vector<float>& values() const override { return chroma; };
	
	void calculateSpectralFeatures(const std::vector<float>& magnitudes, int fftSize, int numBins) override;

private:
	std::vector<float> chroma = std::vector<float>(12, 0.0f);
	float minFreq;
	float energyThreshold;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Chromagram)
};
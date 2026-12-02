#pragma once
#include <JuceHeader.h>
#include "SettingsBase.h"
#include "Costants.h"

// Temporal Features

class RRMSSettings : public SettingsBase {
public:
	std::vector<ParameterDescriptor> describeParameters() const override {

		return {
			ParameterDescriptor::make("windowSize", "RMS window", ParameterType::Float, 0.01, 1.0, 0.035, ParameterUnit::s, ParameterScale::Lin,
				"Length of the sliding window")
		};

	}

	float windowSize() const { return (float) getValue("windowSize"); }

};

class PANSettings : public SettingsBase {
public:
	std::vector<ParameterDescriptor> describeParameters() const override {

		return {
			ParameterDescriptor::make("silenceThreshold", "Silence threshold", ParameterType::Float, 0.0, 1.0, (double)SILENCE_THRESH_SOFT, 
				ParameterUnit::Amplitude, ParameterScale::Lin, "Below this threshold the PAN is reported as 0")
		};
	}

	float silenceThreshold() const { return (float) getValue("silenceThreshold"); }

};

class BrightnessSettings : public SettingsBase {
public:
	std::vector<ParameterDescriptor> describeParameters() const override {

		return {
			ParameterDescriptor::make("windowSize", "Envelope window", ParameterType::Float, 0.01, 1.0, 0.035, ParameterUnit::s, ParameterScale::Lin, 
				"Length of the sliding window of the two RMS on which brightness is computed"),

			ParameterDescriptor::make("silenceThreshold", "Silence Threshold", ParameterType::Float, 0.0, 1.0, (double)SILENCE_THRESH_SOFT, 
				ParameterUnit::Amplitude, ParameterScale::Lin, "Below this threshold the brightness is reported as 0")
		};
	}

	float windowSize() const { return (float) getValue("windowSize"); }
	float silenceThreshold() const { return (float) getValue("silenceThreshold"); }

};

class ZCRSettings : public SettingsBase {
public:
	std::vector<ParameterDescriptor> describeParameters() const override {

		return {
			ParameterDescriptor::make("crossThreshold", "Cross threshold", ParameterType::Float, 0.0, 1.0, (double)SILENCE_THRESH_HARD, 
				ParameterUnit::Amplitude, ParameterScale::Lin, "Samples with an absolute value lower than the threshold are ignored")
		};
	}

	float crossThreshold() const { return (float) getValue("crossThreshold"); }
};

// Spectral Features

class SpectralMomentsSettings : public SettingsBase {
public:
	std::vector<ParameterDescriptor> describeParameters() const override {

		return {
			ParameterDescriptor::make("fftOrder", "FFT order", ParameterType::Int, 5, 15, 10 , ParameterUnit::None, ParameterScale::Lin,
				ParameterAxis::Frequency, "designates the size of the FFT window and the number of points on which it will operate corresponds to 2 to the power of the order"),

			ParameterDescriptor::make("magnitudeThreshold", "Magnitude threshold", ParameterType::Float, (double)SILENCE_THRESH_HARD, 1.0, (double)SILENCE_THRESH_SOFT, 
				ParameterUnit::Amplitude, ParameterScale::Log, ParameterAxis::None, "Frames where summed FFT magnitude is below this are treated as silence")
		};
	}

	int fftOrder() const { return (int) getValue("fftOrder"); }
	float magnitudeThreshold() const { return (float) getValue("magnitudeThreshold"); }
};

class F0Settings : public SettingsBase {
public:
	std::vector<ParameterDescriptor> describeParameters() const override {

		return {
			ParameterDescriptor::make("fftOrder", "FFT order", ParameterType::Int, 5, 15, 12 , ParameterUnit::None, ParameterScale::Lin,
				ParameterAxis::Frequency, "designates the size of the FFT window and the number of points on which it will operate corresponds to 2 to the power of the order"),

			ParameterDescriptor::make("minFreq", "Lowest pitch", ParameterType::Float, 20.0 , 220.0, 80.0, ParameterUnit::Hz, ParameterScale::Log,
				"Lower bound of the pitch search"),

			ParameterDescriptor::make("maxFreq", "Highest pitch", ParameterType::Float, 440.0 , 8000.0, 2000.0, ParameterUnit::Hz, ParameterScale::Log,
				"Upper bound of the pitch search"),

			ParameterDescriptor::make("strengthThreshold", "Strength threshold", ParameterType::Float, 0.0 , 1.0, 0.15, ParameterUnit::None, ParameterScale::Lin,
				"Minimum strength for a pitch to be accepted"),

			ParameterDescriptor::make("numCandidates", "Pitch candidates", ParameterType::Int, 20, 500, 100 , ParameterUnit::None, ParameterScale::Lin,
				"Number of candidates pitches")

		};
	}

	int fftOrder() const { return (int) getValue("fftOrder"); }
	double minFreq() const { return getValue("minFreq"); }
	double maxFreq() const { return getValue("maxFreq"); }
	double strengthThreshold() const { return getValue("strengthThreshold"); }
	int numCandidates() const { return (int) getValue("numCandidates"); }
};

class ChromagramSettings : public SettingsBase {
public:
	std::vector<ParameterDescriptor> describeParameters() const override {

		return {
			ParameterDescriptor::make("fftOrder", "FFT order", ParameterType::Int, 5, 15, 12 , ParameterUnit::None, ParameterScale::Lin,
				ParameterAxis::Frequency, "designates the size of the FFT window and the number of points on which it will operate corresponds to 2 to the power of the order"),

			ParameterDescriptor::make("minFreq", "Lowest Frequency", ParameterType::Float, 20.0 , 220.0, 32.7, ParameterUnit::Hz, ParameterScale::Log,
				"Spectral peaks below this frequency are ignored"),

			ParameterDescriptor::make("energyThreshold", "Energy threshold", ParameterType::Float, 1e-9 , 1e-3, (double)SILENCE_THRESH_HARD, ParameterUnit::Amplitude, ParameterScale::Log,
				"If the total chroma energy is below this threshold the frame will not be normalized")
		};
	}

	int fftOrder() const { return (int) getValue("fftOrder"); }
	float minFreq() const { return (float) getValue("minFreq"); }
	float energyThreshold() const { return (float) getValue("energyThreshold"); }
};
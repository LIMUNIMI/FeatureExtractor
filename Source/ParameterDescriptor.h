#pragma once
#include <JuceHeader.h>

enum class ParameterType { Int, Float, Double };
enum class ParameterUnit { None, Hz, s, Amplitude };
enum class ParameterScale { Lin, Log };
enum class ParameterAxis { None, Time, Frequency, Level, Amplitude };

struct ParameterDescriptor {
	String id;
	String name;
	ParameterType type = ParameterType::Int;
	double minValue = 0.;
	double maxValue = 1.;
	double defaultValue = 0.;
	ParameterUnit unit = ParameterUnit::None;
	ParameterScale scale = ParameterScale::Lin;
	String helpText;
	ParameterAxis axis = ParameterAxis::None;

	static ParameterDescriptor make(String id, String name, ParameterType type, double minValue, double maxValue, double defaultValue,
		ParameterUnit unit, ParameterScale scale, ParameterAxis axis, String helpText) {

		ParameterDescriptor descriptor;

		descriptor.id = id;
		descriptor.name = name;
		descriptor.type = type;
		descriptor.minValue = minValue;
		descriptor.maxValue = maxValue;
		descriptor.defaultValue = defaultValue;
		descriptor.unit = unit;
		descriptor.scale = scale;
		descriptor.axis = axis;
		descriptor.helpText = helpText;

		return descriptor;

	}

	static ParameterAxis deriveAxis(ParameterUnit unit) {

		switch (unit) {
		case ParameterUnit::Hz:        return ParameterAxis::Frequency;
		case ParameterUnit::s:         return ParameterAxis::Time;
		case ParameterUnit::Amplitude: return ParameterAxis::Amplitude;
		case ParameterUnit::None:      break;
		}
		return ParameterAxis::None;
	}

	static ParameterDescriptor make(String id, String name, ParameterType type, double minValue, double maxValue, double defaultValue,
		ParameterUnit unit, ParameterScale scale, String helpText) {

		ParameterAxis axis = deriveAxis(unit);
		return make(id, name, type, minValue, maxValue, defaultValue, unit, scale, axis, helpText);
	}

};
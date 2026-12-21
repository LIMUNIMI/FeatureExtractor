#pragma once
#include <JuceHeader.h>
#include "ParameterDescriptor.h"

class ParametersPanel : public juce::Component {
public:
	using Reader = std::function<double(const juce::String& id)>;
	using Writer = std::function<void(const juce::String& id, double value)>;

	ParametersPanel(const juce::String& title, std::vector<ParameterDescriptor> descriptors, Reader readValue, Writer writeValue)
		: read(std::move(readValue)), write(std::move(writeValue)) {

		titleLabel.setText(title, juce::dontSendNotification);
		titleLabel.setFont(juce::Font(16.0f, juce::Font::bold));
		titleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
		addAndMakeVisible(titleLabel);

		resetButton.setButtonText("Reset to default");
		resetButton.onClick = [this] { resetAll(); };
		addAndMakeVisible(resetButton);

		for (const ParameterDescriptor& descriptor : descriptors) {

			auto row = std::make_unique<Row>(descriptor);
			configure(*row);

			addAndMakeVisible(row->label);
			addAndMakeVisible(row->slider);
			rows.push_back(std::move(row));
		}

		emptyLabel.setText("This feature has no parameters", juce::dontSendNotification);
		emptyLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.7f));
		addChildComponent(emptyLabel);
		emptyLabel.setVisible(rows.empty());
	}

	int getRowsHeight() const	{
		int numRows;
		if ( rows.empty()) {numRows = 1; }
		else { numRows = (int)rows.size(); }

		return 2 * margin + titleHeight + numRows * rowHeight + (numRows - 1) * rowGap;
	}

	void resized() override {
		auto area = getLocalBounds().reduced(margin);

		auto titleRow = area.removeFromTop(titleHeight);
		resetButton.setBounds(titleRow.removeFromRight(130));
		titleLabel.setBounds(titleRow);

		area.removeFromTop(8);

		if (rows.empty()) {
			emptyLabel.setBounds(area.removeFromTop(rowHeight));
			return;
		}

		for (auto& row : rows) {
			auto line = area.removeFromTop(rowHeight);
			row->label.setBounds(line.removeFromLeft((int)(line.getWidth() * 0.38f)));
			row->slider.setBounds(line);

			area.removeFromTop(rowGap);
		}
	}

private:
	struct Row {
		Row(const ParameterDescriptor& descriptor) : paramDescriptor(descriptor) {}

		ParameterDescriptor paramDescriptor;
		juce::Label label;
		juce::Slider slider{ juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight };
	};

	static juce::String unitSuffix(const ParameterDescriptor& d) {
		switch (d.unit) {
		case ParameterUnit::Hz:  return " Hz";
		case ParameterUnit::s:   return " s";
		default:                 return {};
		}
	}

	static juce::String formatValue(const ParameterDescriptor& descriptor, double value) {
		juce::String text;

		if (descriptor.type == ParameterType::Int) {
			text = juce::String((int)std::round(value));
		}
		else {
			text = juce::String::toDecimalStringWithSignificantFigures(value, 4);
		}
		return text + unitSuffix(descriptor);
	}

	void configure(Row& row) {
		const auto& descriptor = row.paramDescriptor;

		row.label.setText(descriptor.name, juce::dontSendNotification);
		row.label.setColour(juce::Label::textColourId, juce::Colours::white);
		row.label.setTooltip(descriptor.helpText);

		auto& slider = row.slider;

		double interval;

		if (descriptor.type == ParameterType::Int) { interval = 1.; }
		else { interval = 0.; }

		slider.setRange(descriptor.minValue, descriptor.maxValue, interval);

		if (descriptor.scale == ParameterScale::Log) {
			slider.setSkewFactorFromMidPoint(std::sqrt(descriptor.minValue * descriptor.maxValue));
		}

		slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 100, 22);
		slider.setDoubleClickReturnValue(true, descriptor.defaultValue);
		slider.setTooltip(descriptor.helpText);

		slider.textFromValueFunction = [descriptor](double val) { return formatValue(descriptor, val); };
		slider.valueFromTextFunction = [](const juce::String& text) { return text.getDoubleValue(); };

		slider.setValue(read(descriptor.id), juce::dontSendNotification);

		slider.onValueChange = [this, &row] {
			write(row.paramDescriptor.id, row.slider.getValue());
			row.slider.setValue(read(row.paramDescriptor.id), juce::dontSendNotification);
		};
	}

	void resetAll() {
		for (auto& row : rows) {
			write(row->paramDescriptor.id, row->paramDescriptor.defaultValue);
			row->slider.setValue(read(row->paramDescriptor.id), juce::dontSendNotification);
		}
	}

	static constexpr int margin = 12;
	static constexpr int titleHeight = 26;
	static constexpr int rowHeight = 28;
	static constexpr int rowGap = 4;

	Reader read;
	Writer write;

	juce::Label titleLabel, emptyLabel;
	juce::TextButton resetButton;
	std::vector<std::unique_ptr<Row>> rows;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ParametersPanel)
};
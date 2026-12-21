#pragma once
#include <JuceHeader.h>
#include "Factory.h"

class FeatList : public juce::Component, public juce::ListBoxModel {
public:
    FeatList() : features(getFeatures()) {

        addAndMakeVisible(&featuresGroup);
        featuresGroup.setText("Features");
        featuresGroup.setTextLabelPosition(juce::Justification::centredLeft);
        featuresGroup.setColour(juce::GroupComponent::textColourId, juce::Colours::white);
        featuresGroup.setColour(juce::GroupComponent::outlineColourId, juce::Colours::white.withAlpha(0.4f));

        addAndMakeVisible(&featListBox);
        featListBox.setModel(this);
        featListBox.setColour(juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        featListBox.setRowHeight(25);
        featListBox.setMultipleSelectionEnabled(true);
        featListBox.setClickingTogglesRowSelection(true);
    }

    ~FeatList() override {}

    void paint(juce::Graphics& g) override {
        g.fillAll(juce::Colours::transparentBlack);
    };

    void resized() override {
        auto area = getLocalBounds();

        featuresGroup.setBounds(area);

        featListBox.setBounds(area.reduced(5, 5).withTrimmedTop(15));
    }

    int getNumRows() override {
        return (int)features.size();
    }

    void paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override {
        if (rowIsSelected) {
            g.fillAll(juce::Colours::white.withAlpha(0.1f));

            g.setColour(juce::Colours::white);
            g.setFont(juce::Font("Sans-Serif", 18.0f, juce::Font::plain));
        }

        g.setColour(juce::Colours::white);
        g.setFont(juce::Font("Sans-Serif", 14.0f, juce::Font::plain));

        if (rowNumber < (int)features.size()) {
            g.drawText(features[rowNumber], 10, 0, width, height, juce::Justification::centredLeft);
        }
    }

    std::function<void()> onSelectionChanged;

    void selectedRowsChanged(int lastRowSelected) override {
        if (onSelectionChanged) onSelectionChanged();
    }


    bool isRowSelected(int row) {
        return featListBox.isRowSelected(row);
    }

    juce::StringArray getSelected() const {
        juce::StringArray selected;

        for (int row = 0; row < features.size(); ++row) {
            if (featListBox.isRowSelected(row)) {
                selected.add(features[row]);
            }
        }
        return selected;
    }

    void setSelected(const juce::StringArray& selected) {
        juce::SparseSet<int> rows;

        for (int row = 0; row < features.size(); ++row) {
            if (selected.contains(features[row])) {
                rows.addRange(juce::Range<int>(row, row + 1));
            }
        }
        featListBox.setSelectedRows(rows, juce::dontSendNotification);
    }

    std::function<void(const juce::String& featureName, juce::Rectangle<int> screenArea)> onParametersRequested;

    class RowClickHandler : public juce::Component, public juce::TooltipClient {
    public:
        RowClickHandler(FeatList& list) : owner(list) {
            settingsIcon = juce::Drawable::createFromImageData(BinaryData::wrench_svg, BinaryData::wrench_svgSize);
        }

        int row = -1;

        void paint(juce::Graphics& g) override {
            const auto area = getSettingsArea();
            const auto iconBounds = area.toFloat().reduced(7.0f, 5.0f);

            if (hovering && isEnabled()) {
                g.setColour(juce::Colours::white.withAlpha(0.15f));
                g.fillRoundedRectangle(area.reduced(2, 4).toFloat(), 4.0f);
            }

            const float alpha = !isEnabled() ? 0.2f : (hovering ? 1.0f : 0.55f);
            settingsIcon->drawWithin(g, iconBounds, juce::RectanglePlacement::centred, alpha);
        }

        void mouseMove(const juce::MouseEvent& e) override { setHover(getSettingsArea().contains(e.getPosition())); }
        void mouseExit(const juce::MouseEvent&) override { setHover(false); }
        void enablementChanged() override { repaint(); }

        void mouseDown(const juce::MouseEvent& e) override {
            if (!isEnabled()) return;    

            if (getSettingsArea().contains(e.getPosition())) {
                owner.requestParameters(row);                  
            }

            else {
                owner.toggleRow(row, e.mods);
            }
            
        }

        juce::String getTooltip() override { return juce::String(); }

    private:
        juce::Rectangle<int> getSettingsArea() const { return { getWidth() - 28, 0, 28, getHeight() }; }

        void setHover(bool over) {
            if (over == hovering) return;

            hovering = over;
            setMouseCursor(over ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
            repaint();
        }

        FeatList& owner;
        bool hovering = false;

        std::unique_ptr<juce::Drawable> settingsIcon;

    };

    juce::Component* refreshComponentForRow(int rowNumber, bool, juce::Component* existing) override {
        if (rowNumber < 0 || rowNumber >= features.size()) {
            delete existing;
            return nullptr;
        }

        auto* handler = dynamic_cast<RowClickHandler*>(existing);
        if (handler == nullptr) {
            delete existing;
            handler = new RowClickHandler(*this);
        }

        handler->row = rowNumber;
        return handler;
    }

    void toggleRow(int row, const juce::ModifierKeys& mods) {
        featListBox.selectRowsBasedOnModifierKeys(row, mods, false);    
    }

    void requestParameters(int row) {
        if (row < 0 || row >= features.size() || !onParametersRequested) return;

        const auto rowArea = featListBox.getRowPosition(row, true);
        onParametersRequested(features[row], featListBox.localAreaToGlobal(rowArea));
    }

private:
    juce::ListBox featListBox;
    juce::StringArray features;
    juce::GroupComponent featuresGroup;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FeatList)
};
#pragma once
#include <JuceHeader.h>
#include "FunctionalList.h"
#include "FeatureList.h"
#include "ExtractionEngine.h"
#include "MyTheme.h"
#include "Setup.h"
#include "CsvFormat.h"
#include "SetupFile.h"
#include "ParamPanel.h"


class MainComponent  : public AudioAppComponent {
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:

    Label batchOutputLabel;
    Label liveOutputLabel;

    SectionPanel inputPanel{ "Input",    juce::Colour::fromString("#FF2D9CFF") };
    SectionPanel analysisPanel{ "Analysis", juce::Colour::fromString("#FFA700FF") };
    SectionPanel meteringPanel{ "Waveform", juce::Colour::fromString("#FFFF7B00") };
    SectionPanel outputPanel{ "Output",   juce::Colour::fromString("#FF42C800") };

    ModernLookAndFeel customLF;

    CircleIconButton settingsBtn{ "Settings", BinaryData::settings_svg, BinaryData::settings_svgSize };
    CircleIconButton monitorBtn{ "Monitor", BinaryData::headphones_svg, BinaryData::headphones_svgSize };
    TextButton setupButton{ "Setup" };

    AudioVisualiserComponent waveViewer{ 1 }; //per ora un canale

    void updateInterfaceState();

    std::shared_ptr<Setup> buildSetup() const;

    Label csvLabel;
    FuncList funcList;
    FeatList featList;
    MyFeatureExtractor extractor{ deviceManager };
    TextEditor csvNameEditor;
    Label csvSelectFolderLabel;
    Label csvNameLabel;
    CsvOptions csvOptions;

    //sample rate
    Slider rateSlider;
    Label rateLabel;


    //midi  
    ComboBox midiOutputList; //midi out list for user selection
    Label midiOutputListLabel;
    ToggleButton midiCheck;
    Label midiTitleLabel;

    //osc 
    Label oscIPLabel, oscPortLabel;
    TextEditor oscIPEditor, oscPortEditor;
    ToggleButton oscCheck;
    Label oscTitleLabel;

    //csv
    TextButton csvPathButton;
    void pathButtonClicked();
    std::unique_ptr<FileChooser> chooser;

    Label exportLabel;
    Label sepLabel; 
    Label decSepLabel;
    Label precisionLabel;
    ComboBox exportModeList, precisionList;

    TextEditor sepEditor, decSepEditor;
    void updateBatch();

    //setup
    Label setupLabel;
    SetupFile setupFile;
    std::map<juce::String, std::unique_ptr<SettingsBase>> settingsByFeature;
    std::unique_ptr<juce::FileChooser> setupChooser;

    void commitSetup();
    void applySetup(const Setup& setup);
    void updateSetupLabel();
    void showSetupMenu();
    void confirmDiscard(std::function<void()> proceed);
    void openSetup(const juce::File& file);
    void openSetupDialog();
    void saveSetup(std::function<void()> then = nullptr);
    void saveSetupAs(std::function<void()> then = nullptr);

    // Parameters Panel
    juce::TooltipWindow tooltipWindow{ this, 400 };
    void showParameters(const juce::String& featureName, juce::Rectangle<int> area);
    void setParameter(const juce::String& featureName, const juce::String& paramId, double newValue);
    double getParameter(const juce::String& featureName, const juce::String& paramId) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
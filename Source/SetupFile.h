#pragma once
#include <JuceHeader.h>
#include "Setup.h"
#include "SetupSerializer.h"       

class SetupFile {
public:
	SetupFile();

	// folder
	static juce::File getFolder();

	// document
	juce::String getDisplayName() const;
	bool hasSetupFile() const { return currentSetupFile != juce::File(); }
	bool hasChanged(const Setup& setup) const { return setup.getSignature() != savedSignature; }

	juce::File getSetupFile() const {	return currentSetupFile; }

	bool save(const Setup& setup);
	bool saveAs(const Setup& setup, const juce::File& file);

	LoadedSetup read(const juce::File& file) const { return loadSetup(file); }

	void setSetupFile(const juce::File& file, const Setup& setup);
	void setUntitledSetupFile(const Setup& setup);

	// autosave & last setup
	void autosave(const Setup& setup) const;

	struct Autosaved {
		LoadedSetup loaded;
		juce::File file;
	};

	Autosaved loadAutosave() const;

	// recenti
	void refreshRecent();
	int getNumRecent() const { return recents.getNumFiles(); }

	juce::File getRecentSetupFile(int index) const { return recents.getFile(index); }

	void fillRecentMenu(juce::PopupMenu& menu, int firstItemId);

private:

	void addRecent(const juce::File& file);

	juce::File folder;

	juce::File autosaveSetupFile;

	juce::File currentSetupFile;

	juce::String savedSignature;

	juce::File recentSetupFile;
	juce::RecentlyOpenedFilesList recents;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SetupFile)
};
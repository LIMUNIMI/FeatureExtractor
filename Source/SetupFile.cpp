#include "SetupFile.h"

SetupFile::SetupFile() {
	folder = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getChildFile("FeatureExtractor");
	folder.createDirectory();

	recentSetupFile = folder.getChildFile("recents.txt");
	autosaveSetupFile = folder.getChildFile("lastSetup" + SETUP_FILE_EXTENSION);

	recents.setMaxNumberOfItems(4);
	recents.restoreFromString(recentSetupFile.loadFileAsString());
	refreshRecent();
}

juce::File SetupFile::getFolder() {
	const juce::File documents = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
	const juce::File folder = documents.getChildFile("FeatureExtractor");

	folder.createDirectory();

	if (folder.isDirectory()) {
		return folder;
	}

	return documents;
}

juce::String SetupFile::getDisplayName() const {
	if (hasSetupFile()) {
		return currentSetupFile.getFileNameWithoutExtension();
	}

	return juce::String("Untitled");
}

bool SetupFile::save(const Setup& setup) {
	if (!hasSetupFile() || !saveSetup(setup, currentSetupFile)) {
		return false;
	}

	savedSignature = setup.getSignature();

	return true;
}

bool SetupFile::saveAs(const Setup& setup, const juce::File& file) {
	if (!saveSetup(setup, file)) {
		return false;
	}

	currentSetupFile = file;
	savedSignature = setup.getSignature();
	addRecent(file);

	return true;
}

void SetupFile::setSetupFile(const juce::File& file, const Setup& setup) {
	currentSetupFile = file;
	savedSignature = setup.getSignature();
	addRecent(file);
}

void SetupFile::setUntitledSetupFile(const Setup& setup) {
	currentSetupFile = juce::File();
	savedSignature = setup.getSignature();
}

void SetupFile::autosave(const Setup& setup) const {

	juce::ValueTree tree = setupToValueTree(setup);

	if (hasSetupFile()) { 
		tree.setProperty("file", getSetupFile().getFullPathName(), nullptr); 
	}
	else {
		tree.setProperty("file", juce::String(), nullptr);
	}

	juce::TemporaryFile temp(autosaveSetupFile);

	if (temp.getFile().replaceWithText(tree.toXmlString())) {
		temp.overwriteTargetFileWithTemporary();
	}
}

SetupFile::Autosaved SetupFile::loadAutosave() const{

	Autosaved result;
	result.loaded.error = true;

	const auto xml = juce::XmlDocument::parse(autosaveSetupFile);
	if (xml == nullptr) { return result; }

	const juce::ValueTree tree = juce::ValueTree::fromXml(*xml);

	result.loaded = setupFromValueTree(tree);

	const juce::File source(tree.getProperty("file").toString());

	if (source.existsAsFile()) {
		result.file = source;
		return result;
	}
	
	result.file = juce::File();
	return result;
}

void SetupFile::addRecent(const juce::File& file) {
	recents.addFile(file);
	recentSetupFile.replaceWithText(recents.toString());
}

void SetupFile::refreshRecent() {
	recents.removeNonExistentFiles();
}

void SetupFile::fillRecentMenu(juce::PopupMenu& menu, int baseItemId) {
	recents.createPopupMenuItems(menu, baseItemId, false, true);
}
#include "SetupSerializer.h"
#include "Factory.h"

static int migrate(juce::ValueTree& tree, int version) {
 
	// in Setup.h Setup::currentVersion += 1

	// if (version == n) { applicare modifiche da versione n a n+1 ; version = n+1; }
	// if (version == n+1) { applicare modifiche da versione n+1 a n+2 ; version = n+2; }
	// ...

	tree.setProperty("version", version, nullptr);
	return version;
}

juce::ValueTree setupToValueTree(const Setup& setup) {
	juce::ValueTree root("Setup");
	root.setProperty("version", setup.version, nullptr);
	juce::ValueTree features("Features");

	for (const auto& feat : setup.features) {

		juce::ValueTree featureTree("Feature");
		featureTree.setProperty("name", feat.name, nullptr);

		if (feat.settings != nullptr) {
			featureTree.addChild(feat.settings->toValueTree(), -1, nullptr);
		}

		features.addChild(featureTree, -1, nullptr);
	}

	root.addChild(features, -1, nullptr);
	juce::ValueTree functionals("Functionals");

	for (const auto& func : setup.functionals) {

		juce::ValueTree functionalTree("Functional");
		functionalTree.setProperty("name", func, nullptr);
		functionals.addChild(functionalTree, -1, nullptr);
	}

	root.addChild(functionals, -1, nullptr);

	juce::ValueTree csv("Csv");
	csv.setProperty("separator", setup.csv.format.sep, nullptr);
	csv.setProperty("decimalSeparator", setup.csv.format.decimalSep, nullptr);
	csv.setProperty("precision", setup.csv.format.precision, nullptr);
	csv.setProperty("export", exportModeToString(setup.csv.exportMode), nullptr);
	root.addChild(csv, -1, nullptr);

	return root;
}

LoadedSetup setupFromValueTree(const juce::ValueTree& vt) {

	LoadedSetup result;
	
	if (!vt.isValid() || !vt.hasType("Setup")) {
		result.message = "The selected file is not a setup file.";
		result.error = true;
		return result;
	}

	if (!vt.hasProperty("version")) {
		result.message = "The setup has no version number.";
		result.error = true;
		return result;
	}

	const int version = (int) vt.getProperty("version");

	if (version < 1) {
		result.message = "Invalid setup version (" + juce::String(version) + ").";
		result.error = true;
		return result;
	}

	if (version > Setup::currentVersion) {
		result.message = "This program version reads up to version " + juce::String(Setup::currentVersion) + ".";
		result.error = true;
		return result;
	}

	juce::ValueTree tree = vt.createCopy();

	if (migrate(tree, version != Setup::currentVersion)) {
		result.message = "No migration available from this setup version.";
		result.error = true;
		return result;
	}

	// features
	const auto featuresNode = tree.getChildWithName("Features");

	for (int i = 0; i < featuresNode.getNumChildren(); ++i) {

		const auto node = featuresNode.getChild(i);
		const juce::String name = node["name"].toString();

		auto settings = makeSettings(name);

		if (settings == nullptr) {
			result.message = "Feature " + name + " is unknown.";
			result.error = true;
			return result;
		}

		settings->fromValueTree(node.getChildWithName("Settings"));
		result.setup.addFeature(name, std::move(settings));
	}

	// functionals
	const auto functionalsNode = tree.getChildWithName("Functionals");

	for (int i = 0; i < functionalsNode.getNumChildren(); ++i) {

		const juce::String name = functionalsNode.getChild(i)["name"].toString();

		if (!getFunctionals().contains(name)) {
			result.message = "Functional " + name + " is unknown.";
			result.error = true;
			return result;
		}

		result.setup.functionals.push_back(name);
	}

	// csv
	const auto csvNode = tree.getChildWithName("Csv");

	if (csvNode.isValid()) {

		CsvOptions csv;

		const juce::String sep = csvNode.getProperty("separator", csv.format.sep).toString();
		const juce::String dec = csvNode.getProperty("decimalSeparator", csv.format.decimalSep).toString();
		const int precision = (int) csvNode.getProperty("precision", csv.format.precision);

		csv.format.sep = sep;
		csv.format.decimalSep = dec;
		csv.format.precision = precision;
		csv.exportMode = exportModeFromString(csvNode.getProperty("export", exportModeToString(csv.exportMode)));
		result.setup.csv = csv;
	}

	result.setup.version = Setup::currentVersion;
	result.error = false;
	return result;
}

bool saveSetup(const Setup& setup, const juce::File& file)
{
	juce::TemporaryFile temp(file);

	if (!temp.getFile().replaceWithText(setupToValueTree(setup).toXmlString())) {
		return false;
	}

	if (!temp.overwriteTargetFileWithTemporary()) {
		return false;
	}

	return true;
}

LoadedSetup loadSetup(const juce::File& file)
{
	LoadedSetup result;

	if (!file.existsAsFile()) {
		return result;
	}

	const auto xml = juce::XmlDocument::parse(file);

	if (xml == nullptr) {
		return result;
	}

	return setupFromValueTree(juce::ValueTree::fromXml(*xml));
}

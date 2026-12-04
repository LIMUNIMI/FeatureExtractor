#include "ExtractionEngine.h"
#include "TemporalFeatures.h"
#include "SpectralFeatures.h"
#include "CsvAggregateSink.h"
#include "CsvFrameSink.h"
#include "BatchSink.h"
#include "Factory.h"

#define BATCH_BLOCK_SIZE 1024

MyFeatureExtractor::MyFeatureExtractor(AudioDeviceManager& audioDeviceManager) : 
    audioPlayer(formatManager), ThreadWithProgressWindow("Processing files...", true, true), deviceManager(audioDeviceManager) 
{
	csvPath = File::getSpecialLocation(File::userHomeDirectory).getFullPathName();

    audioPlayer.onProcessRequested = [this](std::vector<File> filesToProcess) {
        processFile(filesToProcess);
    };

    audioPlayer.onPlaybackStopped = [this] {

        if (onStateChanged) onStateChanged();
    };

    auto midiOutputs = MidiOutput::getAvailableDevices();
    for (auto output : midiOutputs) midiOutputNames.add(output.name);

    formatManager.registerBasicFormats();

    if (!liveSink.connectOsc(oscIP, oscPort)) {
        AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Connection error", "Error: could not send OSC message.", "OK");
    }
}

void MyFeatureExtractor::buildLiveSink() {

    std::vector<Feature*> activeFeatures;
    for (auto& f : liveFeatures) {

        activeFeatures.push_back(f.get());
    }
    liveSink.prepareToPlay(bufferSize, sr);
    liveSink.setFeatures(activeFeatures);
}

void MyFeatureExtractor::prepareLiveFeatures() {

    liveFeatures.clear();

    if (setup != nullptr) {
        instantiateFeatures(*setup, liveFeatures);
    }

    for (auto& f : liveFeatures) {
        f->prepareToPlay(sr, bufferSize);
    }
    buildLiveSink();
}


void MyFeatureExtractor::prepareToPlay(int samplesPerBlockExpected, double sampleRate) 
{
    sr = sampleRate;
    bufferSize = samplesPerBlockExpected;
    if (!isThreadRunning()) {
        prepareLiveFeatures();
    } 
    audioPlayer.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void MyFeatureExtractor::getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill) {
    if (!liveBool) {
        bufferToFill.clearActiveBufferRegion();
        audioPlayer.getNextAudioBlock(bufferToFill);
    }

    if (bufferToFill.buffer->getNumChannels() > 0 && bufferToFill.numSamples > 0) {
        if (audioPlayer.isPlaying() || liveBool) {
            juce::AudioBuffer<float> proxyBuffer(bufferToFill.buffer->getArrayOfWritePointers(),
                bufferToFill.buffer->getNumChannels(),
                bufferToFill.startSample,
                bufferToFill.numSamples);

            int numValues = 0;
            for (auto& f : liveFeatures) {
                f->processBlock(proxyBuffer);
                for (float val : f->values()) {
                    if (numValues < liveFrame.size()) {
                        liveFrame[numValues++] = val;
                    }
                }
            }

            liveSink.push(liveFrame.data(), numValues, bufferToFill.numSamples);
        }
    }
}

void MyFeatureExtractor::processFile(std::vector<File> filesToProcess) {

    if (onPrepareForBatch) onPrepareForBatch();

    if (filesToProcess.empty() || setup == nullptr) return;

    filesToProcessRun = filesToProcess;

    batchSetup = setup;

    ThreadWithProgressWindow::launchThread();
}

juce::StringArray MyFeatureExtractor::buildSchema(const Setup& setup) const {

    StringArray schema;
    std::vector<std::unique_ptr<Feature>> features;

    if (!instantiateFeatures(setup, features)) {
        return schema;
    }

    for (auto& f : features) {
        schema.addArray(f->outputNames());
    }
    return schema;

}

bool MyFeatureExtractor::processOneFile(const juce::File& file, IResultSink& sink, juce::AudioFormatManager& format,
    const Setup& setup, juce::Thread& thread) {

    std::unique_ptr<AudioFormatReader> reader(format.createReaderFor(file));
    if (reader != nullptr) {

        std::vector<std::unique_ptr<Feature>> features;

        if (!instantiateFeatures(setup, features)) {
            return false;
        }
        
        int numCol = 0;
        for (auto& f : features) {
            f->prepareToPlay(reader->sampleRate, BATCH_BLOCK_SIZE);
            numCol += f->outputNames().size();
        }

        sink.onFileBegin(file.getFileName());
        AudioBuffer<float> buffer(reader->numChannels, BATCH_BLOCK_SIZE);
        int64 startSample = 0;
        std::vector<float> frame(numCol);

        while (startSample < reader->lengthInSamples) {
            if (thread.threadShouldExit()) { 
                return false; 
            }

            reader->read(&buffer, 0, BATCH_BLOCK_SIZE, startSample, true, true);

            int i = 0;
            for (auto& f : features) {
                f->processBlock(buffer);
                for (float val : f->values()) {
                    frame[i++] = val;
                }
            }
            sink.onFrame(frame.data(), numCol);

            startSample += BATCH_BLOCK_SIZE;
        }

        sink.onFileEnd(file.getFileName());
        return true;
    }

    return true;
}

void MyFeatureExtractor::run() {
    auto startTime = Time::getMillisecondCounterHiRes();
    bool processCancelled = false;
    const Setup& batch = *batchSetup;
    const auto mode = batch.csv.exportMode;

    std::unique_ptr<CsvAggregateSink> aggSink;
    std::unique_ptr<CsvFrameSink> frameSink;

    std::vector<std::unique_ptr<Functional>> functionals;
    std::vector<Functional*> functionalPtrs;

    juce::StringArray schema = buildSchema(batch);
    const bool validSetup = !schema.isEmpty() && (instantiateFunctionals(batch, functionals) || mode == Export::Frame);

    for (auto& func : functionals) {
        functionalPtrs.push_back(func.get());
    }

    if (validSetup) {
        if (mode != Export::Frame) {
            aggSink = std::make_unique<CsvAggregateSink>(File(csvPath).getChildFile(csvFileName + ".csv"), functionalPtrs, batch.csv.format);
        }
        if (mode != Export::Aggregate) {
            frameSink = std::make_unique<CsvFrameSink>(File(csvPath).getChildFile(csvFileName + "_frames.csv"), batch.csv.format);
        }
    }

    bool outputFail = (aggSink && aggSink->isNull()) || (frameSink && frameSink->isNull());

    if (!outputFail && validSetup) {

        BatchSink sink;
        sink.add(aggSink.get());
        sink.add(frameSink.get());
        sink.begin(schema);

        int progressCount = 0;

        for (const auto& file : filesToProcessRun) {
           
            if (processOneFile(file, sink, formatManager, batch, *this)) {
                setProgress(progressCount / (double)filesToProcessRun.size());
                progressCount++;
            }
            else {
                processCancelled = true;
                break;
            }
        }

        sink.end();
    }

    auto stopTime = Time::getMillisecondCounterHiRes();
    auto totalTimeSeconds = (stopTime - startTime) / 1000.0f;

    if (!validSetup) {
        MessageManager::callAsync([this] {
            if (onStateChanged) onStateChanged();
            String message;
            message << "Setup is not valid";
            NativeMessageBox::showMessageBoxAsync(AlertWindow::WarningIcon, "Error", message);
            });
    }

    else if (outputFail) {
        MessageManager::callAsync([this] {
            if (onStateChanged) onStateChanged();
            String message;
            message << "Could not create the CSV file";
            NativeMessageBox::showMessageBoxAsync(AlertWindow::WarningIcon, "Error", message);
            });
    }
    else if (processCancelled) {
        MessageManager::callAsync([this] {
            if (onStateChanged) onStateChanged();
            String message;
            message << "Processing cancelled";
            NativeMessageBox::showMessageBoxAsync(AlertWindow::InfoIcon, "Cancelled", message);
            });
    }
    else {
        MessageManager::callAsync([this, totalTimeSeconds, count = filesToProcessRun.size()] {
            if (onStateChanged) onStateChanged();
            String message;
            message << "Batch completed! " << count << " files processed in " << String(totalTimeSeconds, 2) << "s.";
            NativeMessageBox::showMessageBoxAsync(AlertWindow::InfoIcon, "Success", message);
            });
    }
}

void MyFeatureExtractor::releaseResources() {
    audioPlayer.releaseResources();
    if (!isThreadRunning()) {
        for (auto& f : liveFeatures) f->releaseResources();
    }
    
}
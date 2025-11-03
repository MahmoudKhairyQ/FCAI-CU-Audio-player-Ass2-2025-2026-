#pragma once
#include <JuceHeader.h>
#include "PlayerAudio.h"
using namespace juce;
using namespace std;

class PlayerGUI :
    public Component,
    public Button::Listener,
    public Slider::Listener,
    public Timer
{
public:
    PlayerGUI();
    ~PlayerGUI() override;

    void resized() override;
    void paint(juce::Graphics& g) override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
    void getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill);
    void releaseResources();

private:
    PlayerAudio playerAudio;

    // GUI elements
    TextButton loadButton{ "Load File" };
    TextButton startButton{ "Start" };
    TextButton stopButton{ "Stop" };
    TextButton goToStartButton{ "|<<" };
    TextButton EndButton{ ">>|" };
    TextButton prevButton{ "10s <--" };
    TextButton nextButton{ "--> 10s" };
    TextButton loopButton{ "Loop: OFF" };
    TextButton muteButton{ "Mute" };

    Slider volumeSlider;
    Slider speedSlider;
    Slider positionSlider;  // Progress bar for seeking

    // Time display labels
    Label currentTimeLabel;
    Label totalTimeLabel;

    // Waveform display
    AudioFormatManager formatManager;
    AudioThumbnailCache thumbnailCache{ 5 };
    AudioThumbnail audioThumbnail;

    unique_ptr<FileChooser> fileChooser;
    Label titleLabel;
    Label artistLabel;
    Label albumLabel;
    Label durationLabel;
    Label fileNameLabel;

    // Event handlers
    void buttonClicked(Button* button) override;
    void sliderValueChanged(Slider* slider) override;
    void timerCallback() override;

    // Helper methods
    String formatTime(double seconds);
    void updatePositionSlider();
    void drawWaveform(Graphics& g, Rectangle<int> bounds);
    void displayMetadata(const File& file);
    bool isUpdatingPosition = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};

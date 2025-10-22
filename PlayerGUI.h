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
    TextButton prevButton{ "10s <--" };
    TextButton nextButton{ "--> 10s" };
    TextButton loopButton{ "Loop: OFF" };
    TextButton muteButton{ "Mute" };

    Slider volumeSlider;

    unique_ptr<FileChooser> fileChooser;

    bool isLooping = false;

    // Event handlers
    void buttonClicked(Button* button) override;
    void sliderValueChanged(Slider* slider) override;
    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};
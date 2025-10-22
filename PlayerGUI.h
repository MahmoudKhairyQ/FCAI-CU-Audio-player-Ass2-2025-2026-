#pragma once
#include <JuceHeader.h>
#include "PlayerAudio.h"
using namespace juce;
using namespace std;

class PlayerGUI :
    public Component,
    public Button::Listener,
    public Slider::Listener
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
    TextButton restartButton{ "Restart" };
    TextButton stopButton{ "Stop" };
    Slider volumeSlider;
    TextButton prevButton{ "10s <--" };
    TextButton nextButton{ "--> 10s" };
	TextButton muteButton{ "Mute" };

    unique_ptr<FileChooser> fileChooser;

    // Event handlers
    void buttonClicked(Button* button) override;
    void sliderValueChanged(Slider* slider) override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};


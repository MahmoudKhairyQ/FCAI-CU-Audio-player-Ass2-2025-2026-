#pragma once
#include <JuceHeader.h>
#include "PlayerGUI.h"
using namespace juce;
using namespace std;

class MainComponent : public AudioAppComponent
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;
    void resized() override;
    void paint(Graphics& g) override;

private:
    PlayerGUI player1;
    PlayerGUI player2;

    Label deckALabel;
    Label deckBLabel;
    
    Slider crossfaderSlider;
    Label crossfaderLabel;
    
    bool mixingEnabled = true;
    
    void sliderValueChanged(Slider* slider);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};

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
    PlayerGUI player1;  // Deck A
    PlayerGUI player2;  // Deck B
    
    Label deckALabel;
    Label deckBLabel;
    
    bool mixingEnabled = true;  // Both decks play audio
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};

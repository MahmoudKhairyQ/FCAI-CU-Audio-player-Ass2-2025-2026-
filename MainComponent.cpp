#include "MainComponent.h"
using namespace juce;
using namespace std;

MainComponent::MainComponent()
{
    addAndMakeVisible(player1);
    addAndMakeVisible(player2);
    
    // Setup deck labels
    deckALabel.setText("DECK A", dontSendNotification);
    deckALabel.setFont(Font(24.0f, Font::bold));
    deckALabel.setJustificationType(Justification::centred);
    deckALabel.setColour(Label::textColourId, Colours::cyan);
    addAndMakeVisible(deckALabel);
    
    deckBLabel.setText("DECK B", dontSendNotification);
    deckBLabel.setFont(Font(24.0f, Font::bold));
    deckBLabel.setJustificationType(Justification::centred);
    deckBLabel.setColour(Label::textColourId, Colours::orange);
    addAndMakeVisible(deckBLabel);
    
    // Increase window size to accommodate two players vertically
    setSize(950, 800);
    setAudioChannels(0, 2);
}

MainComponent::~MainComponent()
{
    shutdownAudio();
}

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    player1.prepareToPlay(samplesPerBlockExpected, sampleRate);
    player2.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill)
{
    if (!mixingEnabled)
    {
        // Only player2 (last player) audio plays
        player2.getNextAudioBlock(bufferToFill);
    }
    else
    {
        // Mix both players
        // Get player1's audio into a temporary buffer
        AudioBuffer<float> tempBuffer(bufferToFill.buffer->getNumChannels(), 
                                      bufferToFill.numSamples);
        AudioSourceChannelInfo tempInfo(&tempBuffer, 0, bufferToFill.numSamples);
     
        // Get player1 audio
        player1.getNextAudioBlock(tempInfo);
  
        // Get player2 audio directly into output
        player2.getNextAudioBlock(bufferToFill);
        
        // Mix player1 into the output
        for (int channel = 0; channel < bufferToFill.buffer->getNumChannels(); ++channel)
        {
            bufferToFill.buffer->addFrom(channel, 
                                         bufferToFill.startSample, 
                                         tempBuffer, 
                                         channel, 
                                         0, 
                                         bufferToFill.numSamples);
        }
    }
}

void MainComponent::releaseResources()
{
    player1.releaseResources();
    player2.releaseResources();
}

void MainComponent::paint(Graphics& g)
{
    g.fillAll(Colours::black);
    
    // Draw separator line between decks
    int midY = getHeight() / 2;
    g.setColour(Colours::white);
    g.drawLine(0.0f, (float)midY, (float)getWidth(), (float)midY, 3.0f);
}

void MainComponent::resized()
{
    // Split window into two equal vertical sections
    int playerHeight = getHeight() / 2;
    
    // Deck A (top)
    deckALabel.setBounds(0, 0, getWidth(), 30);
    player1.setBounds(0, 30, getWidth(), playerHeight - 30);
    
    // Deck B (bottom)
    int midY = getHeight() / 2;
    deckBLabel.setBounds(0, midY, getWidth(), 30);
    player2.setBounds(0, midY + 30, getWidth(), playerHeight - 30);
}

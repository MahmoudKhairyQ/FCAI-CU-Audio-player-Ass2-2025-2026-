#include "MainComponent.h"
using namespace juce;
using namespace std;

MainComponent::MainComponent()
{
    addAndMakeVisible(player1);
    addAndMakeVisible(player2);
    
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
    
    crossfaderSlider.setRange(-1.0, 1.0, 0.01);
    crossfaderSlider.setValue(0.0);
    crossfaderSlider.setSliderStyle(Slider::LinearHorizontal);
    crossfaderSlider.setTextBoxStyle(Slider::TextBoxBelow, false, 60, 20);
    crossfaderSlider.addListener(this);
    addAndMakeVisible(crossfaderSlider);
    
    crossfaderLabel.setText("Crossfader", dontSendNotification);
    crossfaderLabel.setFont(Font(16.0f, Font::bold));
    crossfaderLabel.setJustificationType(Justification::centred);
    crossfaderLabel.setColour(Label::textColourId, Colours::white);
    addAndMakeVisible(crossfaderLabel);
    
    setSize(950, 850);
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
        player2.getNextAudioBlock(bufferToFill);
    }
    else
    {
        AudioBuffer<float> tempBuffer1(bufferToFill.buffer->getNumChannels(), bufferToFill.numSamples);
        AudioSourceChannelInfo tempInfo1(&tempBuffer1, 0, bufferToFill.numSamples);
        
        AudioBuffer<float> tempBuffer2(bufferToFill.buffer->getNumChannels(), bufferToFill.numSamples);
        AudioSourceChannelInfo tempInfo2(&tempBuffer2, 0, bufferToFill.numSamples);
        
        player1.getNextAudioBlock(tempInfo1);
        player2.getNextAudioBlock(tempInfo2);
        
        float crossfaderValue = (float)crossfaderSlider.getValue();
        float gainA = 1.0f;
        float gainB = 1.0f;
        
        if (crossfaderValue < 0.0f)
        {
            gainA = 1.0f + crossfaderValue;
            gainB = 1.0f;
        }
        else
        {
            gainA = 1.0f;
            gainB = 1.0f - crossfaderValue;
        }
        
        for (int channel = 0; channel < bufferToFill.buffer->getNumChannels(); ++channel)
        {
            bufferToFill.buffer->copyFrom(channel, bufferToFill.startSample, tempBuffer1, channel, 0, bufferToFill.numSamples);
            bufferToFill.buffer->addFrom(channel, bufferToFill.startSample, tempBuffer2, channel, 0, bufferToFill.numSamples);
            
            for (int sample = 0; sample < bufferToFill.numSamples; ++sample)
            {
                float sampleA = tempBuffer1.getSample(channel, sample) * gainA;
                float sampleB = tempBuffer2.getSample(channel, sample) * gainB;
                bufferToFill.buffer->setSample(channel, bufferToFill.startSample + sample, sampleA + sampleB);
            }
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
    
    int midY = getHeight() / 2;
    g.setColour(Colours::white);
    g.drawLine(0.0f, (float)midY, (float)getWidth(), (float)midY, 3.0f);
}

void MainComponent::resized()
{
    int playerHeight = getHeight() / 2;
    
    int crossfaderHeight = 80;
    int deckLabelHeight = 30;
    int actualPlayerHeight = playerHeight - deckLabelHeight - crossfaderHeight / 2;
    
    deckALabel.setBounds(0, 0, getWidth(), deckLabelHeight);
    player1.setBounds(0, deckLabelHeight, getWidth(), actualPlayerHeight);
    
    crossfaderLabel.setBounds(0, playerHeight - crossfaderHeight / 2, getWidth(), 20);
    crossfaderSlider.setBounds(50, playerHeight - crossfaderHeight / 2 + 20, getWidth() - 100, 40);
    
    int midY = getHeight() / 2;
    deckBLabel.setBounds(0, midY, getWidth(), deckLabelHeight);
    player2.setBounds(0, midY + deckLabelHeight, getWidth(), actualPlayerHeight);
}

void MainComponent::sliderValueChanged(Slider* slider)
{
    if (slider == &crossfaderSlider)
    {
        repaint();
    }
}

#include "PlayerGUI.h"
using namespace juce;
using namespace std;

PlayerGUI::PlayerGUI()
{
    // Add buttons
    for (auto* btn : { &loadButton, &startButton, &stopButton, &prevButton, &nextButton, &loopButton, &muteButton, &goToStartButton, &goToEndButton })
    {
        btn->addListener(this);
        addAndMakeVisible(btn);
    }

    // Volume slider
    volumeSlider.setRange(0.0, 5.0, 0.01);
    volumeSlider.setValue(1.0);
    volumeSlider.addListener(this);
    addAndMakeVisible(volumeSlider);
}

void PlayerGUI::resized()
{
    int y = 20;
    loadButton.setBounds(20, y, 100, 40);
    startButton.setBounds(140, y, 80, 40);
    stopButton.setBounds(240, y, 80, 40);
    prevButton.setBounds(340, y, 80, 40);
    nextButton.setBounds(440, y, 80, 40);
    muteButton.setBounds(540, y, 80, 40);
    loopButton.setBounds(640, y, 100, 40);
     goToStartButton.setBounds(750, y, 80, 40);    
     goToEndButton.setBounds(850, y, 80, 40);

    volumeSlider.setBounds(20, 100, getWidth() - 40, 30);
}

PlayerGUI::~PlayerGUI() {}

void PlayerGUI::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    playerAudio.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerGUI::getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill)
{
    playerAudio.getNextAudioBlock(bufferToFill);
}

void PlayerGUI::releaseResources()
{
    playerAudio.releaseResources();
}

void PlayerGUI::paint(Graphics& g)
{
    g.fillAll(Colours::darkgrey);
}

void PlayerGUI::buttonClicked(Button* button)
{
    if (button == &loadButton)
    {
        fileChooser = make_unique<FileChooser>(
            "Select an audio file...",
            File{},
            "*.wav;*.mp3;*.aiff;*.flac");

        fileChooser->launchAsync(
            FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
            [this](const FileChooser& fc)
            {
                auto file = fc.getResult();
                if (file.existsAsFile())
                {
                    if (playerAudio.loadFile(file))
                    {
                        // File loaded successfully
                    }
                }
            });
    }

    else if (button == &startButton)
    {
        playerAudio.play();
    }

    else if (button == &stopButton)
    {
        playerAudio.stop();
        playerAudio.setPosition(0.0);
    }

    else if (button == &prevButton)
    {
        double Position = playerAudio.getPosition();
        Position = jmax(0.0, Position - 10.0);
        playerAudio.setPosition(Position);
    }

    else if (button == &nextButton)
    {
        double Position = playerAudio.getPosition();
        double length = playerAudio.getLength();
        Position = jmin(length, Position + 10.0);
        playerAudio.setPosition(Position);
    }
        else if (button == &goToStartButton)
{
    playerAudio.setPosition(0.0);
}
else if (button == &goToEndButton)
{
    double length = playerAudio.getLength();
    playerAudio.setPosition(length);
}

    else if (button == &muteButton)
    {
        playerAudio.toggleMute();

        // Update button label based on mute state
        if (playerAudio.isMutedState())
        {
            muteButton.setButtonText("Unmute");
        }
        else
        {
            muteButton.setButtonText("Mute");
        }
    }

    else if (button == &loopButton)
    {
        if (playerAudio.loop())
        {
            loopButton.setButtonText("Loop : on");
        }
        else 
        {
            loopButton.setButtonText("Loop : off");
        }
    }
}

void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
        playerAudio.setGain((float)slider->getValue());
}


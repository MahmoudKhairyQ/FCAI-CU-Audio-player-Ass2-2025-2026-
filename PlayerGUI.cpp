#include "PlayerGUI.h"
using namespace juce;
using namespace std;


PlayerGUI::PlayerGUI()
{
    // Add buttons
    for (auto* btn : { &loadButton, &restartButton , &stopButton , &prevButton , &nextButton, &muteButton })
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
    restartButton.setBounds(140, y, 80, 40);
    stopButton.setBounds(240, y, 80, 40);

    prevButton.setBounds(340, y, 80, 40);
    nextButton.setBounds(440, y, 80, 40);
    
    // Position mute button below the other buttons to ensure it's visible
    muteButton.setBounds(340, y + 50, 80, 40);

    volumeSlider.setBounds(20, 120, getWidth() - 40, 30);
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
      FileChooser chooser("Select audio files...",
            File{},
  "*.wav;*.mp3");

     fileChooser = make_unique<FileChooser>(
            "Select an audio file...",
  File{},
            "*.wav;*.mp3");

        fileChooser->launchAsync(
            FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
            [this](const FileChooser& fc)
            {
                auto file = fc.getResult();
        if (file.existsAsFile())
           {
playerAudio.loadFile(file);
     }
            });
    }

    if (button == &restartButton)
    {
        playerAudio.play();
    }

    if (button == &stopButton)
    {
        // First stop playback
    playerAudio.stop();
 
        // Then reset position to the start - use a timer to ensure this happens
        // after the stop command has been processed
        Timer::callAfterDelay(100, [this]() {
     playerAudio.setPosition(0.0);
});
    }

    if (button == &prevButton)
    {
        double Position = playerAudio.getPosition();
        Position = jmax(0.0, Position - 10);
        playerAudio.setPosition(Position);
    }

    if (button == &nextButton)
    {
        double Position = playerAudio.getPosition();
        double length = playerAudio.getLength();
        Position = jmin(length, Position + 10);
        playerAudio.setPosition(Position);
  }
  if (button == &muteButton)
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
}


void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
        playerAudio.setGain((float)slider->getValue());
}

#include "PlayerGUI.h"
using namespace juce;
using namespace std;

PlayerGUI::PlayerGUI()
    : audioThumbnail(512, formatManager, thumbnailCache)
{
    formatManager.registerBasicFormats();

    for (auto* btn : { &loadButton, &startButton, &stopButton, &prevButton, &nextButton, &loopButton, &muteButton, &goToStartButton, &EndButton })
    {
        btn->addListener(this);
    addAndMakeVisible(btn);
    }

    volumeSlider.setRange(0.0, 5.0, 0.01);  
    volumeSlider.setValue(1.0);  
  volumeSlider.addListener(this);
    addAndMakeVisible(volumeSlider);
    
    speedSlider.setRange(0.5, 2.0, 0.01);   
  speedSlider.setValue(1.0);  
    speedSlider.setTextValueSuffix("x");
    speedSlider.addListener(this);
    addAndMakeVisible(speedSlider);

    // (progress bar)
    positionSlider.setRange(0.0, 1.0, 0.001);
    positionSlider.setValue(0.0);
    positionSlider.setSliderStyle(Slider::LinearHorizontal);
    positionSlider.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
    positionSlider.addListener(this);
    addAndMakeVisible(positionSlider);

    // time labels
    currentTimeLabel.setText("0:00", dontSendNotification);
    currentTimeLabel.setJustificationType(Justification::centredLeft);
    addAndMakeVisible(currentTimeLabel);

    totalTimeLabel.setText("0:00", dontSendNotification);
    totalTimeLabel.setJustificationType(Justification::centredRight);
    addAndMakeVisible(totalTimeLabel);
    
    titleLabel.setText("Title: No file loaded", dontSendNotification);
    titleLabel.setJustificationType(Justification::centredLeft);
    titleLabel.setColour(Label::textColourId, Colours::white);
    addAndMakeVisible(titleLabel);

    artistLabel.setText("Artist: Unknown", dontSendNotification);
    artistLabel.setJustificationType(Justification::centredLeft);
    artistLabel.setColour(Label::textColourId, Colours::white);
    addAndMakeVisible(artistLabel);

    albumLabel.setText("Album: Unknown", dontSendNotification);
    albumLabel.setJustificationType(Justification::centredLeft);
    albumLabel.setColour(Label::textColourId, Colours::white);
    addAndMakeVisible(albumLabel);

   durationLabel.setText("Duration: 0:00", dontSendNotification);
   durationLabel.setJustificationType(Justification::centredLeft);
   durationLabel.setColour(Label::textColourId, Colours::white);
   addAndMakeVisible(durationLabel);

  fileNameLabel.setText("", dontSendNotification);
  fileNameLabel.setJustificationType(Justification::centredLeft);
  fileNameLabel.setColour(Label::textColourId, Colours::lightgrey);
  addAndMakeVisible(fileNameLabel);

    addToPlaylistButton.addListener(this);
    addAndMakeVisible(addToPlaylistButton);

    prevTrackButton.addListener(this);
    addAndMakeVisible(prevTrackButton);

    nextTrackButton.addListener(this);
    addAndMakeVisible(nextTrackButton);

    playlistBox.setModel(this);
    playlistBox.setRowHeight(25);
    addAndMakeVisible(playlistBox);
    //  timer for updating position (30 fps)
    startTimerHz(30);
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
    EndButton.setBounds(850, y, 80, 40);

    volumeSlider.setBounds(20, 100, getWidth() - 40, 30);
    speedSlider.setBounds(20, 140, getWidth() - 40, 30);

    //  (progress bar) 
    positionSlider.setBounds(20, 220, getWidth() - 40, 30);

    // Time labels
    currentTimeLabel.setBounds(20, 195, 80, 20);
    totalTimeLabel.setBounds(getWidth() - 100, 195, 80, 20);

    // Waveform display area will be drawn in paint()
      
    int metaY = 250;
    int metaHeight = 20;
    int metaWidth = getWidth() - 40;

    titleLabel.setBounds(20, metaY, metaWidth, metaHeight);
    artistLabel.setBounds(20, metaY + 25, metaWidth, metaHeight);
    albumLabel.setBounds(20, metaY + 50, metaWidth, metaHeight);
    durationLabel.setBounds(20, metaY + 75, metaWidth, metaHeight);
    fileNameLabel.setBounds(20, metaY + 100, metaWidth, metaHeight);

    int playlistY = 260;
    addToPlaylistButton.setBounds(20, playlistY, 120, 30);
    prevTrackButton.setBounds(150, playlistY, 80, 30);
    nextTrackButton.setBounds(240, playlistY, 80, 30);

    playlistBox.setBounds(20, playlistY + 40, getWidth() - 40, 150);
}

PlayerGUI::~PlayerGUI()
{
    stopTimer();
}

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
    g.setColour(Colours::white);
    g.setFont(14.0f);
    g.drawText("Volume", 20, 80, 100, 20, Justification::left);
 g.drawText("Speed", 20, 120, 100, 20, Justification::left);
    g.drawText("Progress", 20, 175, 100, 20, Justification::left);
    Rectangle<int> waveformBounds(20, 380, getWidth() - 40, 120);

    //  waveform display
    Rectangle<int> waveformBounds(20, 260, getWidth() - 40, 120);
    drawWaveform(g, waveformBounds);
}

void PlayerGUI::drawWaveform(Graphics& g, Rectangle<int> bounds)
{
    // Draw background
    g.setColour(Colours::black);
  g.fillRect(bounds);

    // Draw border
    g.setColour(Colours::grey);
    g.drawRect(bounds, 1);

    if (audioThumbnail.getTotalLength() > 0.0)
    {
     // Draw waveform
    g.setColour(Colours::lightblue);
        audioThumbnail.drawChannels(g, bounds.reduced(2), 0.0, audioThumbnail.getTotalLength(), 1.0f);

        // Draw position indicator
   double currentPos = playerAudio.getPosition();
   double totalLength = playerAudio.getLength();

     if (totalLength > 0.0)
        {
    float relativePos = (float)(currentPos / totalLength);
            int xPos = bounds.getX() + (int)(relativePos * bounds.getWidth());

        g.setColour(Colours::red);
            g.drawLine((float)xPos, (float)bounds.getY(), (float)xPos, (float)bounds.getBottom(), 2.0f);
        }
    }
    else
    {
        // No audio loaded
        g.setColour(Colours::grey);
        g.drawText("No audio file loaded", bounds, Justification::centred);
    }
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
            playerAudio.loadFile(file);

                    // Load audio thumbnail for waveform display
        audioThumbnail.clear();
     audioThumbnail.setSource(new FileInputSource(file));

            // Update total time label
             double totalLength = playerAudio.getLength();
           totalTimeLabel.setText(formatTime(totalLength), dontSendNotification);
          displayMetadata(file);            
repaint();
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
    else if (button == &EndButton)
    {
      double length = playerAudio.getLength();
        playerAudio.setPosition(length);
    }
    else if (button == &muteButton)
    {
      playerAudio.toggleMute();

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
        else if (button == &addToPlaylistButton)
    {
        fileChooser = make_unique<FileChooser>(
            "Select audio files for playlist...",
            File{},
            "*.wav;*.mp3;*.aiff;*.flac");

        fileChooser->launchAsync(
            FileBrowserComponent::openMode | FileBrowserComponent::canSelectMultipleItems,
            [this](const FileChooser& fc)
            {
                auto results = fc.getResults();
                for (auto file : results)
                {
                    if (file.existsAsFile())
                    {
                        PlaylistItem item;
                        item.file = file;
                        item.title = file.getFileNameWithoutExtension();
                    
                        if (auto* reader = formatManager.createReaderFor(file))
                        {
                            item.artist = reader->metadataValues.getValue("Artist", "Unknown Artist");
                            item.duration = reader->lengthInSamples / reader->sampleRate;
                            delete reader;
                        }
                        else
                        {
                            item.artist = "Unknown Artist";
                            item.duration = 0.0;
                        }

                        playlist.add(item);
                    }
                }
                updatePlaylist();
            });
    }
    else if (button == &prevTrackButton)
    {
        if (playlist.size() > 0)
        {
            currentTrackIndex = (currentTrackIndex - 1 + playlist.size()) % playlist.size();
            loadTrack(currentTrackIndex);
        }
    }
    else if (button == &nextTrackButton)
    {
        if (playlist.size() > 0)
        {
            currentTrackIndex = (currentTrackIndex + 1) % playlist.size();
            loadTrack(currentTrackIndex);
        }
    }
}

void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
    {
        playerAudio.setGain((float)slider->getValue());
    }
    else if (slider == &speedSlider)
    {
      playerAudio.setSpeed(slider->getValue());
    }
    else if (slider == &positionSlider)
    {
        if (!isUpdatingPosition)
        {
            // User is manually seeking
     double totalLength = playerAudio.getLength();
    double newPosition = slider->getValue() * totalLength;
            playerAudio.setPosition(newPosition);
        }
}
}

void PlayerGUI::timerCallback()
{
    updatePositionSlider();
    repaint();  // Repaint to update waveform position indicator
}

void PlayerGUI::updatePositionSlider()
{
    double currentPos = playerAudio.getPosition();
    double totalLength = playerAudio.getLength();

    if (totalLength > 0.0)
    {
        isUpdatingPosition = true;
     positionSlider.setValue(currentPos / totalLength, dontSendNotification);
    isUpdatingPosition = false;

        currentTimeLabel.setText(formatTime(currentPos), dontSendNotification);
    }
}

String PlayerGUI::formatTime(double seconds)
{
    int totalSeconds = (int)seconds;
    int minutes = totalSeconds / 60;
    int secs = totalSeconds % 60;

    return String(minutes) + ":" + String(secs).paddedLeft('0', 2);
}
void PlayerGUI::displayMetadata(const File& file)
{
    String fileName = file.getFileNameWithoutExtension();
    fileNameLabel.setText("File: " + fileName, dontSendNotification);

    if (auto* reader = formatManager.createReaderFor(file))
    {
        bool hasMetadata = reader->metadataValues.size() > 0;

        if (hasMetadata)
        {
            String title = reader->metadataValues.getValue("Title", "");
            String artist = reader->metadataValues.getValue("Artist", "");
            String album = reader->metadataValues.getValue("Album", "");

            titleLabel.setText("Title: " + (title.isNotEmpty() ? title : fileName), dontSendNotification);
            artistLabel.setText("Artist: " + (artist.isNotEmpty() ? artist : "Unknown"), dontSendNotification);
            albumLabel.setText("Album: " + (album.isNotEmpty() ? album : "Unknown"), dontSendNotification);

            fileNameLabel.setVisible(false);
        }
        else
        {
            titleLabel.setText("Title: " + fileName, dontSendNotification);
            artistLabel.setText("Artist: Unknown", dontSendNotification);
            albumLabel.setText("Album: Unknown", dontSendNotification);

            fileNameLabel.setVisible(true);
            fileNameLabel.setText("File: " + fileName, dontSendNotification);
        }

        double duration = reader->lengthInSamples / reader->sampleRate;
        durationLabel.setText("Duration: " + formatTime(duration), dontSendNotification);

        delete reader;
    }
    else
    {
        titleLabel.setText("Title: " + fileName, dontSendNotification);
        artistLabel.setText("Artist: Unknown", dontSendNotification);
        albumLabel.setText("Album: Unknown", dontSendNotification);
        durationLabel.setText("Duration: Unknown", dontSendNotification);
        fileNameLabel.setVisible(true);
    }
}
void PlayerGUI::updatePlaylist()
{
    playlistBox.updateContent();
    repaint();
}

void PlayerGUI::loadTrack(int index)
{
    if (index >= 0 && index < playlist.size())
    {
        auto& item = playlist.getReference(index);
        playerAudio.loadFile(item.file);

        audioThumbnail.clear();
        audioThumbnail.setSource(new FileInputSource(item.file));

        double totalLength = playerAudio.getLength();
        totalTimeLabel.setText(formatTime(totalLength), dontSendNotification);

        currentTrackIndex = index;
        playlistBox.selectRow(index);

        repaint();
    }
}

int PlayerGUI::getNumRows()
{
    return playlist.size();
}

void PlayerGUI::paintListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected)
{
    if (rowNumber >= playlist.size())
        return;

    auto& item = playlist.getReference(rowNumber);

    if (rowIsSelected)
        g.fillAll(Colours::lightblue);
    else
        g.fillAll(rowNumber % 2 == 0 ? Colours::darkgrey : Colours::grey);

    g.setColour(Colours::white);
    g.setFont(14.0f);

    String trackInfo;
    if (item.artist != "Unknown Artist")
        trackInfo = item.title + " - " + item.artist;
    else
        trackInfo = item.title;

    g.drawText(String(rowNumber + 1) + ". " + trackInfo, 10, 0, width - 60, height, Justification::left);
    g.drawText(formatTime(item.duration), width - 50, 0, 40, height, Justification::right);
}

void PlayerGUI::listBoxItemClicked(int row, const MouseEvent& event)
{
    loadTrack(row);
}

void PlayerGUI::listBoxItemDoubleClicked(int row, const MouseEvent& event)
{
    loadTrack(row);
    playerAudio.play();
}

void PlayerGUI::selectedRowsChanged(int lastRowSelected)
{
    
}

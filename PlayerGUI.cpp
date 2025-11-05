#include "PlayerGUI.h"
#include "PlayerAudio.h"
using namespace juce;
using namespace std;

PlayerGUI::PlayerGUI()
    : audioThumbnail(512, formatManager, thumbnailCache)
{
    formatManager.registerBasicFormats();

    playlistModel = make_unique<PlaylistModel>(this);

    for (auto* btn : { &loadButton, &startButton, &pauseButton, &stopButton, &prevButton, &nextButton,
                       &loopButton, &muteButton, &goToStartButton, &EndButton, &setAButton, &setBButton,
                       &ABLoopButton, &addMarkerButton, &deleteMarkerButton, &addToPlaylistButton,
                       &prevTrackButton, &nextTrackButton })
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

    positionSlider.setRange(0.0, 1.0, 0.001);
    positionSlider.setValue(0.0);
    positionSlider.setSliderStyle(Slider::LinearHorizontal);
    positionSlider.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
    positionSlider.addListener(this);
    addAndMakeVisible(positionSlider);

    currentTimeLabel.setText("0:00", dontSendNotification);
    currentTimeLabel.setJustificationType(Justification::centredLeft);
    addAndMakeVisible(currentTimeLabel);

    totalTimeLabel.setText("0:00", dontSendNotification);
    totalTimeLabel.setJustificationType(Justification::centredRight);
    addAndMakeVisible(totalTimeLabel);

    titleLabel.setText("Title: No file loaded", dontSendNotification);
    artistLabel.setText("Artist: Unknown", dontSendNotification);
    albumLabel.setText("Album: Unknown", dontSendNotification);
    durationLabel.setText("Duration: 0:00", dontSendNotification);
    fileNameLabel.setText("", dontSendNotification);

    for (auto* lbl : { &titleLabel, &artistLabel, &albumLabel, &durationLabel, &fileNameLabel })
    {
        lbl->setJustificationType(Justification::centredLeft);
        lbl->setColour(Label::textColourId, Colours::white);
        addAndMakeVisible(lbl);
    }

    markerList.setModel(this);
    markerList.setRowHeight(24);
    addAndMakeVisible(markerList);

    deleteMarkerButton.addListener(this);
    addAndMakeVisible(deleteMarkerButton);

    playlistBox.setModel(playlistModel.get());
    playlistBox.setRowHeight(25);
    addAndMakeVisible(playlistBox);

    startTimerHz(30);
    loadLastSession();
}

PlayerGUI::~PlayerGUI()
{
    stopTimer();
    saveLastSession();
}

void PlayerGUI::resized()
{
    int y = 20;
    loadButton.setBounds(20, y, 100, 40);
    startButton.setBounds(140, y, 80, 40);
    pauseButton.setBounds(240, y, 80, 40);
    stopButton.setBounds(340, y, 80, 40);
    prevButton.setBounds(440, y, 80, 40);
    nextButton.setBounds(540, y, 80, 40);
    muteButton.setBounds(640, y, 80, 40);
    loopButton.setBounds(740, y, 100, 40);
    goToStartButton.setBounds(850, y, 80, 40);
    EndButton.setBounds(940, y, 80, 40);

    volumeSlider.setBounds(20, 100, getWidth() - 200, 30);
    speedSlider.setBounds(20, 140, getWidth() - 200, 30);
    positionSlider.setBounds(20, 220, getWidth() - 200, 30);

    currentTimeLabel.setBounds(20, 195, 80, 20);
    totalTimeLabel.setBounds(getWidth() - 300, 195, 80, 20);

    setAButton.setBounds(120, 180, 80, 40);
    setBButton.setBounds(210, 180, 80, 40);
    ABLoopButton.setBounds(300, 180, 120, 40);
    addMarkerButton.setBounds(430, 180, 120, 40);

    markerList.setBounds(getWidth() - 180, 20, 160, 300);
    deleteMarkerButton.setBounds(getWidth() - 740, 180, 160, 40);

    int metaY = 260;
    int metaHeight = 20;
    int metaWidth = getWidth() - 240;

    titleLabel.setBounds(20, metaY, metaWidth, metaHeight);
    artistLabel.setBounds(20, metaY + 25, metaWidth, metaHeight);
    albumLabel.setBounds(20, metaY + 50, metaWidth, metaHeight);
    durationLabel.setBounds(20, metaY + 75, metaWidth, metaHeight);
    fileNameLabel.setBounds(20, metaY + 100, metaWidth, metaHeight);

    addToPlaylistButton.setBounds(730, 185, 140, 30);
    prevTrackButton.setBounds(880, 163, 100, 30);
    nextTrackButton.setBounds(880, 198, 100, 30);

    playlistBox.setBounds(20, 350, getWidth() - 40, 150);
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
    g.fillAll(Colour::fromRGB(25, 25, 60));
    g.setColour(Colours::white);
    g.setFont(14.0f);
    g.drawText("Volume", 20, 80, 100, 20, Justification::left);
    g.drawText("Speed", 20, 120, 100, 20, Justification::left);
    g.drawText("Progress", 20, 175, 100, 20, Justification::left);

    Rectangle<int> waveformBounds(20, 260, getWidth() - 210, 120);
    drawWaveform(g, waveformBounds);
}

void PlayerGUI::drawWaveform(Graphics& g, Rectangle<int> bounds)
{
    g.setColour(Colours::black);
    g.fillRect(bounds);
    g.setColour(Colours::grey);
    g.drawRect(bounds, 1);

    double totalLength = audioThumbnail.getTotalLength();

    if (totalLength > 0.0)
    {
        g.setColour(Colours::lightblue);
        audioThumbnail.drawChannels(g, bounds.reduced(2), 0.0, totalLength, 1.0f);

        double currentPos = playerAudio.getPosition();

        if (totalLength > 0.0)
        {
            float relativePos = (float)(currentPos / totalLength);
            int xPos = bounds.getX() + (int)(relativePos * bounds.getWidth());
            g.setColour(Colours::red);
            g.drawLine((float)xPos, (float)bounds.getY(), (float)xPos, (float)bounds.getBottom(), 2.0f);
        }

        const auto& markers = playerAudio.getMarkers();
        for (int i = 0; i < (int)markers.size(); ++i)
        {
            double mpos = markers[i].position;
            if (totalLength <= 0.0) continue;
            float relPos = (float)(mpos / totalLength);
            int x = bounds.getX() + (int)(relPos * bounds.getWidth());

            if (markers[i].type == PlayerAudio::PointA)
                g.setColour(Colours::green);
            else if (markers[i].type == PlayerAudio::PointB)
                g.setColour(Colours::red);
            else
                g.setColour(Colours::yellow);

            g.fillEllipse((float)x - 3.0f, (float)bounds.getCentreY() - 3.0f, 6.0f, 6.0f);
            g.setColour(Colours::white);
            g.drawText(String(i + 1), x + 5, bounds.getY() + 5, 20, 20, Justification::centredLeft);
        }
    }
    else
    {
        g.setColour(Colours::grey);
        g.drawText("No audio file loaded", bounds, Justification::centred);
    }
}

int PlayerGUI::getNumRows()
{
    return (int)playerAudio.getMarkers().size();
}

void PlayerGUI::paintListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected)
{
    g.fillAll(rowIsSelected ? Colours::darkgrey : Colours::black);

    const auto& markers = playerAudio.getMarkers();
    if (rowNumber >= 0 && rowNumber < (int)markers.size())
    {
        auto marker = markers[rowNumber];
        String label = (marker.type == PlayerAudio::PointA ? "Point A"
            : marker.type == PlayerAudio::PointB ? "Point B"
            : "Marker " + String(rowNumber + 1));
        g.setColour(Colours::white);
        g.setFont(15.0f);
        g.drawText(label + " (" + formatTime(marker.position) + ")", 8, 0, width - 10, height, Justification::centredLeft);
    }

    g.setColour(Colours::grey);
    g.drawLine(0, (float)height - 1, (float)width, (float)height - 1);
}

void PlayerGUI::selectedRowsChanged(int lastRowSelected)
{
    if (lastRowSelected >= 0 && lastRowSelected < (int)playerAudio.getMarkers().size())
    {
        selectedMarkerIndex = lastRowSelected;

        File curFile = playerAudio.getCurrentFile();
        if (!curFile.existsAsFile()) return;

        double pos = playerAudio.getMarkers()[selectedMarkerIndex].position;
        double len = playerAudio.getLength();
        if (pos >= 0.0 && pos <= len)
        {
            playerAudio.setPosition(pos);
            updatePositionSlider();
            repaint();
        }
    }
    else
    {
        selectedMarkerIndex = -1;
    }
}


void PlayerGUI::listBoxItemClicked(int row, const MouseEvent&)
{
    const auto& markers = playerAudio.getMarkers();
    if (row >= 0 && row < (int)markers.size())
    {
        selectedMarkerIndex = row;

        File curFile = playerAudio.getCurrentFile();
        if (!curFile.existsAsFile()) return;

        double pos = markers[row].position;
        double len = playerAudio.getLength();
        if (pos >= 0.0 && pos <= len)
        {
            playerAudio.setPosition(pos);
            updatePositionSlider();
            markerList.selectRow(row);
            markerList.repaint();
        }
    }
}

void PlayerGUI::listBoxItemDoubleClicked(int row, const MouseEvent&)
{
    const auto& markers = playerAudio.getMarkers();
    if (row >= 0 && row < (int)markers.size())
    {
        File curFile = playerAudio.getCurrentFile();
        if (!curFile.existsAsFile()) return;

        double pos = markers[row].position;
        double len = playerAudio.getLength();
        if (pos >= 0.0 && pos <= len)
        {
            playerAudio.setPosition(pos);
            playerAudio.play();
            isPlaying = true;
            updatePositionSlider();
        }
    }
}

int PlayerGUI::getNumPlaylistRows()
{
    return playlist.size();
}

void PlayerGUI::paintPlaylistListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected)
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

void PlayerGUI::selectedPlaylistRowsChanged(int lastRowSelected)
{
    if (lastRowSelected >= 0 && lastRowSelected < playlist.size())
        loadTrack(lastRowSelected);
}

void PlayerGUI::playlistItemClicked(int row, const MouseEvent&)
{
    if (row >= 0 && row < playlist.size())
        loadTrack(row);
}

void PlayerGUI::playlistItemDoubleClicked(int row, const MouseEvent&)
{
    if (row >= 0 && row < playlist.size())
    {
        loadTrack(row);
        playerAudio.play();
        isPlaying = true;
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
                auto f = fc.getResult();
                if (!f.existsAsFile()) return;
                if (!playerAudio.loadFile(f)) return;

                audioThumbnail.clear();
                audioThumbnail.setSource(new FileInputSource(f));

                double totalLength = playerAudio.getLength();
                totalTimeLabel.setText(formatTime(totalLength), dontSendNotification);

                displayMetadata(f);

                while (!playerAudio.getMarkers().empty())
                    playerAudio.deleteMarker(0);

                markerList.updateContent();
                markerList.repaint();
                repaint();
            }
        );
    }
    else if (button == &startButton)
    {
        playerAudio.play();
        isPlaying = true;
    }
    else if (button == &pauseButton)
    {
        playerAudio.stop();
        isPlaying = false;
    }
    else if (button == &stopButton)
    {
        playerAudio.stop();
        playerAudio.setPosition(0.0);
        isPlaying = false;
        updatePositionSlider();
    }
    else if (button == &prevButton)
    {
        double Position = playerAudio.getPosition();
        Position = jmax(0.0, Position - 10.0);
        playerAudio.setPosition(Position);
        updatePositionSlider();
    }
    else if (button == &nextButton)
    {
        double Position = playerAudio.getPosition();
        double length = playerAudio.getLength();
        Position = jmin(length, Position + 10.0);
        playerAudio.setPosition(Position);
        updatePositionSlider();
    }
    else if (button == &goToStartButton)
    {
        playerAudio.setPosition(0.0);
        updatePositionSlider();
    }
    else if (button == &EndButton)
    {
        double length = playerAudio.getLength();
        playerAudio.setPosition(length);
        updatePositionSlider();
    }
    else if (button == &muteButton)
    {
        playerAudio.toggleMute();
        muteButton.setButtonText(playerAudio.isMutedState() ? "Unmute" : "Mute");
    }
    else if (button == &loopButton)
    {
        if (playerAudio.loop())
            loopButton.setButtonText("Loop : on");
        else
            loopButton.setButtonText("Loop : off");
    }
    else if (button == &setAButton)
    {
        playerAudio.setPointA(playerAudio.getPosition());
        markerList.updateContent();
        markerList.repaint();
    }
    else if (button == &setBButton)
    {
        playerAudio.setPointB(playerAudio.getPosition());
        markerList.updateContent();
        markerList.repaint();
    }
    else if (button == &ABLoopButton)
    {
        playerAudio.toggleABLoop();
        ABLoopButton.setButtonText(playerAudio.isABLooping() ? "A-B Loop: ON" : "A-B Loop: OFF");
    }
    else if (button == &addMarkerButton)
    {
        double currentPos = playerAudio.getPosition();
        playerAudio.addMarker(currentPos);
        markerList.updateContent();
        markerList.repaint();
        repaint();
    }
    else if (button == &deleteMarkerButton)
    {
        if (selectedMarkerIndex >= 0 && selectedMarkerIndex < (int)playerAudio.getMarkers().size())
        {
            playerAudio.deleteMarker(selectedMarkerIndex);

            selectedMarkerIndex = -1;
            markerList.deselectAllRows();
            markerList.updateContent();
            markerList.repaint();

            updatePositionSlider();
            repaint();
        }
        else
        {
            DBG("No marker selected to delete");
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
                for (auto f : results)
                {
                    if (!f.existsAsFile()) continue;

                    PlaylistItem item;
                    item.file = f;
                    item.title = f.getFileNameWithoutExtension();

                    if (auto* reader = formatManager.createReaderFor(f))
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
                updatePlaylist();
                saveLastSession();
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

void PlayerGUI::sliderValueChanged(Slider* slider)
{
    if (slider == &volumeSlider)
    {
        playerAudio.setGain((float)slider->getValue());
    }
    else if (slider == &speedSlider)
    {
        playerAudio.setSpeed(slider->getValue());
    }
    else if (slider == &positionSlider && !isUpdatingPosition)
    {
        double total = playerAudio.getLength();
        double newPos = slider->getValue() * total;
        playerAudio.setPosition(newPos);
        updatePositionSlider();
    }
}

void PlayerGUI::timerCallback()
{
    playerAudio.checkABLoop();
    updatePositionSlider();
    repaint();
}

void PlayerGUI::updatePositionSlider()
{
    double current = playerAudio.getPosition();
    double total = playerAudio.getLength();

    if (total > 0.0)
    {
        isUpdatingPosition = true;
        positionSlider.setValue(current / total, dontSendNotification);
        isUpdatingPosition = false;
        currentTimeLabel.setText(formatTime(current), dontSendNotification);
    }
    else
    {
        currentTimeLabel.setText("0:00", dontSendNotification);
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
    if (index < 0 || index >= playlist.size()) return;

    File fileToLoad = playlist.getReference(index).file;
    if (fileToLoad == playerAudio.getCurrentFile())
    {
        currentTrackIndex = index;
        playlistBox.selectRow(index);
        return;
    }

    if (!playerAudio.loadFile(fileToLoad)) return;

    audioThumbnail.clear();
    audioThumbnail.setSource(new FileInputSource(fileToLoad));

    double totalLength = playerAudio.getLength();
    totalTimeLabel.setText(formatTime(totalLength), dontSendNotification);

    currentTrackIndex = index;
    playlistBox.selectRow(index);

    displayMetadata(fileToLoad);
    repaint();
    saveLastSession();
}

File PlayerGUI::getSessionFile() const
{
    File appFolder = File::getSpecialLocation(File::userApplicationDataDirectory).getChildFile("Ass2-AudioPlayer");
    appFolder.createDirectory();
    return appFolder.getChildFile("lastsession.json");
}

void PlayerGUI::saveLastSession()
{
    File sessionFile = getSessionFile();

    auto* obj = new DynamicObject();

    File currentFile = playerAudio.getCurrentFile();
    obj->setProperty("path", currentFile.getFullPathName());
    obj->setProperty("position", playerAudio.getPosition());

    Array<var> playlistArray;
    for (auto& item : playlist)
    {
        auto* itemObj = new DynamicObject();
        itemObj->setProperty("path", item.file.getFullPathName());
        itemObj->setProperty("title", item.title);
        itemObj->setProperty("artist", item.artist);
        itemObj->setProperty("duration", item.duration);
        playlistArray.add(var(itemObj));
    }
    obj->setProperty("playlist", var(playlistArray));
    obj->setProperty("currentTrack", currentTrackIndex);

    var v(obj);
    String json = JSON::toString(v);

    sessionFile.replaceWithText(json);
}

void PlayerGUI::loadLastSession()
{
    File sessionFile = getSessionFile();
    if (!sessionFile.existsAsFile())
        return;

    String json = sessionFile.loadFileAsString();
    var parsed = JSON::parse(json);

    if (!parsed.isObject())
        return;

    var playlistVar = parsed.getProperty("playlist", var());
    if (playlistVar.isArray())
    {
        playlist.clear();
        auto* arr = playlistVar.getArray();
        for (auto& itemVar : *arr)
        {
            if (itemVar.isObject())
            {
                PlaylistItem item;
                String path = itemVar["path"].toString();
                item.file = File(path);
                item.title = itemVar["title"].toString();
                item.artist = itemVar["artist"].toString();
                item.duration = (double)itemVar["duration"];
                if (item.file.existsAsFile()) playlist.add(item);
            }
        }
        updatePlaylist();
    }

    var currentTrackVar = parsed.getProperty("currentTrack", var());
    if (currentTrackVar.isDouble() || currentTrackVar.isInt())
    {
        int idx = (int)currentTrackVar;
        if (idx >= 0 && idx < playlist.size())
            loadTrack(idx);
    }

    var pathVar = parsed.getProperty("path", var());
    var posVar = parsed.getProperty("position", var());
    if (!pathVar.isString()) return;

    String path = pathVar.toString();
    File file(path);
    if (!file.existsAsFile()) return;
    if (!playerAudio.loadFile(file)) return;

    audioThumbnail.clear();
    audioThumbnail.setSource(new FileInputSource(file));

    double totalLength = playerAudio.getLength();
    totalTimeLabel.setText(formatTime(totalLength), dontSendNotification);

    displayMetadata(file);

    double position = 0.0;
    if (posVar.isDouble() || posVar.isInt()) position = (double)posVar;
    position = jlimit(0.0, playerAudio.getLength(), position);
    playerAudio.setPosition(position);
    updatePositionSlider();
    repaint();
}

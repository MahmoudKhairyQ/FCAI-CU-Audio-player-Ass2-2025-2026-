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
    public ListBoxModel
{
public:
    PlayerGUI();
    ~PlayerGUI() override;

    void resized() override;
    void paint(juce::Graphics& g) override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
    void getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill);
    void releaseResources();
     int getNumRows() override;
    void paintListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected) override;
    void listBoxItemClicked(int row, const MouseEvent& event) override;
    void listBoxItemDoubleClicked(int row, const MouseEvent& event) override;
    void selectedRowsChanged(int lastRowSelected) override;

private:
    PlayerAudio playerAudio;

    // GUI elements
    TextButton loadButton{ "Load File" };
    TextButton startButton{ "Start" };
    TextButton stopButton{ "Stop" };
    TextButton goToStartButton{ "|<<" };
    TextButton EndButton{ ">>|" };
    TextButton prevButton{ "10s <--" };
    TextButton nextButton{ "--> 10s" };
    TextButton loopButton{ "Loop: OFF" };
    TextButton muteButton{ "Mute" };

    Slider volumeSlider;
    Slider speedSlider;
    Slider positionSlider;  // Progress bar for seeking

    // Time display labels
    Label currentTimeLabel;
    Label totalTimeLabel;

    // Waveform display
    AudioFormatManager formatManager;
    AudioThumbnailCache thumbnailCache{ 5 };
    AudioThumbnail audioThumbnail;

    unique_ptr<FileChooser> fileChooser;
    Label titleLabel;
    Label artistLabel;
    Label albumLabel;
    Label durationLabel;
    Label fileNameLabel;

    TextButton addToPlaylistButton{ "Add to Playlist" };
    TextButton prevTrackButton{ "Prev Track" };
    TextButton nextTrackButton{ "Next Track" };
    ListBox playlistBox;

   struct PlaylistItem
{
    File file;
    String title;
    String artist;
    double duration;
};

Array<PlaylistItem> playlist;
int currentTrackIndex = -1;

void updatePlaylist();
void loadTrack(int index);

    // Event handlers
    void buttonClicked(Button* button) override;
    void sliderValueChanged(Slider* slider) override;
    void timerCallback() override;

    // Helper methods
    String formatTime(double seconds);
    void updatePositionSlider();
    void drawWaveform(Graphics& g, Rectangle<int> bounds);
    void displayMetadata(const File& file);
    bool isUpdatingPosition = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};

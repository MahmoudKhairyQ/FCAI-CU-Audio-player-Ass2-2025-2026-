#pragma once
#include <JuceHeader.h>
#include "PlayerAudio.h"
using namespace juce;
using namespace std;

class PlayerGUI :
    public Component,
    public Button::Listener,
    public Slider::Listener,
    public Timer,
    public ListBoxModel
{
public:
    PlayerGUI();
    ~PlayerGUI() override;

    void resized() override;
    void paint(Graphics& g) override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
    void getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill);
    void releaseResources();

    // Marker list handling
    int getNumRows() override;
    void paintListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected) override;
    void selectedRowsChanged(int lastRowSelected) override;

    // Playlist functions
    int getNumPlaylistRows();
    void paintPlaylistListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected);
    void selectedPlaylistRowsChanged(int lastRowSelected);
    void listBoxItemClicked(int row, const MouseEvent& event) override;
    void listBoxItemDoubleClicked(int row, const MouseEvent& event) override;

private:
    // ===== Audio logic =====
    PlayerAudio playerAudio;
    AudioFormatManager formatManager;
    AudioThumbnailCache thumbnailCache{ 5 };
    AudioThumbnail audioThumbnail;

    unique_ptr<FileChooser> fileChooser;

    // ===== GUI elements =====
    TextButton loadButton{ "Load File" };
    TextButton startButton{ "Play" };
    TextButton pauseButton{ "Pause" };
    TextButton stopButton{ "Stop" };
    TextButton goToStartButton{ "|<<" };
    TextButton EndButton{ ">>|" };
    TextButton prevButton{ "10s <--" };
    TextButton nextButton{ "--> 10s" };
    TextButton loopButton{ "Loop: OFF" };
    TextButton muteButton{ "Mute" };
    TextButton setAButton{ "Set A" };
    TextButton setBButton{ "Set B" };
    TextButton ABLoopButton{ "A-B Loop: OFF" };
    TextButton addMarkerButton{ "Add Marker" };
    TextButton deleteMarkerButton{ "Delete Marker" };
    TextButton addToPlaylistButton{ "Add to Playlist" };
    TextButton prevTrackButton{ "Prev Track" };
    TextButton nextTrackButton{ "Next Track" };

    Slider volumeSlider;
    Slider speedSlider;
    Slider positionSlider;

    Label currentTimeLabel;
    Label totalTimeLabel;

    // Metadata labels
    Label titleLabel;
    Label artistLabel;
    Label albumLabel;
    Label durationLabel;
    Label fileNameLabel;

    // ===== Lists =====
    ListBox playlistBox;
    ListBox markerList;

    // ===== Data structures =====
    struct PlaylistItem 
    {
        File file{};
        String title{};
        String artist{};
        double duration{0.0};
    };

    Array<PlaylistItem> playlist;
    int currentTrackIndex = -1;
    int selectedMarkerIndex = -1;

    // ===== Methods =====
    void buttonClicked(Button* button) override;
    void sliderValueChanged(Slider* slider) override;
    void timerCallback() override;

    // Helpers
    void drawWaveform(Graphics& g, Rectangle<int> bounds);
    void updatePositionSlider();
    String formatTime(double seconds);
    void displayMetadata(const File& file);
    void updatePlaylist();
    void loadTrack(int index);

    bool isUpdatingPosition = false;
    bool isPlaying = false;

    void saveLastSession();
    void loadLastSession();
    File getSessionFile() const;
    int sessionSaveCounter = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};

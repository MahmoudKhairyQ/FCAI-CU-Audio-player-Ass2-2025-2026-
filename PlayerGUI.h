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

    int getNumRows() override;
    void paintListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected) override;
    void selectedRowsChanged(int lastRowSelected) override;
    void listBoxItemClicked(int row, const MouseEvent& event) override;
    void listBoxItemDoubleClicked(int row, const MouseEvent& event) override;

    int getNumPlaylistRows();
    void paintPlaylistListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected);
    void selectedPlaylistRowsChanged(int lastRowSelected);
    void playlistItemClicked(int row, const MouseEvent& event);
    void playlistItemDoubleClicked(int row, const MouseEvent& event);

private:
    PlayerAudio playerAudio;
    AudioFormatManager formatManager;
    AudioThumbnailCache thumbnailCache{ 5 };
    AudioThumbnail audioThumbnail;

    unique_ptr<FileChooser> fileChooser;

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

    Label titleLabel;
    Label artistLabel;
    Label albumLabel;
    Label durationLabel;
    Label fileNameLabel;

    ListBox playlistBox;
    ListBox markerList;

    struct PlaylistItem
    {
        File file{};
        String title{};
        String artist{};
        double duration{ 0.0 };
    };

    Array<PlaylistItem> playlist;
    int currentTrackIndex = -1;
    int selectedMarkerIndex = -1;

    struct PlaylistModel : public ListBoxModel
    {
        PlaylistModel(PlayerGUI* owner) : owner(owner) {}
        PlayerGUI* owner = nullptr;

        int getNumRows() override { return owner ? owner->getNumPlaylistRows() : 0; }
        void paintListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected) override
        {
            if (owner) owner->paintPlaylistListBoxItem(rowNumber, g, width, height, rowIsSelected);
        }

        void selectedRowsChanged(int lastRowSelected) override
        {
            if (owner) owner->selectedPlaylistRowsChanged(lastRowSelected);
        }

        void listBoxItemClicked(int row, const MouseEvent& event) override
        {
            if (owner) owner->playlistItemClicked(row, event);
        }

        void listBoxItemDoubleClicked(int row, const MouseEvent& event) override
        {
            if (owner) owner->playlistItemDoubleClicked(row, event);
        }
    };

    unique_ptr<PlaylistModel> playlistModel;

    void buttonClicked(Button* button) override;
    void sliderValueChanged(Slider* slider) override;
    void timerCallback() override;

    void drawWaveform(Graphics& g, Rectangle<int> bounds);
    void updatePositionSlider();
    String formatTime(double seconds);
    void displayMetadata(const File& file);
    void updatePlaylist();
    void loadTrack(int index);

    void saveLastSession();
    void loadLastSession();
    File getSessionFile() const;

    bool isUpdatingPosition = false;
    bool isPlaying = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};

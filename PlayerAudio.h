#pragma once
#include <JuceHeader.h>
#include <vector>
using namespace juce;
using namespace std;

class PlayerAudio
{
public:
    enum MarkerType { Normal, PointA, PointB };
    struct Marker
    {
        double position;
        MarkerType type;
    };

public:
    PlayerAudio();
    ~PlayerAudio();

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
    void getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill);
    void releaseResources();

    bool loadFile(const File& file);
    void play();
    void stop();
    void setGain(float gain);
    void setPosition(double pos);
    double getPosition() const;
    double getLength() const;
    bool loop();
    void toggleMute();
    bool isMutedState() const;
    void setSpeed(double speed);
    void setPointA(double pos);
    void setPointB(double pos);
    void toggleABLoop();
    bool isABLooping() const;
    void checkABLoop();
    void addMarker(double pos, MarkerType type = Normal);
    void deleteMarker(int index);
    const vector<Marker>& getMarkers() const;
    juce::File getCurrentFile() const;


private:
    AudioFormatManager formatManager;
    unique_ptr<AudioFormatReaderSource> readerSource;
    AudioTransportSource transportSource;
    unique_ptr<ResamplingAudioSource> resamplingSource;
    bool isMuted = false;
    float previousGain = 1.0f;
    bool looping = false;
    double pointA = 0.0;
    double pointB = 0.0;
    bool ABLoopEnabled = false;

    vector<Marker> markers;
    juce::File currentFile;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)
};

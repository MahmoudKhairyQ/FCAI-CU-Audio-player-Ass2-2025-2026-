#pragma once
#include <JuceHeader.h>
using namespace juce;
using namespace std;

class PlayerAudio
{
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

private:
    AudioFormatManager formatManager;
    unique_ptr<AudioFormatReaderSource> readerSource;
    AudioTransportSource transportSource;
    unique_ptr<ResamplingAudioSource> resamplingSource; 
    bool isMuted = false;
    float previousGain = 1.0f;
    bool looping = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)
};

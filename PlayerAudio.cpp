#include "PlayerAudio.h"
using namespace juce;
using namespace std;

PlayerAudio::PlayerAudio()
{
    formatManager.registerBasicFormats();
  resamplingSource = make_unique<ResamplingAudioSource>(&transportSource, false, 2);
}

PlayerAudio::~PlayerAudio()
{
    transportSource.setSource(nullptr);
}

void PlayerAudio::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
  transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    resamplingSource->prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerAudio::getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill)
{
    resamplingSource->getNextAudioBlock(bufferToFill);
}

void PlayerAudio::releaseResources()
{
    transportSource.releaseResources();
    resamplingSource->releaseResources();
}

bool PlayerAudio::loadFile(const File& file)
{
    if (file.existsAsFile())
    {
        if (auto* reader = formatManager.createReaderFor(file))
      {
        transportSource.stop();
            transportSource.setSource(nullptr);
       readerSource.reset();

            readerSource = make_unique<AudioFormatReaderSource>(reader, true);
     readerSource->setLooping(looping);

            transportSource.setSource(readerSource.get(), 0, nullptr, reader->sampleRate);
            transportSource.start();
  }
    }
    return true;
}

void PlayerAudio::play()
{
    transportSource.start();
}

void PlayerAudio::stop()
{
    transportSource.stop();
}

void PlayerAudio::setGain(float gain)
{
    transportSource.setGain(gain);
}

void PlayerAudio::setPosition(double pos)
{
    transportSource.setPosition(pos);
}

double PlayerAudio::getPosition() const
{
    return transportSource.getCurrentPosition();
}

double PlayerAudio::getLength() const
{
    return transportSource.getLengthInSeconds();
}

bool PlayerAudio::loop()
{
    looping = !looping;
    if (readerSource != nullptr)
    {
        readerSource->setLooping(looping);
    }
    return looping;
}

void PlayerAudio::toggleMute()
{
 if (isMuted)
    {
        setGain(previousGain);
    isMuted = false;
    }
    else
    {
        previousGain = transportSource.getGain();
        setGain(0.0f);
        isMuted = true;
    }
}

bool PlayerAudio::isMutedState() const
{
    return isMuted;
}

void PlayerAudio::setSpeed(double speed)
{
    if (resamplingSource != nullptr)
    {
        resamplingSource->setResamplingRatio(speed);
    }
}

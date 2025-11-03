#include <JuceHeader.h>
#include "MainComponent.h"
using namespace juce;
using namespace std;


class SimpleAudioPlayer : public JUCEApplication
{
public:
    const String getApplicationName() override { return "Simple Audio Player"; }
    const String getApplicationVersion() override { return "1.0"; }

    void initialise(const String&) override
    {
        mainWindow = make_unique<MainWindow>(getApplicationName());
    }

    void shutdown() override
    {
        mainWindow = nullptr;
    }

private:
    class MainWindow : public DocumentWindow
    {
    public:
        MainWindow(String name)
            : DocumentWindow(name,
      Colours::lightgrey,
    DocumentWindow::allButtons)
    {
    setUsingNativeTitleBar(true);
     setContentOwned(new MainComponent(), true);
            centreWithSize(1400, 850);
      setVisible(true);
        }

        void closeButtonPressed() override
    {
     JUCEApplication::getInstance()->systemRequestedQuit();
        }
    };

    unique_ptr<MainWindow> mainWindow;
};

START_JUCE_APPLICATION(SimpleAudioPlayer)

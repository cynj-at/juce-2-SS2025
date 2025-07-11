#pragma once

#include <JuceHeader.h>
#include <BinaryData.h>

class FilmSlider : public juce::Slider
{
public:

    FilmSlider() : juce::Slider(juce::Slider::LinearHorizontal, juce::Slider::TextBoxBelow)
    {
        filmstrip = juce::ImageFileFormat::loadFrom(BinaryData::final70_png, BinaryData::final70_pngSize); 
    }
    void paint (juce::Graphics& g) override
    {

        // 1. slider value bekommen (normalized von 0 bis 1)
        auto normValue = (float) (getValue() - getMinimum()) / (getMaximum() - getMinimum());
        // 2. Bild index bestimmen 0 = min, 127 ? = max 
        int totalFrames = 128;
        int frameIndex = juce::jlimit(0, totalFrames - 1, (int)(normValue * (totalFrames - 1)));
        // 3. clipped image zeichnen // filmstrip.getClippedImage 
        int frameWidth = filmstrip.getWidth();
        int frameHeight = filmstrip.getHeight() / totalFrames;

        // Clipped-Image extrahieren
        juce::Image clipped = filmstrip.getClippedImage(juce::Rectangle<int>(
            0,
            frameIndex * frameHeight,
            frameWidth,
            frameHeight
        ));
        //Image clippedImage = ...;
        g.drawImage(clipped,
            getLocalBounds().toFloat(),
            juce::RectanglePlacement::stretchToFit);
    }
private:
    juce::Image filmstrip;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FilmSlider);
};
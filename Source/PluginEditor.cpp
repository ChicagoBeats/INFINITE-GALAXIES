// INFINITE GALAXIES by Hazel Bandz - plugin editor. See PluginEditor.h for the
// processor API, APVTS parameter IDs and favorite-key format.

#include "PluginEditor.h"

#include <cmath>
#include <initializer_list>

namespace
{
    juce::Font makeFont (float height, bool bold = false)
    {
        auto options = juce::FontOptions{}.withHeight (height);
        if (bold)
            options = options.withStyle ("Bold");
        return juce::Font (options);
    }

    const juce::Colour galaxyBlack  { 0xff02040f };
    const juce::Colour galaxyBlue   { 0xff071a3a };
    const juce::Colour panelColour  { 0xcc050d24 };
    const juce::Colour chrome       { 0xffd7e6f5 };
    const juce::Colour chromeDim    { 0xff8fa8c4 };
    const juce::Colour glowBlue     { 0xff2e8bff };
    const juce::Colour glowRed      { 0xffff2e4d };
    const juce::Colour textColour   { 0xffeaf3ff };

    juce::String heart (bool filled)
    {
        return juce::String::fromUTF8 (filled ? "\xe2\x99\xa5" : "\xe2\x99\xa1"); // ♥ / ♡
    }

    // The 64 FX synth characters, in selector order.
    const char* const fxSynthNames[] =
    {
        "Roland D-50", "Roland FA-08", "Roland Fantom", "Roland Fantom EX",
        "Roland Fantom G", "Roland Fantom X", "Roland GAIA 2", "Roland GAIA SH-01",
        "Roland Integra-7", "Roland JD-800", "Roland JD-990", "Roland JD-XA",
        "Roland JP-8000", "Roland JP-8080", "Roland JV-2080", "Roland JX-8P",
        "Roland Juno-106", "Roland Juno-6", "Roland Juno-60", "Roland Juno-Di",
        "Roland Juno-X", "Roland Jupiter-8", "Roland Jupiter-80", "Roland Jupiter-X",
        "Roland Jupiter-Xm", "Roland SH-101", "Roland SH-2", "Roland SH-4d",
        "Roland System-1", "Roland System-100", "Roland System-700", "Roland System-8",
        "Roland TR-303", "Roland TR-606", "Roland TR-707", "Roland TR-727",
        "Roland TR-808", "Roland TR-909", "Roland V-Synth GT", "Roland V-Synth XT",
        "Roland VR-09", "Roland XP-80", "Roland XV-5080", "Roland ZEN-Core",
        "Yamaha AN1x", "Yamaha CS-80", "Yamaha DX7", "Yamaha DX7II",
        "Yamaha EX5", "Yamaha FS1R", "Yamaha MODX", "Yamaha Montage M",
        "Yamaha Motif ES8", "Yamaha Motif XF", "Yamaha Motif XS", "Yamaha SY77",
        "Yamaha SY99", "Yamaha VL1", "Korg Kronos", "Korg M3",
        "Korg Oasys", "Korg Radias", "Access Virus TI", "Nord Lead 4"
    };
    constexpr int numFxSynths = (int) (sizeof (fxSynthNames) / sizeof (fxSynthNames[0]));
    static_assert (numFxSynths == 64, "FX synth selector must hold exactly 64 synths");

    struct KnobDef { const char* paramId; const char* label; };
    const KnobDef knobDefs[] =
    {
        { "detune", "Detune" },       { "cutoff", "Cutoff" },
        { "resonance", "Resonance" }, { "filterEnv", "Filter Env" },
        { "attack", "Attack" },       { "decay", "Decay" },
        { "sustain", "Sustain" },     { "release", "Release" },
        { "shape", "Shape" },         { "reverb", "Reverb" },
        { "chorus", "Chorus" },       { "delay", "Delay" },
        { "volume", "Volume" }
    };
}

//==============================================================================
// Look and feel

InfiniteGalaxiesEditor::GalaxyLookAndFeel::GalaxyLookAndFeel()
{
    setColour (juce::Label::textColourId, textColour);
    setColour (juce::TextButton::textColourOffId, textColour);
    setColour (juce::TextButton::textColourOnId, juce::Colours::white);
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff0a1836));
    setColour (juce::ComboBox::textColourId, textColour);
    setColour (juce::ComboBox::outlineColourId, chromeDim.withAlpha (0.7f));
    setColour (juce::ComboBox::arrowColourId, glowBlue);
    setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff060f28));
    setColour (juce::TextEditor::textColourId, textColour);
    setColour (juce::TextEditor::outlineColourId, chromeDim.withAlpha (0.7f));
    setColour (juce::TextEditor::focusedOutlineColourId, glowBlue);
    setColour (juce::TextEditor::highlightColourId, glowBlue.withAlpha (0.45f));
    setColour (juce::TextEditor::highlightedTextColourId, juce::Colours::white);
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff08122e));
    setColour (juce::PopupMenu::textColourId, textColour);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, glowBlue.withAlpha (0.55f));
    setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
    setColour (juce::Slider::textBoxTextColourId, textColour);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff060f28));
    setColour (juce::Slider::textBoxOutlineColourId, chromeDim.withAlpha (0.5f));
    setColour (juce::ListBox::backgroundColourId, juce::Colour (0x99040a1e));
    setColour (juce::ListBox::outlineColourId, chromeDim.withAlpha (0.55f));
    setColour (juce::ScrollBar::thumbColourId, glowBlue.withAlpha (0.65f));
    setColour (juce::ScrollBar::trackColourId, juce::Colour (0xff0a1836));
}

juce::Font InfiniteGalaxiesEditor::GalaxyLookAndFeel::getLabelFont (juce::Label&)
{
    return makeFont (15.0f);
}

juce::Font InfiniteGalaxiesEditor::GalaxyLookAndFeel::getTextButtonFont (juce::TextButton&, int)
{
    return makeFont (15.0f, true);
}

juce::Font InfiniteGalaxiesEditor::GalaxyLookAndFeel::getComboBoxFont (juce::ComboBox&)
{
    return makeFont (15.0f);
}

juce::Font InfiniteGalaxiesEditor::GalaxyLookAndFeel::getPopupMenuFont()
{
    return makeFont (15.0f);
}

void InfiniteGalaxiesEditor::GalaxyLookAndFeel::drawRotarySlider (
    juce::Graphics& g, int x, int y, int width, int height,
    float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle,
    juce::Slider&)
{
    const auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat();
    const auto centre = bounds.getCentre();
    const auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f - 4.0f;
    const auto angle = rotaryStartAngle
                     + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
    const auto arcBounds = juce::Rectangle<float> (radius * 2.0f, radius * 2.0f)
                               .withCentre (centre);

    // Track, then the blue-to-red value arc.
    juce::Path track;
    track.addArc (arcBounds.getX(), arcBounds.getY(), arcBounds.getWidth(),
                  arcBounds.getHeight(), rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (juce::Colour (0xff1c2c52));
    g.strokePath (track, juce::PathStrokeType (5.0f, juce::PathStrokeType::curved,
                                               juce::PathStrokeType::rounded));

    if (sliderPosProportional > 0.001f)
    {
        juce::Path value;
        value.addArc (arcBounds.getX(), arcBounds.getY(), arcBounds.getWidth(),
                      arcBounds.getHeight(), rotaryStartAngle, angle, true);
        g.setGradientFill (juce::ColourGradient (glowBlue, bounds.getBottomLeft(),
                                                 glowRed, bounds.getTopRight(), false));
        g.strokePath (value, juce::PathStrokeType (5.0f, juce::PathStrokeType::curved,
                                                   juce::PathStrokeType::rounded));
    }

    // Chrome knob body with a soft blue glow.
    const auto knobBounds = arcBounds.reduced (radius * 0.24f);
    g.setColour (glowBlue.withAlpha (0.35f));
    g.drawEllipse (knobBounds.expanded (3.0f), 2.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xffe9f3ff),
                                             knobBounds.getCentreX() - radius * 0.3f,
                                             knobBounds.getCentreY() - radius * 0.3f,
                                             juce::Colour (0xff27355a),
                                             knobBounds.getBottomRight(), true));
    g.fillEllipse (knobBounds);
    g.setColour (chrome.withAlpha (0.85f));
    g.drawEllipse (knobBounds, 1.4f);

    // Pointer.
    const auto pointerLength = knobBounds.getWidth() * 0.5f - 3.0f;
    const juce::Point<float> tip (centre.x + pointerLength * std::sin (angle),
                                  centre.y - pointerLength * std::cos (angle));
    g.setColour (glowRed);
    g.drawLine (juce::Line<float> (centre, tip), 3.0f);
    g.setColour (juce::Colours::white);
    g.fillEllipse (juce::Rectangle<float> (5.0f, 5.0f).withCentre (centre));
}

void InfiniteGalaxiesEditor::GalaxyLookAndFeel::drawButtonBackground (
    juce::Graphics& g, juce::Button& button, const juce::Colour&,
    bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    const auto bounds = button.getLocalBounds().toFloat().reduced (0.5f);
    const auto top = shouldDrawButtonAsDown ? juce::Colour (0xff3a1030)
                                            : juce::Colour (0xff16295c);
    const auto bottom = shouldDrawButtonAsDown ? juce::Colour (0xff12081f)
                                               : juce::Colour (0xff060f28);
    g.setGradientFill (juce::ColourGradient (top, bounds.getTopLeft(),
                                             bottom, bounds.getBottomLeft(), false));
    g.fillRoundedRectangle (bounds, 7.0f);
    g.setColour (shouldDrawButtonAsHighlighted ? glowBlue : chromeDim.withAlpha (0.75f));
    g.drawRoundedRectangle (bounds, 7.0f, shouldDrawButtonAsHighlighted ? 1.8f : 1.1f);
}

void InfiniteGalaxiesEditor::GalaxyLookAndFeel::drawComboBox (
    juce::Graphics& g, int width, int height, bool isButtonDown,
    int buttonX, int buttonY, int buttonW, int buttonH, juce::ComboBox& box)
{
    const auto bounds = juce::Rectangle<int> (0, 0, width, height).toFloat().reduced (0.5f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff12224e), bounds.getTopLeft(),
                                             juce::Colour (0xff050d24), bounds.getBottomLeft(),
                                             false));
    g.fillRoundedRectangle (bounds, 7.0f);
    g.setColour (box.hasKeyboardFocus (true) ? glowBlue : chromeDim.withAlpha (0.75f));
    g.drawRoundedRectangle (bounds, 7.0f, 1.1f);

    const auto arrowArea = juce::Rectangle<int> (buttonX, buttonY, buttonW, buttonH).toFloat();
    const auto cx = arrowArea.getCentreX();
    const auto cy = arrowArea.getCentreY() + (isButtonDown ? 1.0f : 0.0f);
    juce::Path arrow;
    arrow.addTriangle (cx - 6.0f, cy - 3.5f, cx + 6.0f, cy - 3.5f, cx, cy + 4.5f);
    g.setColour (glowBlue);
    g.fillPath (arrow);
}

//==============================================================================
// GalaxyKeyboard: keys visibly depress + glow when pushed (mouse/touch/MIDI),
// smooth press/release via press[] animated in its timer (see header).

void InfiniteGalaxiesEditor::GalaxyKeyboard::drawWhiteKey (
    int note, juce::Graphics& g, juce::Rectangle<float> area,
    bool isDown, bool isOver, juce::Colour lineColour, juce::Colour textColour)
{
    const float p = (note >= 0 && note < 128) ? press[(size_t) note] : (isDown ? 1.0f : 0.0f);
    auto key = area.reduced (0.5f, 0.0f);
    key.translate (0.0f, 4.0f * p);                    // physical depress
    key.setHeight (key.getHeight() - 4.0f * p);
    g.setGradientFill (juce::ColourGradient (
        juce::Colour (0xffffffff), key.getTopLeft(),
        juce::Colour (0xffc9dcf2), key.getBottomLeft(), false));
    g.fillRoundedRectangle (key, 3.0f);
    if (p > 0.01f)                                     // galaxy glow while pushed
    {
        g.setGradientFill (juce::ColourGradient (
            glowBlue.withAlpha (0.75f * p), key.getTopLeft(),
            glowRed.withAlpha (0.55f * p), key.getBottomLeft(), false));
        g.fillRoundedRectangle (key, 3.0f);
        g.setColour (glowBlue.withAlpha (0.9f * p));
        g.drawRoundedRectangle (key.reduced (0.5f), 3.0f, 1.6f);
    }
    else if (isOver)
    {
        g.setColour (glowRed.withAlpha (0.22f));
        g.fillRoundedRectangle (key, 3.0f);
    }
    g.setColour (lineColour);
    g.drawRoundedRectangle (key.reduced (0.5f), 3.0f, 0.8f);
    if (note % 12 == 0)                                // C labels
    {
        g.setColour (textColour);
        g.setFont (makeFont (11.0f, true));
        g.drawText ("C" + juce::String (note / 12 - 1),
                    key.removeFromBottom (18.0f), juce::Justification::centred, false);
    }
}

void InfiniteGalaxiesEditor::GalaxyKeyboard::drawBlackKey (
    int note, juce::Graphics& g, juce::Rectangle<float> area,
    bool isDown, bool isOver, juce::Colour noteFillColour)
{
    const float p = (note >= 0 && note < 128) ? press[(size_t) note] : (isDown ? 1.0f : 0.0f);
    auto key = area.reduced (0.5f, 0.0f);
    key.translate (0.0f, 3.0f * p);
    key.setHeight (key.getHeight() - 3.0f * p);
    g.setGradientFill (juce::ColourGradient (
        juce::Colour (0xff2a3a5e), key.getTopLeft(),
        noteFillColour, key.getBottomLeft(), false));
    g.fillRoundedRectangle (key, 3.0f);
    if (p > 0.01f)
    {
        g.setGradientFill (juce::ColourGradient (
            glowBlue.withAlpha (0.85f * p), key.getTopLeft(),
            glowRed.withAlpha (0.65f * p), key.getBottomLeft(), false));
        g.fillRoundedRectangle (key, 3.0f);
        g.setColour (juce::Colours::white.withAlpha (0.85f * p));
        g.drawRoundedRectangle (key.reduced (0.5f), 3.0f, 1.4f);
    }
    else if (isOver)
    {
        g.setColour (glowBlue.withAlpha (0.35f));
        g.fillRoundedRectangle (key, 3.0f);
    }
    g.setColour (juce::Colours::black.withAlpha (0.7f));
    g.drawRoundedRectangle (key.reduced (0.5f), 3.0f, 0.8f);
}

//==============================================================================
// Editor construction

InfiniteGalaxiesEditor::InfiniteGalaxiesEditor (InfiniteGalaxiesProcessor& processor)
    : AudioProcessorEditor (&processor),
      proc (processor),
      keyboard (processor.keyboardState)
{
    setLookAndFeel (&galaxyLnf);
    setOpaque (true);
    setResizable (true, true);
    setResizeLimits (1000, 640, 1920, 1200);

    for (auto* component : std::initializer_list<juce::Component*> {
             &prevButton, &nextButton, &randomButton, &galaxyGoButton, &favoriteButton,
             &galaxyBox, &searchBox, &expansionBox, &browserInfoLabel, &currentPresetLabel,
             &starButton, &optionsButton,
             &categoryList, &presetList, &engineLabel, &fxSynthLabel,
             &engineBox, &fxSynthBox, &keyboard })
        addAndMakeVisible (component);

    starButton.setTooltip ("Toggle background animation (off by default)");
    starButton.onClick = [this]
    {
        proc.animationEnabled = ! proc.animationEnabled;
        updateAnimation();
    };
    optionsButton.onClick = [this] { showOptionsMenu(); };
    prevButton.onClick = [this] { movePreset (-1); };
    nextButton.onClick = [this] { movePreset (1); };
    randomButton.onClick = [this] { doRandom(); };
    galaxyGoButton.onClick = [this] { goGalaxy(); };
    favoriteButton.onClick = [this]
    {
        if (proc.currentCat() >= 0 || proc.galaxyText().isNotEmpty())
        {
            proc.toggleFavorite (currentFavoriteKey());
            updateStatus (false);
            if (isFavoritesMode())
                rebuildPresets (false);
            else
                presetList.repaint();
        }
    };

    galaxyBox.setFont (makeFont (16.0f));
    galaxyBox.setTextToShowWhenEmpty ("Galaxy number", chromeDim);
    galaxyBox.setSelectAllWhenFocused (true);
    galaxyBox.onReturnKey = [this] { goGalaxy(); };

    searchBox.setFont (makeFont (16.0f));
    searchBox.setTextToShowWhenEmpty ("Search presets in this category...",
                                      chromeDim);
    searchBox.onTextChange = [this]
    {
        searchDirty = true;
        searchDeadlineMs = juce::Time::currentTimeMillis() + 250; // debounce the scan
    };
    searchBox.onReturnKey = [this] { searchDirty = false; rebuildPresets (false); };

    expansionBox.setTextWhenNothingSelected ("Expansion");
    expansionBox.onChange = [this] { rebuildCategories(); };

    browserInfoLabel.setFont (makeFont (14.0f));
    browserInfoLabel.setColour (juce::Label::textColourId, chromeDim);
    browserInfoLabel.setJustificationType (juce::Justification::centredRight);

    currentPresetLabel.setFont (makeFont (16.0f, true));
    currentPresetLabel.setColour (juce::Label::textColourId, chrome);
    currentPresetLabel.setJustificationType (juce::Justification::centredRight);
    currentPresetLabel.setMinimumHorizontalScale (0.7f);

    for (auto* list : { &categoryList, &presetList })
    {
        list->setRowHeight (30);
        list->setColour (juce::ListBox::backgroundColourId, juce::Colour (0x99040a1e));
        list->setColour (juce::ListBox::outlineColourId, chromeDim.withAlpha (0.55f));
    }
    categoryList.setMultipleSelectionEnabled (false);
    presetList.setMultipleSelectionEnabled (false);

    engineLabel.setText ("Engine", juce::dontSendNotification);
    engineLabel.setFont (makeFont (15.0f, true));
    fxSynthLabel.setText ("FX Synth", juce::dontSendNotification);
    fxSynthLabel.setFont (makeFont (15.0f, true));

    // Engine choice order matches Engines.h: 0 analog ... 7 vocal.
    const char* const engineNames[] = { "Analog", "Supersaw", "FM", "Wavetable",
                                        "Acid", "Drums", "String", "Vocal" };
    for (int i = 0; i < 8; ++i)
        engineBox.addItem (engineNames[i], i + 1);
    engineAttachment = std::make_unique<
        juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, "engine",
                                                                 engineBox);

    fxSynthBox.setTextWhenNothingSelected ("Choose a synth character...");
    for (int i = 0; i < numFxSynths; ++i)
        fxSynthBox.addItem (fxSynthNames[i], i + 1);
    fxSynthBox.onChange = [this] { applyFxSynth(); };

    for (const auto& def : knobDefs)
    {
        auto knob = std::make_unique<Knob>();
        knob->label.setText (def.label, juce::dontSendNotification);
        knob->label.setFont (makeFont (14.0f, true));
        knob->label.setJustificationType (juce::Justification::centred);
        knob->label.setMinimumHorizontalScale (0.65f);
        knob->slider.setSliderStyle (juce::Slider::RotaryVerticalDrag);
        knob->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 68, 20);
        knob->slider.setNumDecimalPlacesToDisplay (2);
        knob->slider.setPopupDisplayEnabled (true, true, this);
        knob->attachment = std::make_unique<
            juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, def.paramId,
                                                                   knob->slider);
        addAndMakeVisible (knob->label);
        addAndMakeVisible (knob->slider);
        knobs.push_back (std::move (knob));
    }

    keyboard.setAvailableRange (24, 96);
    keyboard.setLowestVisibleKey (36);
    keyboard.setColour (juce::MidiKeyboardComponent::whiteKeyColourId,
                        juce::Colour (0xffe8f1fc));
    keyboard.setColour (juce::MidiKeyboardComponent::blackKeyColourId,
                        juce::Colour (0xff0a1226));
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId,
                        glowBlue.withAlpha (0.75f));
    keyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId,
                        glowRed.withAlpha (0.45f));
    keyboard.setColour (juce::MidiKeyboardComponent::textLabelColourId,
                        juce::Colour (0xff33507e));
    keyboard.setColour (juce::MidiKeyboardComponent::shadowColourId,
                        juce::Colours::black.withAlpha (0.6f));

    proc.onPresetChanged = [this]
    {
        updateStatus (true);
        presetList.repaint();
        categoryList.repaint();
    };

    buildExpansions();
    rebuildCategories();
    updateStatus (true);

    setSize (1200, 760);
    startTimer (100);
    updateAnimation();
}

InfiniteGalaxiesEditor::~InfiniteGalaxiesEditor()
{
    stopTimer();
    animTimer.stopTimer();
    proc.onPresetChanged = nullptr;
    setLookAndFeel (nullptr);
}

//==============================================================================
// Painting and layout

void InfiniteGalaxiesEditor::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();

    // Deep-space background: black-blue gradient, blue and red nebulae, stars.
    g.setGradientFill (juce::ColourGradient (galaxyBlue, bounds.getTopLeft(),
                                             galaxyBlack, bounds.getBottomLeft(), false));
    g.fillRect (bounds);

    g.setGradientFill (juce::ColourGradient (glowBlue.withAlpha (0.30f),
                                             bounds.getWidth() * 0.16f, bounds.getHeight() * 0.10f,
                                             juce::Colours::transparentBlack,
                                             bounds.getWidth() * 0.62f, bounds.getHeight() * 0.55f,
                                             true));
    g.fillRect (bounds);
    g.setGradientFill (juce::ColourGradient (glowRed.withAlpha (0.22f),
                                             bounds.getWidth() * 0.88f, bounds.getHeight() * 0.92f,
                                             juce::Colours::transparentBlack,
                                             bounds.getWidth() * 0.45f, bounds.getHeight() * 0.45f,
                                             true));
    g.fillRect (bounds);

    if (proc.animationEnabled)
        paintAnimation (g, bounds);

    uint32_t seed = 0x2545F491u;
    auto nextRandom = [&seed]
    {
        seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
        return seed;
    };
    for (int i = 0; i < 220; ++i)
    {
        const auto x = (float) (nextRandom() % (uint32_t) juce::jmax (1, getWidth()));
        const auto y = (float) (nextRandom() % (uint32_t) juce::jmax (1, getHeight()));
        const auto size = (nextRandom() % 10 == 0) ? 2.6f : 1.4f;
        const auto tint = nextRandom() % 5;
        g.setColour ((tint == 0 ? glowRed : tint == 1 ? glowBlue : juce::Colours::white)
                         .withAlpha (0.25f + 0.06f * (float) (nextRandom() % 10)));
        g.fillEllipse (x, y, size, size);
    }

    // Chrome-edged panels behind each section.
    for (const auto& rect : { browserRect, controlsRect, keyboardRect })
    {
        if (rect.isEmpty())
            continue;
        g.setColour (panelColour);
        g.fillRoundedRectangle (rect.toFloat(), 10.0f);
        g.setColour (chromeDim.withAlpha (0.45f));
        g.drawRoundedRectangle (rect.toFloat().reduced (0.5f), 10.0f, 1.1f);
    }

    // Title block (controls sit to its right in the header).
    auto titleArea = headerRect.reduced (6, 2);
    g.setGradientFill (juce::ColourGradient (juce::Colours::white, titleArea.getTopLeft().toFloat(),
                                             glowBlue, titleArea.getBottomLeft().toFloat(), false));
    g.setFont (makeFont (34.0f, true));
    g.drawText ("INFINITE GALAXIES", titleArea.removeFromTop (38),
                juce::Justification::centredLeft, false);
    g.setFont (makeFont (16.0f, true));
    g.setColour (juce::Colour (0xffff8fa5));
    g.drawText ("by Hazel Bandz", titleArea, juce::Justification::centredLeft, false);

    // Blue-to-red chrome rule under the header.
    const auto rule = juce::Rectangle<float> ((float) headerRect.getX(),
                                              (float) headerRect.getBottom() + 2.0f,
                                              (float) headerRect.getWidth(), 2.0f);
    g.setGradientFill (juce::ColourGradient (glowBlue, rule.getTopLeft(),
                                             glowRed, rule.getTopRight(), false));
    g.fillRect (rule);
}

void InfiniteGalaxiesEditor::resized()
{
    auto area = getLocalBounds().reduced (12);

    headerRect = area.removeFromTop (64);
    area.removeFromTop (10);

    const int keyboardHeight = juce::jlimit (110, 170, getHeight() * 19 / 100);
    const int controlsHeight = 38 + 6 + 132;
    const int browserHeight = juce::jmax (150, area.getHeight() - controlsHeight
                                                   - keyboardHeight - 16);
    browserRect = area.removeFromTop (browserHeight);
    area.removeFromTop (8);
    controlsRect = area.removeFromTop (controlsHeight);
    area.removeFromTop (8);
    keyboardRect = area;

    // Header controls, right-aligned: Prev / Next / Random / Galaxy + Go.
    {
        auto row = headerRect.reduced (0, 13);
        starButton.setBounds (row.removeFromRight (44));
        row.removeFromRight (8);
        optionsButton.setBounds (row.removeFromRight (92));
        row.removeFromRight (14);
        galaxyGoButton.setBounds (row.removeFromRight (56));
        row.removeFromRight (8);
        galaxyBox.setBounds (row.removeFromRight (190));
        row.removeFromRight (14);
        randomButton.setBounds (row.removeFromRight (108));
        row.removeFromRight (8);
        nextButton.setBounds (row.removeFromRight (80));
        row.removeFromRight (8);
        prevButton.setBounds (row.removeFromRight (80));
    }

    // Browser: expansion + search toolbar, categories left, presets right.
    {
        auto inner = browserRect.reduced (10);
        auto toolbar = inner.removeFromTop (38);
        expansionBox.setBounds (toolbar.removeFromLeft (300));
        toolbar.removeFromLeft (10);
        searchBox.setBounds (toolbar.removeFromLeft (juce::jmin (420, toolbar.getWidth() - 160)));
        toolbar.removeFromLeft (10);
        browserInfoLabel.setBounds (toolbar);

        inner.removeFromTop (8);
        const int categoryWidth = juce::jlimit (300, 430, inner.getWidth() * 34 / 100);
        categoryList.setBounds (inner.removeFromLeft (categoryWidth));
        inner.removeFromLeft (10);
        presetList.setBounds (inner);
    }

    // Controls: engine + FX synth toolbar, then the row of knobs.
    {
        auto inner = controlsRect.reduced (10, 8);
        auto toolbar = inner.removeFromTop (38);
        engineLabel.setBounds (toolbar.removeFromLeft (64));
        engineBox.setBounds (toolbar.removeFromLeft (170));
        toolbar.removeFromLeft (16);
        fxSynthLabel.setBounds (toolbar.removeFromLeft (86));
        fxSynthBox.setBounds (toolbar.removeFromLeft (300));
        toolbar.removeFromLeft (12);
        favoriteButton.setBounds (toolbar.removeFromLeft (140));
        toolbar.removeFromLeft (12);
        currentPresetLabel.setBounds (toolbar);

        inner.removeFromTop (6);
        const int knobWidth = inner.getWidth() / (int) knobs.size();
        for (auto& knob : knobs)
        {
            auto cell = inner.removeFromLeft (knobWidth);
            knob->label.setBounds (cell.removeFromTop (22));
            knob->slider.setBounds (cell);
        }
    }

    keyboard.setBounds (keyboardRect.reduced (6));
    keyboard.setKeyWidth (juce::jmax (14.0f, (float) keyboard.getWidth() / 43.0f));
}

//==============================================================================
// Preset browser logic

juce::String InfiniteGalaxiesEditor::categoryPrefix (const lib::Cat& cat) const
{
    const auto pos = cat.name.find (" - ");
    return pos == std::string::npos ? juce::String ("Core")
                                    : juce::String (cat.name.substr (0, pos));
}

juce::String InfiniteGalaxiesEditor::formatCount (const lib::Cat& cat) const
{
    if (cat.name == "Galaxy")
        return "100 quintillion";
    if (cat.count > 1000000000000000LL)
        return juce::String::fromUTF8 ("\xe2\x88\x9e"); // infinity

    auto digits = juce::String (cat.count);
    juce::String formatted;
    int run = 0;
    for (int i = digits.length() - 1; i >= 0; --i)
    {
        formatted = juce::String::charToString (digits[i]) + formatted;
        if (++run % 3 == 0 && i > 0 && digits[i - 1] != '-')
            formatted = "," + formatted;
    }
    return formatted;
}

void InfiniteGalaxiesEditor::buildExpansions()
{
    expansionBox.addItem ("All Expansions", 1);
    expansionBox.addItem (juce::String::fromUTF8 ("\xe2\x98\x85") + " Favorites", 2);

    for (const auto& cat : lib::cats())
    {
        const auto prefix = categoryPrefix (cat);
        if (! expansionNames.contains (prefix))
            expansionNames.add (prefix);
    }
    for (int i = 0; i < expansionNames.size(); ++i)
        expansionBox.addItem (expansionNames[i], i + 3);

    expansionBox.setSelectedId (1, juce::dontSendNotification);
}

void InfiniteGalaxiesEditor::rebuildCategories()
{
    const auto& allCats = lib::cats();

    if (isFavoritesMode())
    {
        visibleCats.clear();
        selectedCat = -1;
        categoryList.updateContent();
        categoryList.selectRow (0);
        rebuildPresets (false);
        return;
    }

    const int expansionId = expansionBox.getSelectedId();
    const auto wantedPrefix = expansionId >= 3 ? expansionNames[expansionId - 3]
                                               : juce::String();
    visibleCats.clear();
    for (int i = 0; i < (int) allCats.size(); ++i)
        if (expansionId == 1 || categoryPrefix (allCats[(size_t) i]) == wantedPrefix)
            visibleCats.push_back (i);

    categoryList.updateContent();

    // Land on the playing preset's category when it is in this expansion.
    int rowToSelect = 0;
    for (int row = 0; row < (int) visibleCats.size(); ++row)
        if (visibleCats[(size_t) row] == proc.currentCat())
            rowToSelect = row;

    updatingUi = true;
    if (! visibleCats.empty())
        categoryList.selectRow (rowToSelect, true);
    updatingUi = false;

    selectedCat = visibleCats.empty() ? -1 : visibleCats[(size_t) rowToSelect];
    presetWindowStart = 0;
    rebuildPresets (selectedCat == proc.currentCat());
}

void InfiniteGalaxiesEditor::rebuildPresets (bool centreOnCurrent)
{
    filteredPresets.clear();
    const auto& allCats = lib::cats();
    const auto searchText = searchBox.getText().trim();

    if (isFavoritesMode())
    {
        for (const auto& key : proc.favorites)
        {
            if ((int) filteredPresets.size() >= maxPresetRows)
                break;
            PresetRef ref;
            if (key.startsWith ("galaxy:"))
            {
                ref.cat = -2;
                ref.index = -1;
                ref.name = "Galaxy #" + key.substring (7);
            }
            else if (parseKey (key, ref.cat, ref.index)
                && ref.cat >= 0 && ref.cat < (int) allCats.size())
            {
                const auto count = allCats[(size_t) ref.cat].count;
                ref.index = juce::jlimit<int64_t> (0, juce::jmax<int64_t> (0, count - 1),
                                                   ref.index);
                ref.name = juce::String (lib::get (ref.cat, ref.index).name);
            }
            else
            {
                ref.cat = -1;
                ref.index = -1;
                ref.name = key;
            }
            if (searchText.isEmpty() || ref.name.containsIgnoreCase (searchText))
                filteredPresets.push_back (ref);
        }
    }
    else if (isSearchMode() && selectedCat >= 0)
    {
        // Filter by name, but only ever scan a bounded slice of the category:
        // counts can be astronomical and must never be iterated.
        const auto count = allCats[(size_t) selectedCat].count;
        const auto scanCap = count > 5000000LL ? maxHugeSearchScan : maxSearchScan;
        const auto scanCount = juce::jmin (count, scanCap);
        for (int64_t i = 0; i < scanCount
                            && (int) filteredPresets.size() < maxPresetRows; ++i)
        {
            auto name = juce::String (lib::get (selectedCat, i).name);
            if (name.containsIgnoreCase (searchText))
                filteredPresets.push_back ({ selectedCat, i, name });
        }
    }
    else if (selectedCat >= 0)
    {
        // Normal mode: a window of at most 500 rows, centred on the playing
        // preset when asked, otherwise kept where it was (clamped).
        const auto count = allCats[(size_t) selectedCat].count;
        const auto maxStart = juce::jmax<int64_t> (0, count - maxPresetRows);
        if (centreOnCurrent && selectedCat == proc.currentCat() && proc.currentIndex() >= 0)
            presetWindowStart = proc.currentIndex() > maxPresetRows / 2
                                    ? proc.currentIndex() - maxPresetRows / 2 : 0;
        presetWindowStart = juce::jlimit<int64_t> (0, maxStart, presetWindowStart);
    }

    presetList.updateContent();
    selectPresetRowFor (proc.currentCat(), proc.currentIndex());
    updateBrowserInfo();
    presetList.repaint();
}

int InfiniteGalaxiesEditor::presetRowCount() const
{
    if (isFavoritesMode() || isSearchMode())
        return (int) filteredPresets.size();
    if (selectedCat < 0 || selectedCat >= (int) lib::cats().size())
        return 0;
    const auto remaining = lib::cats()[(size_t) selectedCat].count - presetWindowStart;
    return (int) juce::jlimit<int64_t> (0, maxPresetRows, remaining);
}

bool InfiniteGalaxiesEditor::presetRefForRow (int row, PresetRef& out) const
{
    if (row < 0 || row >= presetRowCount())
        return false;
    if (isFavoritesMode() || isSearchMode())
    {
        out = filteredPresets[(size_t) row];
        return true;
    }
    out.cat = selectedCat;
    out.index = presetWindowStart + row;
    out.name = juce::String (lib::get (out.cat, out.index).name);
    return true;
}

void InfiniteGalaxiesEditor::updateBrowserInfo()
{
    juce::String info;
    if (isFavoritesMode())
    {
        info = juce::String (proc.favorites.size()) + " favorites";
        if (proc.favorites.size() > maxPresetRows)
            info += " (first 500 shown)";
    }
    else if (selectedCat >= 0 && selectedCat < (int) lib::cats().size())
    {
        const auto& cat = lib::cats()[(size_t) selectedCat];
        if (isSearchMode())
        {
            info = juce::String (filteredPresets.size())
                 + (filteredPresets.size() >= (size_t) maxPresetRows ? "+ matches" : " matches");
            if (cat.count > (cat.count > 5000000LL ? maxHugeSearchScan : maxSearchScan))
                info += " (first " + juce::String (cat.count > 5000000LL
                                                       ? maxHugeSearchScan : maxSearchScan)
                      + " scanned)";
        }
        else if (presetRowCount() > 0)
        {
            info = "Showing " + juce::String (presetWindowStart + 1) + "-"
                 + juce::String (presetWindowStart + presetRowCount())
                 + " of " + formatCount (cat);
        }
    }
    browserInfoLabel.setText (info, juce::dontSendNotification);
}

void InfiniteGalaxiesEditor::selectCategoryRowFor (int cat)
{
    for (int row = 0; row < (int) visibleCats.size(); ++row)
        if (visibleCats[(size_t) row] == cat)
        {
            updatingUi = true;
            categoryList.selectRow (row, true);
            updatingUi = false;
            return;
        }
}

void InfiniteGalaxiesEditor::selectPresetRowFor (int cat, int64_t index)
{
    int rowToSelect = -1;
    if (isFavoritesMode() || isSearchMode())
    {
        for (int row = 0; row < (int) filteredPresets.size(); ++row)
            if (filteredPresets[(size_t) row].cat == cat
                && filteredPresets[(size_t) row].index == index)
                rowToSelect = row;
    }
    else if (cat == selectedCat && index >= presetWindowStart
             && index < presetWindowStart + presetRowCount())
    {
        rowToSelect = (int) (index - presetWindowStart);
    }

    if (rowToSelect >= 0)
        presetList.selectRow (rowToSelect, true);
    else
        presetList.deselectAllRows();
}

bool InfiniteGalaxiesEditor::parseKey (const juce::String& key, int& cat, int64_t& index)
{
    const auto colon = key.indexOfChar (':');
    if (colon <= 0)
        return false;
    cat = key.substring (0, colon).getIntValue();
    index = key.substring (colon + 1).getLargeIntValue();
    return true;
}

//==============================================================================
// Actions

void InfiniteGalaxiesEditor::loadPresetAt (int cat, int64_t index)
{
    if (cat < 0 || cat >= (int) lib::cats().size())
        return;

    proc.loadPreset (cat, index);

    if (! isFavoritesMode())
        selectedCat = cat;

    if (! isFavoritesMode() && ! isSearchMode())
    {
        // Keep the loaded preset inside the rendered window.
        if (index < presetWindowStart || index >= presetWindowStart + maxPresetRows)
            presetWindowStart = index > maxPresetRows / 2 ? index - maxPresetRows / 2 : 0;
        rebuildPresets (false);
    }
    else
    {
        selectPresetRowFor (proc.currentCat(), proc.currentIndex());
        presetList.repaint();
    }
    updateStatus (true);
}

void InfiniteGalaxiesEditor::movePreset (int delta)
{
    if ((isFavoritesMode() || isSearchMode()) && ! filteredPresets.empty())
    {
        int pos = -1;
        for (int row = 0; row < (int) filteredPresets.size(); ++row)
            if (filteredPresets[(size_t) row].cat == proc.currentCat()
                && filteredPresets[(size_t) row].index == proc.currentIndex())
                pos = row;
        const int numRows = (int) filteredPresets.size();
        const int next = ((pos < 0 ? (delta > 0 ? -1 : 0) : pos) + delta + numRows) % numRows;
        loadRef (filteredPresets[(size_t) next]);
        return;
    }

    const int cat = selectedCat >= 0 ? selectedCat : proc.currentCat();
    if (cat < 0 || cat >= (int) lib::cats().size())
        return;
    const auto count = lib::cats()[(size_t) cat].count;
    if (count <= 0)
        return;

    const int64_t base = proc.currentCat() == cat ? proc.currentIndex()
                                                : (delta > 0 ? -1 : 0);
    int64_t next = base + delta;
    if (next >= count)
        next = 0;
    else if (next < 0)
        next = count - 1;
    loadPresetAt (cat, next);
}

juce::String InfiniteGalaxiesEditor::currentFavoriteKey() const
{
    // loadGalaxy does not move currentCat/currentIndex, so Galaxy presets
    // favorite by their number instead of by category position.
    return proc.galaxyText().isNotEmpty() ? "galaxy:" + proc.galaxyText()
                                          : keyFor (proc.currentCat(), proc.currentIndex());
}

juce::String InfiniteGalaxiesEditor::favoriteKeyForRef (const PresetRef& ref)
{
    return ref.cat == -2 ? "galaxy:" + ref.name.substring (8) // strip "Galaxy #"
                         : keyFor (ref.cat, ref.index);
}

void InfiniteGalaxiesEditor::loadRef (const PresetRef& ref)
{
    if (ref.cat >= 0)
        loadPresetAt (ref.cat, ref.index);
    else if (ref.cat == -2 && proc.loadGalaxy (ref.name.substring (8)))
        showGalaxyCategory (ref.name.substring (8));
}

void InfiniteGalaxiesEditor::showGalaxyCategory (const juce::String& galaxyNumber)
{
    // Point the browser at the Galaxy category, windowed around the number
    // when it fits in an int64 (Galaxy numbers run to 10^20, past int64).
    int galaxyCat = -1;
    for (int i = 0; i < (int) lib::cats().size(); ++i)
        if (lib::cats()[(size_t) i].name == "Galaxy")
            galaxyCat = i;
    if (galaxyCat < 0)
    {
        updateStatus (true);
        return;
    }

    bool catVisible = false;
    for (const auto cat : visibleCats)
        catVisible = catVisible || cat == galaxyCat;
    if (isFavoritesMode() || ! catVisible)
    {
        expansionBox.setSelectedId (1, juce::dontSendNotification);
        rebuildCategories();
    }
    selectedCat = galaxyCat;
    selectCategoryRowFor (galaxyCat);

    const auto number = galaxyNumber.getLargeIntValue();
    presetWindowStart = (galaxyNumber.length() <= 18 && number > maxPresetRows / 2)
                            ? number - 1 - maxPresetRows / 2 : 0;
    rebuildPresets (false);
    updateStatus (true);
}

void InfiniteGalaxiesEditor::goGalaxy()
{
    const auto text = galaxyBox.getText().trim();
    if (text.isEmpty())
        return;
    if (proc.loadGalaxy (text))
    {
        showGalaxyCategory (text);
    }
    else
    {
        currentPresetLabel.setColour (juce::Label::textColourId, glowRed);
        currentPresetLabel.setText ("Galaxy not found: " + text,
                                    juce::dontSendNotification);
    }
}

void InfiniteGalaxiesEditor::doRandom()
{
    uint32_t seed = 0;
    while (seed == 0) // seed 0 is a no-op in lib::vary
        seed = (uint32_t) juce::Random::getSystemRandom().nextInt();
    proc.randomize (seed);
    // Randomize varies the current preset in place; keep the browser put.
    updateStatus (true);
    presetList.repaint();
}

void InfiniteGalaxiesEditor::updateStatus (bool alsoGalaxyField)
{
    currentPresetLabel.setColour (juce::Label::textColourId, chrome);
    currentPresetLabel.setText (proc.currentName().isNotEmpty()
                                    ? proc.currentName()
                                    : juce::String ("INFINITE GALAXIES"),
                                juce::dontSendNotification);

    const bool isFav = proc.isFavorite (currentFavoriteKey());
    favoriteButton.setButtonText (heart (isFav) + " Favorite");

    if (alsoGalaxyField && ! galaxyBox.hasKeyboardFocus (true))
        galaxyBox.setText (proc.galaxyText(), juce::dontSendNotification);

    lastSeenName = proc.currentName();
    lastSeenCat = proc.currentCat();
    lastSeenIndex = proc.currentIndex();
}

void InfiniteGalaxiesEditor::timerCallback()
{
    ++timerTicks;
    keyboard.kickAnimation();   // key press/release feedback, always active

    if (searchDirty && juce::Time::currentTimeMillis() >= searchDeadlineMs)
    {
        searchDirty = false;
        rebuildPresets (false);
    }

    // Pick up preset changes made outside the editor (host state, etc.)
    // without disturbing wherever the user is browsing.
    if (timerTicks % 5 == 0
        && (proc.currentName() != lastSeenName
            || proc.currentCat() != lastSeenCat
            || proc.currentIndex() != lastSeenIndex))
    {
        updateStatus (false);
        presetList.repaint();
        categoryList.repaint();
    }
}

//==============================================================================
// FX synth characters: each classic synth mapped to an engine + filter/chorus
// character. Engines: 0 analog, 1 supersaw, 2 FM, 3 wavetable, 4 acid, 5 drums.

InfiniteGalaxiesEditor::FxCharacter
InfiniteGalaxiesEditor::fxCharacterFor (const juce::String& synthName)
{
    const auto name = synthName.toLowerCase();
    FxCharacter fx;

    // Small deterministic per-synth variation so no two characters are identical.
    uint32_t hash = 2166136261u;
    for (int i = 0; i < synthName.length(); ++i)
        hash = (hash ^ (uint32_t) synthName[i]) * 16777619u;
    const float v = (float) (hash % 1000) / 1000.0f; // 0..1

    auto containsAny = [&name] (std::initializer_list<const char*> needles)
    {
        for (const auto* needle : needles)
            if (name.contains (needle))
                return true;
        return false;
    };

    if (containsAny ({ "tr-606", "tr-707", "tr-727", "tr-808", "tr-909" }))
    {
        fx.engine = 5; // drums
        fx.detune = 0.002f; fx.cutoff = 2500.0f + 4000.0f * v;
        fx.resonance = 0.15f; fx.env = 0.3f;
        fx.attack = 0.001f; fx.decay = 0.25f; fx.sustain = 0.2f; fx.release = 0.2f;
        fx.shape = 0.3f; fx.reverb = 0.15f; fx.chorus = 0.05f; fx.delay = 0.0f;
        if (name.contains ("808")) fx.cutoff = 1200.0f;  // deep and round
        if (name.contains ("909")) fx.cutoff = 6000.0f;  // bright and punchy
    }
    else if (containsAny ({ "tr-303", "sh-101" }))
    {
        fx.engine = 4; // acid
        fx.detune = 0.004f; fx.cutoff = 700.0f + 1800.0f * v;
        fx.resonance = 0.85f; fx.env = 0.7f;             // squelch
        fx.attack = 0.002f; fx.decay = 0.18f; fx.sustain = 0.35f; fx.release = 0.12f;
        fx.shape = 0.5f; fx.reverb = 0.1f; fx.chorus = 0.1f; fx.delay = 0.18f;
    }
    else if (containsAny ({ "dx7", "sy77", "sy99", "fs1r", "vl1" }))
    {
        fx.engine = 2; // FM
        fx.detune = 0.003f; fx.cutoff = 5000.0f + 7000.0f * v;
        fx.resonance = 0.2f; fx.env = 0.35f;
        fx.attack = 0.003f; fx.decay = 1.2f; fx.sustain = 0.45f; fx.release = 0.8f;
        fx.shape = 2.5f + 2.0f * v;                      // FM index
        fx.reverb = 0.3f; fx.chorus = 0.3f; fx.delay = 0.12f;
    }
    else if (containsAny ({ "juno", "jupiter", "cs-80" }))
    {
        fx.engine = 0; // analog
        fx.detune = 0.006f; fx.cutoff = 1200.0f + 2800.0f * v;
        fx.resonance = 0.35f; fx.env = 0.45f;
        fx.attack = 0.01f; fx.decay = 0.6f; fx.sustain = 0.75f; fx.release = 0.5f;
        fx.shape = 0.3f; fx.reverb = 0.22f; fx.delay = 0.08f;
        fx.chorus = name.contains ("juno") ? 0.85f       // the Juno chorus
                  : name.contains ("jupiter") ? 0.35f : 0.25f;
        if (name.contains ("cs-80"))                     // slow, lush strings
        {
            fx.cutoff = 1800.0f;
            fx.attack = 0.08f; fx.decay = 1.5f; fx.sustain = 0.8f; fx.release = 1.2f;
        }
    }
    else if (containsAny ({ "jp-8000", "jp-8080", "virus", "nord",
                            "gaia", "system-" }))
    {
        fx.engine = 1; // supersaw
        fx.detune = 0.018f; fx.cutoff = 3500.0f + 5500.0f * v;
        fx.resonance = 0.25f; fx.env = 0.4f;
        fx.attack = 0.008f; fx.decay = 0.5f; fx.sustain = 0.8f; fx.release = 0.6f;
        fx.shape = 0.6f; fx.reverb = 0.35f; fx.chorus = 0.45f; fx.delay = 0.2f;
    }
    else
    {
        fx.engine = 3; // wavetable / ROMpler character for everything else
        fx.detune = 0.008f; fx.cutoff = 2000.0f + 4000.0f * v;
        fx.resonance = 0.3f; fx.env = 0.5f;
        fx.attack = 0.02f; fx.decay = 0.9f; fx.sustain = 0.7f; fx.release = 0.9f;
        fx.shape = 0.5f + 0.5f * v;
        fx.reverb = 0.35f; fx.chorus = 0.35f; fx.delay = 0.15f;
    }
    return fx;
}

void InfiniteGalaxiesEditor::applyFxSynth()
{
    const auto name = fxSynthBox.getText();
    if (fxSynthBox.getSelectedId() <= 0 || name.isEmpty())
        return;

    const auto fx = fxCharacterFor (name);
    proc.applyFxSynth (name, fx.engine, fx.detune, fx.cutoff, fx.resonance, fx.env,
                       fx.attack, fx.decay, fx.sustain, fx.release,
                       fx.shape, fx.reverb, fx.chorus, fx.delay);

    static const char* const engineNames[] = { "Analog", "Supersaw", "FM", "Wavetable",
                                               "Acid", "Drums", "String", "Vocal" };
    currentPresetLabel.setColour (juce::Label::textColourId, chrome);
    currentPresetLabel.setText (name + "  -  "
                                    + engineNames[juce::jlimit (0, 7, fx.engine)]
                                    + " character",
                                juce::dontSendNotification);
    // applyFxSynth fired onPresetChanged; don't let the timer overwrite this.
    lastSeenName = proc.currentName();
    lastSeenCat = proc.currentCat();
    lastSeenIndex = proc.currentIndex();
    presetList.repaint();
}

//==============================================================================
// List models

int InfiniteGalaxiesEditor::CategoryModel::getNumRows()
{
    return editor.isFavoritesMode() ? 1 : (int) editor.visibleCats.size();
}

void InfiniteGalaxiesEditor::CategoryModel::paintListBoxItem (
    int row, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    const auto bounds = juce::Rectangle<int> (0, 0, width, height);
    juce::String name, countText;
    bool isCurrentCat = false;

    if (editor.isFavoritesMode())
    {
        if (row != 0)
            return;
        name = juce::String::fromUTF8 ("\xe2\x98\x85") + " Favorites";
        countText = juce::String (editor.proc.favorites.size());
        isCurrentCat = true;
    }
    else
    {
        if (row < 0 || row >= (int) editor.visibleCats.size())
            return;
        const int catIndex = editor.visibleCats[(size_t) row];
        const auto& cat = lib::cats()[(size_t) catIndex];
        name = juce::String (cat.name);
        countText = editor.formatCount (cat);
        isCurrentCat = catIndex == editor.proc.currentCat()();
    }

    if (rowIsSelected)
    {
        g.setGradientFill (juce::ColourGradient (glowBlue.withAlpha (0.55f),
                                                 bounds.getTopLeft().toFloat(),
                                                 glowRed.withAlpha (0.35f),
                                                 bounds.getTopRight().toFloat(), false));
        g.fillRect (bounds);
    }
    else if (row % 2 == 1)
    {
        g.setColour (juce::Colours::white.withAlpha (0.04f));
        g.fillRect (bounds);
    }

    if (isCurrentCat)
    {
        g.setColour (glowRed);
        g.fillRect (bounds.withWidth (4));
    }

    auto textArea = bounds.reduced (12, 0);
    g.setFont (makeFont (16.0f, rowIsSelected));
    g.setColour (rowIsSelected ? juce::Colours::white : textColour);
    g.drawText (name, textArea.withTrimmedRight (118),
                juce::Justification::centredLeft, true);
    g.setFont (makeFont (14.0f));
    g.setColour (chromeDim);
    g.drawText (countText, textArea.removeFromRight (110),
                juce::Justification::centredRight, true);
}

void InfiniteGalaxiesEditor::CategoryModel::selectedRowsChanged (int lastRowSelected)
{
    if (editor.updatingUi || editor.isFavoritesMode())
        return;
    if (lastRowSelected < 0 || lastRowSelected >= (int) editor.visibleCats.size())
        return;
    editor.selectedCat = editor.visibleCats[(size_t) lastRowSelected];
    editor.presetWindowStart = 0;
    editor.rebuildPresets (editor.selectedCat == editor.proc.currentCat()());
}

int InfiniteGalaxiesEditor::PresetModel::getNumRows()
{
    return editor.presetRowCount();
}

void InfiniteGalaxiesEditor::PresetModel::paintListBoxItem (
    int row, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    PresetRef ref;
    if (! editor.presetRefForRow (row, ref))
        return;
    editor.presetRowWidth = width;

    const auto bounds = juce::Rectangle<int> (0, 0, width, height);
    const bool isCurrent = ref.cat == editor.proc.currentCat()()
                        && ref.index == editor.proc.currentIndex()();

    if (rowIsSelected)
    {
        g.setGradientFill (juce::ColourGradient (glowBlue.withAlpha (0.55f),
                                                 bounds.getTopLeft().toFloat(),
                                                 glowRed.withAlpha (0.35f),
                                                 bounds.getTopRight().toFloat(), false));
        g.fillRect (bounds);
    }
    else if (row % 2 == 1)
    {
        g.setColour (juce::Colours::white.withAlpha (0.04f));
        g.fillRect (bounds);
    }

    if (isCurrent)
    {
        g.setColour (glowRed);
        g.fillRect (bounds.withWidth (4));
    }

    auto textArea = bounds.reduced (12, 0);
    const auto heartArea = textArea.removeFromRight (40);

    g.setFont (makeFont (14.0f));
    g.setColour (chromeDim);
    g.drawText (ref.cat == -2 ? juce::String ("Galaxy")
                              : "#" + juce::String (ref.index + 1),
                textArea.removeFromLeft (104),
                juce::Justification::centredLeft, true);

    g.setFont (makeFont (16.0f, rowIsSelected || isCurrent));
    g.setColour (rowIsSelected || isCurrent ? juce::Colours::white : textColour);
    g.drawText (ref.name, textArea, juce::Justification::centredLeft, true);

    const bool isFav = ref.cat != -1
                    && editor.proc.isFavorite (favoriteKeyForRef (ref));
    g.setFont (makeFont (20.0f));
    g.setColour (isFav ? glowRed : chromeDim.withAlpha (0.6f));
    g.drawText (heart (isFav), heartArea, juce::Justification::centred, false);
}

void InfiniteGalaxiesEditor::PresetModel::listBoxItemClicked (
    int row, const juce::MouseEvent& event)
{
    PresetRef ref;
    if (! editor.presetRefForRow (row, ref) || ref.cat == -1)
        return;

    // Clicking the heart toggles the favorite without loading the preset.
    if (editor.presetRowWidth > 0 && event.x >= editor.presetRowWidth - 52)
    {
        editor.proc.toggleFavorite (favoriteKeyForRef (ref));
        editor.updateStatus (false);
        if (editor.isFavoritesMode())
            editor.rebuildPresets (false);
        else
            editor.presetList.repaint();
        return;
    }
    editor.loadRef (ref);
}

void InfiniteGalaxiesEditor::PresetModel::listBoxReturnKeyPressed (int lastRowSelected)
{
    PresetRef ref;
    if (editor.presetRefForRow (lastRowSelected, ref))
        editor.loadRef (ref);
}

juce::String InfiniteGalaxiesEditor::PresetModel::getTooltipForRow (int row)
{
    PresetRef ref;
    if (! editor.presetRefForRow (row, ref) || ref.cat == -1)
        return {};
    if (ref.cat == -2)
        return ref.name + "  (" + favoriteKeyForRef (ref) + ")";
    if (ref.cat >= (int) lib::cats().size())
        return {};
    return juce::String (lib::cats()[(size_t) ref.cat].name)
         + "  -  " + ref.name + "  (" + keyFor (ref.cat, ref.index) + ")";
}

//==============================================================================
// Background animation. Very low CPU by design:
//  - capped seeded particles by Animation Quality (120/260/500/900 stars),
//    no per-frame allocation; 20/30/30/60fps timer by quality, repaints only this editor's background layer
//    (paint() draws animation first; panels/browser/controls paint over it,
//     so text and controls are never obscured)
//  - "200 billion stars" = an endless seeded starfield: stars recycle
//    forever from a fixed seed, it is not 200 billion particles.
//  - Off = animation timer stopped = zero animation CPU.
void InfiniteGalaxiesEditor::updateAnimation()
{
    starButton.setButtonText (juce::String::fromUTF8 (
        proc.animationEnabled ? "\xe2\x98\x85" : "\xe2\x98\x86")); // filled / hollow star
    if (proc.animationEnabled)
    {
        static const int fps[4] { 20, 30, 30, 60 };   // Animation Quality tiers
        animTimer.startTimerHz (fps[juce::jlimit (0, 3, proc.animationQuality.load())]);
    }
    else
        animTimer.stopTimer();
    repaint();
}

void InfiniteGalaxiesEditor::showOptionsMenu()
{
    static const char* styleNames[] = { "Starfield Flow", "Water Ripple",
                                        "Nebula Drift", "Galaxy Spiral",
                                        "Aurora Waves" };
    static const char* qualityNames[] = { "Low", "Medium", "High", "Ultra" };
    juce::PopupMenu menu;

    juce::PopupMenu performance;
    performance.addItem (100, "Battery Saver (Synth Low, Animations Off)");
    performance.addItem (101, "Balanced (Synth Medium, Animation Medium)");
    performance.addItem (102, "Max Quality (Synth Ultra, Animation Ultra)");
    menu.addSubMenu ("Performance", performance);

    juce::PopupMenu synthQuality;
    for (int i = 0; i < 4; ++i)
        synthQuality.addItem (110 + i, qualityNames[i], true,
                              proc.synthQuality.load() == i);
    menu.addSubMenu ("Synth Quality", synthQuality);

    menu.addSeparator();
    menu.addItem (1, "Animations On", true, proc.animationEnabled);

    juce::PopupMenu styles;
    for (int i = 0; i < 5; ++i)
        styles.addItem (10 + i, styleNames[i], true, proc.animationStyle == i);
    menu.addSubMenu ("Animation Style", styles);

    juce::PopupMenu animQuality;
    for (int i = 0; i < 4; ++i)
        animQuality.addItem (120 + i, qualityNames[i], true,
                             proc.animationQuality.load() == i);
    menu.addSubMenu ("Animation Quality", animQuality);

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&optionsButton),
        [this] (int result)
        {
            if (result == 1)
                proc.animationEnabled = ! proc.animationEnabled;
            else if (result >= 10 && result < 15)
            {
                proc.animationStyle = result - 10;
                proc.animationEnabled = true;      // explicit user choice
            }
            else if (result == 100)                // Battery Saver
            {
                proc.synthQuality.store (0);
                proc.animationQuality.store (0);
                proc.animationEnabled = false;
            }
            else if (result == 101)                // Balanced
            {
                proc.synthQuality.store (1);
                proc.animationQuality.store (1);
                proc.animationEnabled = true;
            }
            else if (result == 102)                // Max Quality
            {
                proc.synthQuality.store (3);
                proc.animationQuality.store (3);
                proc.animationEnabled = true;
            }
            else if (result >= 110 && result < 114)
                proc.synthQuality.store (result - 110);
            else if (result >= 120 && result < 124)
                proc.animationQuality.store (result - 120);  // does not auto-enable
            else
                return;
            updateAnimation();
        });
}

void InfiniteGalaxiesEditor::paintAnimation (juce::Graphics& g,
                                             juce::Rectangle<float> bounds)
{
    const float t = (float) (juce::Time::currentTimeMillis() % 3600000) * 0.001f;
    const int aq = juce::jlimit (0, 3, proc.animationQuality.load());
    static const int starCounts[4]   { 120, 260, 500, 900 };
    static const int spiralCounts[4] { 160, 340, 600, 1000 };
    static const int rippleRings[4]  { 4, 7, 10, 14 };
    static const int nebulaClouds[4] { 3, 6, 9, 12 };
    static const int auroraBands[4]  { 2, 4, 6, 8 };
    const float w = bounds.getWidth(), h = bounds.getHeight();
    const auto centre = bounds.getCentre();
    auto hash = [] (uint32_t x)
    {
        x ^= x << 13; x ^= x >> 17; x ^= x << 5; return x;
    };

    switch (proc.animationStyle)
    {
        case 1: // Water Ripple: one huge ripple spreading from the centre,
                // behind the browser/controls (background skin only).
        {
            for (int ring = 0; ring < rippleRings[aq]; ++ring)
            {
                const float phase = std::fmod (t * 0.14f + (float) ring / (float) rippleRings[aq], 1.0f);
                const float radius = phase * juce::jmax (w, h) * 0.85f;
                const float alpha = (1.0f - phase) * 0.30f;
                g.setColour (glowBlue.withAlpha (alpha));
                g.drawEllipse (centre.x - radius, centre.y - radius * 0.62f,
                               radius * 2.0f, radius * 1.24f, 2.2f);
                g.setColour (juce::Colours::white.withAlpha (alpha * 0.45f));
                g.drawEllipse (centre.x - radius * 0.97f, centre.y - radius * 0.60f,
                               radius * 1.94f, radius * 1.20f, 1.0f);
            }
            break;
        }
        case 2: // Nebula Drift: slow coloured clouds crossing the sky.
        {
            for (int i = 0; i < nebulaClouds[aq]; ++i)
            {
                const float speed = 6.0f + (float) i * 3.0f;
                const float x = std::fmod ((float) hash ((uint32_t) i * 977u) / 4294967295.0f * w
                                           + t * speed, w + 500.0f) - 250.0f;
                const float y = h * (0.12f + 0.15f * (float) i)
                              + std::sin (t * 0.11f + (float) i) * 26.0f;
                const float r = 190.0f + (float) i * 45.0f;
                const auto col = (i % 3 == 0 ? glowRed : i % 3 == 1 ? glowBlue
                                  : juce::Colour (0xff8a4dff));
                g.setGradientFill (juce::ColourGradient (col.withAlpha (0.16f), x, y,
                                                         juce::Colours::transparentBlack,
                                                         x + r, y + r, true));
                g.fillEllipse (x - r, y - r, r * 2.0f, r * 2.0f);
            }
            break;
        }
        case 3: // Galaxy Spiral: rotating two-arm spiral of seeded stars.
        {
            for (int i = 0; i < spiralCounts[aq]; ++i)
            {
                const uint32_t s1 = hash ((uint32_t) i * 2654435761u);
                const float arm = (float) (i % 2) * juce::MathConstants<float>::pi;
                const float dist = (float) (s1 % 1000) / 1000.0f;
                const float angle = arm + dist * 4.6f + t * 0.07f
                                  + ((float) (hash (s1) % 100) / 100.0f - 0.5f) * 0.35f;
                const float radius = dist * juce::jmin (w, h) * 0.62f;
                const float x = centre.x + std::cos (angle) * radius * 1.45f;
                const float y = centre.y + std::sin (angle) * radius * 0.72f;
                const float tw = 0.35f + 0.65f * std::abs (std::sin (t * 1.7f + (float) i));
                g.setColour (((i % 7 == 0) ? glowRed : (i % 3 == 0) ? glowBlue
                              : juce::Colours::white).withAlpha (0.55f * tw));
                const float sz = 1.2f + dist * 2.0f;
                g.fillEllipse (x, y, sz, sz);
            }
            break;
        }
        case 4: // Aurora Waves: flowing light curtains.
        {
            for (int band = 0; band < auroraBands[aq]; ++band)
            {
                juce::Path path;
                const float baseY = h * (0.14f + 0.13f * (float) band);
                for (float x = 0.0f; x <= w; x += 18.0f)
                {
                    const float y = baseY
                        + std::sin (x * 0.006f + t * 0.55f + (float) band * 1.7f) * 42.0f
                        + std::sin (x * 0.017f - t * 0.32f) * 16.0f;
                    if (x == 0.0f) path.startNewSubPath (x, y);
                    else           path.lineTo (x, y);
                }
                const auto col = band % 2 == 0 ? juce::Colour (0xff2effa8) : glowBlue;
                g.setColour (col.withAlpha (0.20f));
                g.strokePath (path, juce::PathStrokeType (26.0f));
                g.setColour (col.withAlpha (0.35f));
                g.strokePath (path, juce::PathStrokeType (3.0f));
            }
            break;
        }
        default: // 0 Starfield Flow: endless seeded stars streaming past.
        {
            for (int i = 0; i < starCounts[aq]; ++i)
            {
                const uint32_t s1 = hash ((uint32_t) i * 2246822519u + 3266489917u);
                const float depth = 0.25f + (float) (s1 % 100) / 100.0f; // parallax
                float x = (float) (hash (s1) % 10000) / 10000.0f * w
                        - std::fmod (t * 26.0f * depth, w + 40.0f);
                if (x < -20.0f) x += w + 40.0f;
                const float y = (float) (hash (s1 ^ 0x9e3779b9u) % 10000) / 10000.0f * h
                              + std::sin (t * 0.6f + (float) i) * 3.0f;
                const float tw = 0.4f + 0.6f * std::abs (std::sin (t * 2.1f + (float) i * 1.37f));
                g.setColour (((i % 9 == 0) ? glowRed : (i % 4 == 0) ? glowBlue
                              : juce::Colours::white).withAlpha (0.75f * tw * depth));
                const float sz = 0.9f + depth * 2.2f;
                g.fillEllipse (x, y, sz, sz);
                if (depth > 0.95f) // bright stars get a short flow streak
                    g.drawLine (x, y + sz * 0.5f, x + 14.0f, y + sz * 0.5f, 1.0f);
            }
            break;
        }
    }
}

juce::AudioProcessorEditor* InfiniteGalaxiesProcessor::createEditor()
{
    return new InfiniteGalaxiesEditor (*this);
}

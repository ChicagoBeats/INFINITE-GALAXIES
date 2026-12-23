#include <JuceHeader.h>
#include "Screens.h"
#include "Library.h"
#include "OneShots.h"

// The sound chosen in the browser. Written by the message thread, copied by voices.
struct Current
{
    juce::SpinLock lock; lib::Item item; float gain = 1.0f;
    std::atomic<bool> fresh { false }; int cat = 0; int64_t index = 0; juce::String galaxy; uint32_t seed = 0;
    void set (lib::Item it)
    {
        Engine e; e.start (it.patch, 60, 22050.0); float peak = 0;
        for (int i = 0; i < 11025 && ! e.done(); ++i) peak = juce::jmax (peak, std::abs (e.next()));
        const float g = peak > 0.0f && peak < 0.08f ? juce::jmin (20.0f, 0.12f / peak) : 1.0f;
        const juce::SpinLock::ScopedLockType l (lock); std::swap (item, it); gain = g; fresh = true;
    }
    void choose (int c, int64_t i) { cat = c; index = i; galaxy = {}; seed = 0; set (lib::get (c, i)); }
    bool chooseGalaxy (const juce::String& text)
    { lib::Item it; if (! lib::galaxy (text.toStdString(), it)) return false; galaxy = text; seed = 0; set (it); return true; }
    void randomize (uint32_t s)
    { lib::Item it; if (galaxy.isEmpty()) it = lib::get (cat, index); else lib::galaxy (galaxy.toStdString(), it); seed = s; set (lib::vary (it, s)); }
};
static const int numScreens = (int) (sizeof (screens) / sizeof (screens[0]));

struct Sound : juce::SynthesiserSound { bool appliesToNote (int) override { return true; } bool appliesToChannel (int) override { return true; } };

constexpr int NP = 14;
struct Design
{
    juce::SpinLock lock; float v[128][NP] = {}; bool on[128] = {};
    void get (int s, Current& c, float* out)
    {
        const juce::SpinLock::ScopedLockType a (lock);
        if (c.fresh.exchange (false)) on[0] = false;
        if (on[s]) { std::copy (v[s], v[s] + NP, out); return; }
        Patch p = patches[s]; float rv = 0.18f, ch = 0.25f, dl = 0;
        if (s == 0) { const juce::SpinLock::ScopedLockType b (c.lock); p = c.item.patch; rv = c.item.reverb; ch = c.item.chorus; dl = c.item.delay; }
        const float d[NP] = { (float) p.engine, p.detune, p.cutoff, p.res, p.env, p.a, p.d, p.s, p.r, p.mod, rv, ch, dl, 1.0f };
        std::copy (d, d + NP, out);
    }
    void set (int s, int i, float x, Current& c)
    {
        float now[NP]; get (s, c, now); now[i] = x;
        const juce::SpinLock::ScopedLockType a (lock); std::copy (now, now + NP, v[s]); on[s] = true;
    }
    void reset (int s) { const juce::SpinLock::ScopedLockType a (lock); on[s] = false; }
};

struct Voice : juce::SynthesiserVoice
{
    std::atomic<int>& screen; Current& cur; Design& ds; float gain = 1; Engine e; float vel = 0;
    Voice (std::atomic<int>& s, Current& c, Design& d) : screen (s), cur (c), ds (d) {}
    bool canPlaySound (juce::SynthesiserSound*) override { return true; }
    void startNote (int note, float v, juce::SynthesiserSound*, int) override { vel = v; const int s = screen.load(); float x[NP]; ds.get (s, cur, x); gain = x[13]; if (s == 0) { const juce::SpinLock::ScopedLockType l (cur.lock); gain *= cur.gain; } e.bright = 0.6f + 0.6f * v; e.start ({ (int) x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], x[8], x[9] }, note, getSampleRate()); }
    void stopNote (float, bool tail) override { if (tail) e.release(); else clearCurrentNote(); }
    void pitchWheelMoved (int) override {}
    void controllerMoved (int, int) override {}
    void renderNextBlock (juce::AudioBuffer<float>& out, int start, int num) override
    {
        for (int i = start; i < start + num && isVoiceActive(); ++i)
        {
            const float x = vel * gain * e.next();
            for (int c = 0; c < out.getNumChannels(); ++c) out.addSample (c, i, x);
            if (e.done()) clearCurrentNote();
        }
    }
};

struct Processor : juce::AudioProcessor
{
    ShotPlayer shots; std::atomic<int> screen { 0 }; Current cur; Design design; juce::Reverb verb; juce::dsp::Chorus<float> chorus; juce::AudioBuffer<float> echo; int echoPos = 0; int scale = 50; juce::Synthesiser synth; juce::MidiKeyboardState keys;
    Processor() : AudioProcessor (BusesProperties().withOutput ("Out", juce::AudioChannelSet::stereo()))
    { cur.choose (0, 7); synth.addSound (new Sound()); for (int i = 0; i < 16; ++i) synth.addVoice (new Voice (screen, cur, design)); }
    void prepareToPlay (double rate, int) override { synth.setCurrentPlaybackSampleRate (rate); keys.reset(); verb.setSampleRate (rate); chorus.prepare ({ rate, 8192, 2 }); echo.setSize (2, (int) (rate * 0.375)); echo.clear(); echoPos = 0; }
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& l) const override { return l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo(); }
    void processBlock (juce::AudioBuffer<float>& a, juce::MidiBuffer& m) override
    { juce::ScopedNoDenormals d; a.clear(); keys.processNextMidiBuffer (m, 0, a.getNumSamples(), true); synth.renderNextBlock (a, m, 0, a.getNumSamples()); effects (a); shots.render (a, m, getSampleRate()); }
    void effects (juce::AudioBuffer<float>& a)
    {
        float x[NP]; design.get (screen.load(), cur, x); const float rv = x[10], ch = x[11], dl = x[12];
        chorus.setRate (0.6f); chorus.setDepth (0.25f); chorus.setCentreDelay (12.0f); chorus.setMix (ch * 0.7f);
        juce::dsp::AudioBlock<float> block (a); chorus.process (juce::dsp::ProcessContextReplacing<float> (block));
        for (int i = 0; i < a.getNumSamples(); ++i)
        {
            for (int c = 0; c < 2; ++c) { const float d = echo.getSample (c, echoPos); echo.setSample (c, echoPos, a.getSample (c, i) + d * 0.35f); a.addSample (c, i, d * dl); }
            if (++echoPos >= echo.getNumSamples()) echoPos = 0;
        }
        juce::Reverb::Parameters p; p.roomSize = 0.82f; p.damping = 0.4f; p.width = 1.0f; p.wetLevel = rv * 0.6f; p.dryLevel = 0.8f; verb.setParameters (p);
        verb.processStereo (a.getWritePointer (0), a.getWritePointer (1), a.getNumSamples());
        for (int c = 0; c < 2; ++c) { auto* x = a.getWritePointer (c); for (int i = 0; i < a.getNumSamples(); ++i) x[i] = std::tanh (x[i]); }
    }
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Infinite Galaxies"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 5.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock& d) override
    { juce::MemoryOutputStream s (d, false); s.writeInt (screen.load()); s.writeInt (scale); s.writeInt (cur.cat); s.writeInt64 (cur.index); s.writeString (cur.galaxy); s.writeInt ((int) cur.seed);
      for (int i = 0; i < numScreens; ++i) if (design.on[i]) { s.writeInt (i); for (float x : design.v[i]) s.writeFloat (x); }
      s.writeInt (-1); s.writeString (shots.path); s.writeFloat (shots.shotVolume.load()); s.writeFloat (shots.synthVolume.load()); }
    void setStateInformation (const void* data, int size) override
    {
        if (size < 20) return; juce::MemoryInputStream s (data, (size_t) size, false);
        screen = juce::jlimit (0, numScreens - 1, s.readInt()); scale = juce::jlimit (30, 100, s.readInt());
        const int c = s.readInt(); const auto i = s.readInt64(); cur.choose (c, i);
        const auto g = s.readString(); if (g.isNotEmpty()) cur.chooseGalaxy (g);
        const auto v = (uint32_t) s.readInt(); if (v != 0) cur.randomize (v);
        cur.fresh = false; for (int i = 0; i < 128; ++i) design.reset (i);
        while (! s.isExhausted()) { const int raw = s.readInt();
            if (raw == -1) { const juce::File f (s.readString()); shots.shotVolume = s.readFloat(); shots.synthVolume = s.readFloat(); if (f.existsAsFile()) shots.load (f); else shots.clear(); break; }
            const int i = juce::jlimit (0, numScreens - 1, raw); for (float& x : design.v[i]) x = s.readFloat(); design.on[i] = true; }
    }
};

// shows the small up/down stepper arrows on the browser scrollbars
struct ArrowScroll : juce::LookAndFeel_V4 { bool areScrollbarButtonsVisible() override { return true; } };
struct List : juce::ListBoxModel
{
    juce::StringArray items; int chosen = -1, rowH = 16; std::function<void (int)> onPick;
    int getNumRows() override { return items.size(); }
    void paintListBoxItem (int r, juce::Graphics& g, int w, int h, bool) override
    { if (r == chosen) g.fillAll (juce::Colour (0xff1747d0)); g.setColour (juce::Colours::white); g.setFont (h * 0.75f); g.drawText (items[r], 4, 0, w - 4, h, juce::Justification::centredLeft); }
    void listBoxItemClicked (int r, const juce::MouseEvent&) override { if (onPick) onPick (r); }
};

struct Panel : juce::Component, juce::Timer
{
    Processor& p; juce::Slider k[NP]; juce::Label n[NP]; juce::TextButton undo { "Reset this interface" };
    Panel (Processor& o) : p (o)
    {
        const char* names[NP] = { "Wave", "Detune", "Cutoff", "Resonance", "Filter env", "Attack", "Decay", "Sustain", "Release", "Shape", "Reverb", "Chorus", "Delay", "Volume" };
        const double lo[NP] = { 0, 0, 60, 0, 0, 0, 0.01, 0, 0.01, 0, 0, 0, 0, 0 }, hi[NP] = { 7, 0.05, 12000, 0.95, 1, 3, 4, 1, 5, 10, 1, 1, 1, 2 };
        for (int i = 0; i < NP; ++i)
        {
            k[i].setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag); k[i].setTextBoxStyle (juce::Slider::TextBoxBelow, true, 64, 14);
            k[i].setRange (lo[i], hi[i], i == 0 ? 1.0 : 0.001);
            if (i == 0) k[i].textFromValueFunction = [] (double v) { const char* w[] = { "Analog", "Supersaw", "FM", "Wavetable", "Acid", "Drums", "String", "Vocal" }; return juce::String (w[juce::jlimit (0, 7, (int) v)]); };
            if (i == 2 || i == 5 || i == 6 || i == 8) k[i].setSkewFactorFromMidPoint (i == 2 ? 1500.0 : 0.5);
            k[i].onValueChange = [this, i] { p.design.set (p.screen.load(), i, (float) k[i].getValue(), p.cur); };
            n[i].setText (names[i], juce::dontSendNotification); n[i].setJustificationType (juce::Justification::centred);
            addAndMakeVisible (k[i]); addAndMakeVisible (n[i]);
        }
        undo.onClick = [this] { p.design.reset (p.screen.load()); refresh(); };
        addAndMakeVisible (undo); startTimerHz (4);
    }
    void refresh() { float x[NP]; p.design.get (p.screen.load(), p.cur, x); for (int i = 0; i < NP; ++i) k[i].setValue (x[i], juce::dontSendNotification); }
    void timerCallback() override { if (isVisible() && ! isMouseButtonDown (true)) refresh(); }
    void paint (juce::Graphics& g) override { g.fillAll (juce::Colour (0xf006122b)); }
    void resized() override
    {
        auto r = getLocalBounds().reduced (4); undo.setBounds (r.removeFromBottom (22));
        const int w = r.getWidth() / 7, h = r.getHeight() / 2;
        for (int i = 0; i < NP; ++i) { juce::Rectangle<int> c (r.getX() + (i % 7) * w, r.getY() + (i / 7) * h, w, h); n[i].setBounds (c.removeFromTop (14)); k[i].setBounds (c); }
    }
};

struct Editor : juce::AudioProcessorEditor
{
    ArrowScroll arrows; List cats, names; juce::ListBox catBox, nameBox; juce::Array<int> shown;
    static constexpr int pageSize = 500;
    juce::TextButton prevPage { "< Page" }, nextPage { "Page >" }; juce::TextEditor number; juce::TextButton rnd { "RND" };
    int category = 0; int64_t first = 0;
    void showPage (int c, int64_t start)
    {
        const auto& k = lib::cats()[(size_t) c]; category = c; cats.chosen = c;
        first = juce::jlimit<int64_t> (0, k.count - 1, start); first -= first % pageSize;
        names.items.clear(); names.chosen = -1;
        for (int64_t i = first; i < juce::jmin (k.count, first + pageSize); ++i)
        {
            if (c == p.cur.cat && i == p.cur.index && p.cur.galaxy.isEmpty()) names.chosen = names.items.size();
            names.items.add (juce::String::fromUTF8 (lib::get (c, i).name.c_str()));
        }
        const juce::String total = k.kind == lib::Galaxy ? juce::String ("100 quintillion") : juce::String ((juce::int64) k.count);
        number.setTextToShowWhenEmpty ("Preset number, 1 to " + total, juce::Colours::grey);
        catBox.repaint(); nameBox.updateContent(); nameBox.scrollToEnsureRowIsOnscreen (juce::jmax (0, names.chosen)); nameBox.repaint();
    }
    void pickPreset (int c, int64_t i)
    {
        const auto n = lib::cats()[(size_t) c].count; i = (i % n + n) % n;
        p.cur.choose (c, i); showPage (c, i); catBox.scrollToEnsureRowIsOnscreen (c);
    }
    void randomPreset()   // the dice
    {
        auto& r = juce::Random::getSystemRandom(); const int c = r.nextInt ((int) lib::cats().size());
        pickPreset (c, (int64_t) ((uint64_t) r.nextInt64() % (uint64_t) lib::cats()[(size_t) c].count));
    }
    void goToNumber()
    {
        const auto t = number.getText().retainCharacters ("0123456789");
        if (t.isEmpty()) return;
        if (lib::cats()[(size_t) category].kind == lib::Galaxy) { p.cur.chooseGalaxy (t); p.cur.cat = category; return; }
        const auto n = juce::jlimit<juce::int64> (1, lib::cats()[(size_t) category].count, t.getLargeIntValue()) - 1;
        p.cur.choose (category, n); showPage (category, n);
    }
    Processor& p; Panel panel; juce::TextButton design { "Sound design" }; juce::TextButton shotsButton { "User One Shots" }; ShotBrowser browser; juce::ComboBox pick, size; juce::Image art; int held = -1;
    Editor (Processor& o) : AudioProcessorEditor (o), p (o), panel (o), browser (o.shots)
    {
        design.setClickingTogglesState (true); addAndMakeVisible (design); addChildComponent (panel);
        addAndMakeVisible (shotsButton); addChildComponent (browser); shotsButton.onClick = [this] { toggleShots(); };
        design.onClick = [this] { panel.setVisible (design.getToggleState()); panel.refresh(); panel.toFront (false); };
        for (int i = 0; i < numScreens; ++i) pick.addItem (screens[i].name, i + 1);
        for (int s : { 40, 50, 60, 75, 100 }) size.addItem (juce::String (s) + "%", s);
        pick.setSelectedId (p.screen + 1, juce::dontSendNotification); size.setSelectedId (p.scale, juce::dontSendNotification);
        pick.onChange = [this] { release(); p.screen = pick.getSelectedId() - 1; load(); resized(); panel.refresh(); };
        for (auto& k : lib::cats()) cats.items.add (juce::String::fromUTF8 (k.name.c_str()));
        cats.onPick = [this] (int r) { showPage (r, 0); };
        names.onPick = [this] (int r) { p.cur.choose (category, first + r); names.chosen = r; nameBox.repaint(); };
        prevPage.onClick = [this] { showPage (category, first - pageSize); };
        nextPage.onClick = [this] { showPage (category, first + pageSize); };
        number.setInputRestrictions (27, "0123456789,"); number.onReturnKey = [this] { goToNumber(); };
        addChildComponent (prevPage); addChildComponent (nextPage); addChildComponent (number); addChildComponent (rnd);
        rnd.onClick = [this] { p.cur.randomize ((uint32_t) juce::Random::getSystemRandom().nextInt() | 1u); release(); p.keys.noteOn (1, held = 60, 0.8f); juce::Component::SafePointer<Editor> me (this); juce::Timer::callAfterDelay (700, [me] { if (me != nullptr) me->release(); }); };
        catBox.setModel (&cats); nameBox.setModel (&names);
        for (auto* b : { &catBox, &nameBox }) { b->setColour (juce::ListBox::backgroundColourId, juce::Colour (0xee06122b)); b->setLookAndFeel (&arrows); addChildComponent (b); }
        showPage (p.cur.cat, p.cur.index);
        size.onChange = [this] { p.scale = size.getSelectedId(); fit(); };
        addAndMakeVisible (pick); addAndMakeVisible (size); load(); fit();
    }
    ~Editor() override { release(); catBox.setLookAndFeel (nullptr); nameBox.setLookAndFeel (nullptr); }
    void fit() { setSize (1448 * p.scale / 100, 1086 * p.scale / 100 + 28); }
    void toggleShots() { release(); browser.setVisible (! browser.isVisible()); if (browser.isVisible()) { browser.open(); browser.toFront (false); } }
    void load()
    {
        const auto name = juce::String::formatted ("s%02d_jpg", p.screen.load()); int n = 0;
        if (auto* d = BinaryData::getNamedResource (name.toRawUTF8(), n)) art = juce::ImageFileFormat::loadFrom (d, (size_t) n);
        repaint();
    }
    juce::Rectangle<float> artArea() const
    { return juce::RectanglePlacement (juce::RectanglePlacement::centred).appliedTo (art.getBounds().toFloat(), getLocalBounds().withTrimmedTop (28).toFloat()); }
    void paint (juce::Graphics& g) override { g.fillAll (juce::Colours::black); g.setImageResamplingQuality (juce::Graphics::highResamplingQuality); g.drawImage (art, artArea()); }
    void resized() override { pick.setBounds (2, 2, getWidth() - 322, 24); shotsButton.setBounds (getWidth() - 316, 2, 112, 24); browser.setBounds (getLocalBounds().withTrimmedTop (28)); design.setBounds (getWidth() - 200, 2, 108, 24);
        const auto a = artArea(); const int keysTop = (int) (a.getY() + a.getHeight() * screens[p.screen.load()].top), ph = juce::jmin (210, keysTop - 30);
        panel.setBounds (0, keysTop - ph, getWidth(), ph); size.setBounds (getWidth() - 90, 2, 88, 24); placeBrowser(); }
    void placeBrowser()
    {
        const auto r = artArea(); const float k = r.getWidth() / 1448.0f;
        auto at = [&] (int x, int y, int w, int h) { return juce::Rectangle<float> (r.getX() + x * k, r.getY() + y * k, w * k, h * k).toNearestInt(); };
        catBox.setBounds (at (452, 270, 233, 275)); nameBox.setBounds (at (698, 270, 300, 275));
        catBox.setRowHeight (juce::jmax (11, (int) (26 * k))); nameBox.setRowHeight (catBox.getRowHeight());
        for (auto* b : { &catBox, &nameBox }) b->getViewport()->setScrollBarThickness (juce::jmax (10, (int) (14 * k)));
        prevPage.setBounds (at (452, 547, 116, 36)); nextPage.setBounds (at (569, 547, 116, 36)); number.setBounds (at (698, 547, 300, 36)); rnd.setBounds (at (1300, 702, 70, 52));
        for (auto* c : std::initializer_list<juce::Component*> { &catBox, &nameBox, &prevPage, &nextPage, &number, &rnd }) c->setVisible (p.screen == 0);
    }
    int noteAt (juce::Point<float> pt) const
    {
        const auto& s = screens[p.screen.load()]; const auto r = artArea();
        const float x = ((pt.x - r.getX()) / r.getWidth() - s.x0) / (s.x1 - s.x0);
        const float y = ((pt.y - r.getY()) / r.getHeight() - s.top) / (s.bottom - s.top);
        if (x < 0 || x >= 1 || y < 0 || y > 1) return -1;
        const float pos = x * s.whites; const int i = (int) pos, k = i % 7; const float f = pos - i;
        const int semi[] = { 0, 2, 4, 5, 7, 9, 11 }; int note = 36 + 12 * (i / 7) + semi[k];
        if (y < 0.62f) { if (f > 0.65f && k != 2 && k != 6) ++note; else if (f < 0.35f && k != 0 && k != 3) --note; }
        return note;
    }
    void release() { if (held >= 0) p.keys.noteOff (1, held, 0.0f); held = -1; }
    void press (const juce::MouseEvent& e) { const int n = noteAt (e.position); if (n == held) return; release(); if (n >= 0) p.keys.noteOn (1, held = n, 0.8f); }
    void mouseDown (const juce::MouseEvent& e) override
    {
        const auto r = artArea(); const float x = (e.position.x - r.getX()) * 1448.0f / r.getWidth(), y = (e.position.y - r.getY()) * 1448.0f / r.getWidth();
        if (p.screen == 0 && y >= 18 && y < 63 && x >= 752 && x < 870)
        { if (x < 792) pickPreset (p.cur.cat, p.cur.index - 1); else if (x < 832) pickPreset (p.cur.cat, p.cur.index + 1); else randomPreset(); return; }
        if (p.screen == 0 && y >= 16 && y < 76 && x >= 1218 && x < 1266) { toggleShots(); return; }   // ARP
        if (juce::String (screens[p.screen.load()].name) == "ONE SHOTS")
        {   // ARP, WAV Files and Load open the one-shot browser
            const float u = (e.position.x - r.getX()) / r.getWidth() * 1536.0f, v = (e.position.y - r.getY()) / r.getHeight() * 1024.0f;
            if ((u >= 1311 && u < 1372 && v >= 20 && v < 78) || (u >= 137 && u < 238 && v >= 163 && v < 196) || (u >= 27 && u < 192 && v >= 609 && v < 643)) { toggleShots(); return; }
        }
        press (e);
    }
    void mouseDrag (const juce::MouseEvent& e) override { press (e); }
    void mouseUp (const juce::MouseEvent&) override { release(); }
};
juce::AudioProcessorEditor* Processor::createEditor() { return new Editor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Processor(); }

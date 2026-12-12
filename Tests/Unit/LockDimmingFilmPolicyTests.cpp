#include <juce_core/juce_core.h>

#include "GUI/Helpers/LockDimmingFilm.h"
#include "GUI/Helpers/LockDimmingFilmPolicy.h"
#include "GUI/Skins/Skin.h"
#include "Shared/Definitions/MatrixDeviceTypes.h"
#include "Shared/Definitions/PluginDisplayNames.h"

namespace
{
    bool isAlertInk(juce::Colour colour)
    {
        const auto red = colour.getRed();
        // Include the darker settled red (flash darkened toward black).
        return colour.getAlpha() > 140
            && red > 100
            && red > colour.getGreen() * 2
            && red > colour.getBlue() * 2;
    }

    int countAlertInk(const juce::Image& frame, juce::Rectangle<int> area)
    {
        int count = 0;
        const juce::Image::BitmapData pixels(frame, juce::Image::BitmapData::readOnly);
        const auto bounds = area.getIntersection(frame.getBounds());

        for (int y = bounds.getY(); y < bounds.getBottom(); ++y)
            for (int x = bounds.getX(); x < bounds.getRight(); ++x)
                if (isAlertInk(pixels.getPixelColour(x, y)))
                    ++count;

        return count;
    }

    void paintFilm(TSS::LockDimmingFilm& film, juce::Image& frame)
    {
        juce::Graphics graphics(frame);
        film.paint(graphics);
    }
}

class LockDimmingFilmPolicyTests : public juce::UnitTest
{
public:
    LockDimmingFilmPolicyTests() : juce::UnitTest("LockDimmingFilmPolicy") {}

    void runTest() override
    {
        deviceLockNoSynthUsesHeaderFooterOnly();
        deviceLockUnsupportedUsesHeaderFooterOnly();
        deviceLockMidiUnresponsiveUsesHeaderFooterOnly();
        compareWithSupportedDeviceAddsCompareHole();
        deviceLockWinsOverCompareWithoutCompareHole();
        unlockTurnsFilmOff();
        filmHitTestBlocksOutsideHolesAndPassesInside();
        bannerKindFollowsDeviceLockMatrix();
        bannerCopyMatchesKindAndFooterGuidanceStays();
        bannerVisualDoubleFlashEntrance();
        bannerVisualAsymmetricBreath();
        entranceDoesNotStartUntilFilmIsShowing();
        bannerFilmKeepsTimerForLoopUntilHidden();
        bannerFilmDoesNotRearmForSameKindOrSkin();
        bannerFilmPaintsSettledAlertInkOutsideHoles();
    }

private:
    using Mode = TSS::LockDimmingFilmMode;
    using Type = MatrixDeviceTypes::Type;

    void deviceLockNoSynthUsesHeaderFooterOnly()
    {
        beginTest("Device lock — no synth → Header+Footer only, no COMPARE hole");
        const auto mode = TSS::resolveLockDimmingFilmMode(false, Type::kMatrix1000, false, false);
        expect(mode == Mode::kHeaderFooterOnly);
        expect(TSS::lockDimmingFilmIsActive(mode));
        expect(! TSS::lockDimmingFilmIncludesCompareHole(mode));
    }

    void deviceLockUnsupportedUsesHeaderFooterOnly()
    {
        beginTest("Device lock — unsupported Matrix member → Header+Footer only");
        const auto mode = TSS::resolveLockDimmingFilmMode(true, Type::kUnknown, false, false);
        expect(mode == Mode::kHeaderFooterOnly);
        expect(! TSS::lockDimmingFilmIncludesCompareHole(mode));
    }

    void deviceLockMidiUnresponsiveUsesHeaderFooterOnly()
    {
        beginTest("Device lock — MIDI unresponsive → Header+Footer only");
        const auto mode = TSS::resolveLockDimmingFilmMode(true, Type::kMatrix1000, false, true);
        expect(mode == Mode::kHeaderFooterOnly);
        expect(! TSS::lockDimmingFilmIncludesCompareHole(mode));
    }

    void compareWithSupportedDeviceAddsCompareHole()
    {
        beginTest("Compare + device OK → Header+Footer+COMPARE hole");
        const auto mode = TSS::resolveLockDimmingFilmMode(true, Type::kMatrix1000, true, false);
        expect(mode == Mode::kHeaderFooterCompare);
        expect(TSS::lockDimmingFilmIsActive(mode));
        expect(TSS::lockDimmingFilmIncludesCompareHole(mode));
    }

    void deviceLockWinsOverCompareWithoutCompareHole()
    {
        beginTest("Device lock + Compare → device wins, no COMPARE hole");
        const auto mode = TSS::resolveLockDimmingFilmMode(false, Type::kMatrix1000, true, false);
        expect(mode == Mode::kHeaderFooterOnly);
        expect(! TSS::lockDimmingFilmIncludesCompareHole(mode));

        const auto unsupportedWithCompare =
            TSS::resolveLockDimmingFilmMode(true, Type::kUnknown, true, false);
        expect(unsupportedWithCompare == Mode::kHeaderFooterOnly);
        expect(! TSS::lockDimmingFilmIncludesCompareHole(unsupportedWithCompare));

        const auto unresponsiveWithCompare =
            TSS::resolveLockDimmingFilmMode(true, Type::kMatrix1000, true, true);
        expect(unresponsiveWithCompare == Mode::kHeaderFooterOnly);
        expect(! TSS::lockDimmingFilmIncludesCompareHole(unresponsiveWithCompare));
    }

    void unlockTurnsFilmOff()
    {
        beginTest("Unlock — device OK, Compare off → film off");
        const auto mode = TSS::resolveLockDimmingFilmMode(true, Type::kMatrix1000, false, false);
        expect(mode == Mode::kOff);
        expect(! TSS::lockDimmingFilmIsActive(mode));
        expect(! TSS::lockDimmingFilmIncludesCompareHole(mode));
    }

    void filmHitTestBlocksOutsideHolesAndPassesInside()
    {
        beginTest("Film hit-test — block outside holes, pass through inside");
        const std::vector<juce::Rectangle<int>> holes {
            { 0, 0, 100, 20 },
            { 0, 200, 100, 20 },
            { 40, 100, 20, 10 }
        };

        expect(! TSS::lockDimmingFilmBlocksPoint(holes, 10, 10));   // header hole
        expect(! TSS::lockDimmingFilmBlocksPoint(holes, 50, 105));  // COMPARE hole
        expect(TSS::lockDimmingFilmBlocksPoint(holes, 50, 80));     // body under film
        expect(TSS::lockDimmingFilmBlocksPoint({}, 0, 0));          // no holes → full block
    }

    void bannerKindFollowsDeviceLockMatrix()
    {
        beginTest("Banner kind - disconnect, unresponsive, unsupported, Compare, healthy");

        using Kind = TSS::LockDimmingBannerKind;

        expect(TSS::resolveLockDimmingBannerKind(false, Type::kMatrix1000, false, false) == Kind::kNotConnected);
        expect(TSS::resolveLockDimmingBannerKind(false, Type::kUnknown, true, true) == Kind::kNotConnected);
        expect(TSS::resolveLockDimmingBannerKind(false, Type::kMatrix6, false, true) == Kind::kNotConnected);

        expect(TSS::resolveLockDimmingBannerKind(true, Type::kMatrix1000, false, true) == Kind::kNotResponding);
        expect(TSS::resolveLockDimmingBannerKind(true, Type::kMatrix6, true, true) == Kind::kNotResponding);
        expect(TSS::resolveLockDimmingBannerKind(true, Type::kMatrix6R, false, true) == Kind::kNotResponding);

        expect(TSS::resolveLockDimmingBannerKind(true, Type::kUnknown, false, false) == Kind::kOff);
        expect(TSS::resolveLockDimmingBannerKind(true, Type::kUnknown, true, true) == Kind::kOff);

        expect(TSS::resolveLockDimmingBannerKind(true, Type::kMatrix1000, true, false) == Kind::kOff);
        expect(TSS::resolveLockDimmingBannerKind(true, Type::kMatrix6, true, false) == Kind::kOff);
        expect(TSS::resolveLockDimmingBannerKind(true, Type::kMatrix6R, false, false) == Kind::kOff);
        expect(TSS::resolveLockDimmingBannerKind(true, Type::kMatrix1000, false, false) == Kind::kOff);
    }

    void bannerCopyMatchesKindAndFooterGuidanceStays()
    {
        beginTest("Banner copy - titles and hints; footer guidance unchanged");

        using Kind = TSS::LockDimmingBannerKind;
        const auto connected = TSS::lockDimmingBannerCopy(Kind::kNotConnected);
        const auto unresponsive = TSS::lockDimmingBannerCopy(Kind::kNotResponding);
        const auto hidden = TSS::lockDimmingBannerCopy(Kind::kOff);

        expect(juce::String(connected.title) == "SYNTH NOT CONNECTED");
        expect(juce::String(connected.hint) == "CHECK YOUR MIDI PORTS IN SETTINGS > MIDI & DEVICE");
        expect(juce::String(unresponsive.title) == "SYNTH NOT RESPONDING");
        expect(juce::String(unresponsive.hint)
               == "WAIT A FEW SECONDS - IF NEEDED, POWER-CYCLE THE SYNTH");
        expect(juce::String(connected.hint) != juce::String(unresponsive.hint));
        expect(hidden.title == nullptr);
        expect(hidden.hint == nullptr);

        expect(juce::String(PluginDisplayNames::FooterPanel::kDeviceLockGuidance)
               == "No synth detected - check MIDI cables, Settings > MIDI & DEVICE, and power-cycle your Matrix.");
        expect(juce::String(PluginDisplayNames::FooterPanel::kDeviceUnresponsiveGuidance)
               == "Synth not responding (often after heavy SysEx) - stop editing, power-cycle the Matrix, then click PANIC if needed.");
        expect(juce::String(PluginDisplayNames::FooterPanel::kDeviceNotConnectedDetail) == "NOT CONNECTED");
        expect(juce::String(PluginDisplayNames::FooterPanel::kDeviceUnknownDetail) == "UNKNOWN");
    }

    void bannerVisualDoubleFlashEntrance()
    {
        beginTest("Banner visual - intro flash then breath rise as second flash; re-arm rules");

        using Kind = TSS::LockDimmingBannerKind;
        constexpr double fadeIn = TSS::kLockDimmingBannerEntranceFadeInMs;
        constexpr double entrance = TSS::kLockDimmingBannerEntranceMs;
        constexpr double period = TSS::kLockDimmingBannerLoopPeriodMs;
        constexpr float riseEnd = TSS::kLockDimmingBannerBreathRiseFraction;

        const auto start = TSS::lockDimmingBannerEntranceVisual(0.0);
        const auto midFade = TSS::lockDimmingBannerEntranceVisual(fadeIn * 0.5);
        const auto flash1 = TSS::lockDimmingBannerEntranceVisual(fadeIn);
        const auto valley = TSS::lockDimmingBannerEntranceVisual(entrance);
        const auto flash2 = TSS::lockDimmingBannerEntranceVisual(
            entrance + period * static_cast<double>(riseEnd));

        expectWithinAbsoluteError(static_cast<double>(start.opacity), 0.0, 0.001);
        expect(midFade.opacity > 0.05f);
        expect(midFade.opacity < 0.95f);
        expectWithinAbsoluteError(static_cast<double>(flash1.vividAmount), 1.0, 0.001);
        expectWithinAbsoluteError(static_cast<double>(valley.vividAmount), 0.0, 0.001);
        expectWithinAbsoluteError(static_cast<double>(flash2.vividAmount), 1.0, 0.001);
        expect(TSS::lockDimmingBannerShouldArmEntrance(Kind::kOff, Kind::kNotConnected, false));
        expect(! TSS::lockDimmingBannerShouldArmEntrance(Kind::kNotConnected, Kind::kNotConnected, true));
        expect(TSS::lockDimmingBannerTimerShouldRun(Kind::kNotConnected));
        expect(! TSS::lockDimmingBannerTimerShouldRun(Kind::kOff));
    }

    void bannerVisualAsymmetricBreath()
    {
        beginTest("Banner visual - snappy vivid pulse then long expire");

        constexpr double entrance = TSS::kLockDimmingBannerEntranceMs;
        constexpr double period = TSS::kLockDimmingBannerLoopPeriodMs;
        constexpr float riseEnd = TSS::kLockDimmingBannerBreathRiseFraction;
        constexpr float leaveEnd = riseEnd + TSS::kLockDimmingBannerBreathLeaveVividFraction;
        constexpr float expireStart = TSS::kLockDimmingBannerBreathExpireStart;
        const auto atFloor = TSS::lockDimmingBannerEntranceVisual(entrance);
        const auto atPeak = TSS::lockDimmingBannerEntranceVisual(
            entrance + period * static_cast<double>(riseEnd));
        const auto afterLeave = TSS::lockDimmingBannerEntranceVisual(
            entrance + period * static_cast<double>(leaveEnd));
        const auto midExpire = TSS::lockDimmingBannerEntranceVisual(
            entrance + period * static_cast<double>(leaveEnd + (1.0f - leaveEnd) * 0.5f));
        const auto atEnd = TSS::lockDimmingBannerEntranceVisual(entrance + period);

        expectWithinAbsoluteError(static_cast<double>(atFloor.vividAmount), 0.0, 0.001);
        expectWithinAbsoluteError(static_cast<double>(atPeak.vividAmount), 1.0, 0.001);
        expectWithinAbsoluteError(static_cast<double>(afterLeave.vividAmount),
                                  static_cast<double>(expireStart),
                                  0.001);
        expect(midExpire.vividAmount > 0.05f);
        expect(midExpire.vividAmount < expireStart - 0.02f);
        expectWithinAbsoluteError(static_cast<double>(atEnd.vividAmount), 0.0, 0.001);
        expect(afterLeave.vividAmount > midExpire.vividAmount);
        expect(midExpire.vividAmount > atEnd.vividAmount);
    }

    void entranceDoesNotStartUntilFilmIsShowing()
    {
        beginTest("Film - entrance waits until the film is showing");

        using Kind = TSS::LockDimmingBannerKind;
        juce::Component host;
        host.setBounds(-3000, -3000, 480, 240);
        TSS::LockDimmingFilm film;
        host.addAndMakeVisible(film);
        film.setBounds(host.getLocalBounds());
        film.setBannerKind(Kind::kNotConnected);

        expect(! film.isShowing());
        expect(film.entrancePending_);
        expect(! film.isEntranceTimerRunning());

        juce::Image frame(juce::Image::ARGB, film.getWidth(), film.getHeight(), true);
        paintFilm(film, frame);
        expect(! film.isEntranceTimerRunning());
        expect(! film.entranceActive_);

        host.addToDesktop(0);
        host.setVisible(true);
        expect(film.isShowing());
        // Once the peer is showing, entrance may start from visibilityChanged
        // (Windows desktop peers) or only on the first paint (some headless peers).
        if (film.entrancePending_)
        {
            expect(! film.isEntranceTimerRunning());
            expect(! film.entranceActive_);
            paintFilm(film, frame);
        }

        expect(! film.entrancePending_);
        expect(film.isEntranceTimerRunning());
        expect(film.entranceActive_);
        host.removeFromDesktop();
    }

    void bannerFilmKeepsTimerForLoopUntilHidden()
    {
        beginTest("Film - timer keeps running for the loop; hiding or off stops it");

        using Kind = TSS::LockDimmingBannerKind;
        juce::Component host;
        host.setBounds(-3000, -3000, 480, 240);
        TSS::LockDimmingFilm film;
        host.addAndMakeVisible(film);
        film.setBounds(host.getLocalBounds());
        host.addToDesktop(0);
        host.setVisible(true);
        expect(film.isShowing());

        film.setBannerKind(Kind::kNotConnected);
        expect(film.isEntranceTimerRunning());
        film.timerCallback();
        expect(film.isEntranceTimerRunning());

        // Past entrance: loop still needs the timer.
        film.entranceStartMs_ = juce::Time::getMillisecondCounterHiRes()
            - (TSS::kLockDimmingBannerEntranceMs + TSS::kLockDimmingBannerLoopPeriodMs);
        film.timerCallback();
        expect(film.isEntranceTimerRunning());
        expect(film.entranceActive_);

        film.setBannerKind(Kind::kOff);
        expect(! film.isEntranceTimerRunning());
        film.setBannerKind(Kind::kNotResponding);
        expect(film.isEntranceTimerRunning());

        film.setVisible(false);
        expect(! film.entrancePending_);
        expect(! film.isEntranceTimerRunning());
        expect(! film.entranceActive_);

        film.setBannerKind(Kind::kNotResponding);
        expect(film.entrancePending_);
        expect(! film.isEntranceTimerRunning());
        film.setVisible(true);
        expect(film.isEntranceTimerRunning());
        host.removeFromDesktop();
    }

    void bannerFilmDoesNotRearmForSameKindOrSkin()
    {
        beginTest("Film - skin and scale changes do not restart the entrance");

        using Kind = TSS::LockDimmingBannerKind;
        const auto skin = TSS::Skin::create(TSS::Skin::ColourVariant::Black);
        const auto otherSkin = TSS::Skin::create(TSS::Skin::ColourVariant::Cream);
        juce::Component host;
        host.setBounds(-3000, -3000, 900, 400);
        TSS::LockDimmingFilm film;
        host.addAndMakeVisible(film);
        film.setBounds(host.getLocalBounds());
        host.addToDesktop(0);
        host.setVisible(true);
        expect(film.isShowing());

        film.setSkin(*skin);
        film.setUiScale(1.0f);
        film.setBannerKind(Kind::kNotConnected);
        expect(film.isEntranceTimerRunning());
        const float heightAtUnitScale = film.titleFont_.getHeight();
        expect(heightAtUnitScale > 0.0f);

        film.entranceStartMs_ = -1.0;
        film.setBannerKind(Kind::kNotConnected);
        film.setSkin(*otherSkin);
        film.setUiScale(1.5f);
        expect(juce::approximatelyEqual(film.entranceStartMs_, -1.0));
        expect(film.isEntranceTimerRunning());
        expect(juce::approximatelyEqual(film.titleFont_.getHeight(), heightAtUnitScale * 1.5f));

        film.setBannerKind(Kind::kNotResponding);
        expect(film.entranceStartMs_ >= 0.0);
        expect(film.isEntranceTimerRunning());

        host.removeFromDesktop();
    }

    void bannerFilmPaintsSettledAlertInkOutsideHoles()
    {
        beginTest("Film - settled banner paints alert ink in the body, not in holes");

        using Kind = TSS::LockDimmingBannerKind;
        constexpr int width = 1400;
        constexpr int height = 120;
        constexpr int headerBand = 40;
        constexpr int footerBand = 40;
        const auto header = juce::Rectangle<int>(0, 0, width, headerBand);
        const auto footer = juce::Rectangle<int>(0, height - footerBand, width, footerBand);
        const auto body = juce::Rectangle<int>(0, headerBand, width, height - headerBand - footerBand);

        // Cream Minimal error text is near-black; settled ink must still be alert red.
        const auto skin = TSS::Skin::create(TSS::Skin::ColourVariant::CreamMinimal);
        TSS::LockDimmingFilm film;
        film.setBounds(0, 0, width, height);
        film.setSkin(*skin);
        film.setUiScale(1.0f);
        film.setBannerKind(Kind::kNotConnected);
        expect(! film.isShowing());
        expect(! film.entranceActive_);

        // Paint at the vivid peak so alert ink is unambiguous against the grey plate border.
        film.entranceActive_ = true;
        film.entranceStartMs_ = juce::Time::getMillisecondCounterHiRes()
            - (TSS::kLockDimmingBannerEntranceMs
               + TSS::kLockDimmingBannerLoopPeriodMs
                     * static_cast<double>(TSS::kLockDimmingBannerBreathRiseFraction));

        juce::Image unclipped(juce::Image::ARGB, width, height, true);
        paintFilm(film, unclipped);
        expect(countAlertInk(unclipped, header) > 0);
        expect(countAlertInk(unclipped, footer) > 0);

        film.setHoles({ header, footer });
        juce::Image clipped(juce::Image::ARGB, width, height, true);
        paintFilm(film, clipped);
        expect(countAlertInk(clipped, body) > 0);
        expectEquals(countAlertInk(clipped, header), 0);
        expectEquals(countAlertInk(clipped, footer), 0);
    }
};

static LockDimmingFilmPolicyTests lockDimmingFilmPolicyTests;

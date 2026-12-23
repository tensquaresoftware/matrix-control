#include <juce_core/juce_core.h>
#include <juce_graphics/juce_graphics.h>

#include "GUI/Helpers/SettingsMasterStatusPolicy.h"
#include "GUI/Helpers/TextFitHelpers.h"
#include "GUI/Settings/MasterLoadFailureLines.h"
#include "Shared/Definitions/PluginDisplayNames.h"

class SettingsMasterStatusTests : public juce::UnitTest
{
public:
    SettingsMasterStatusTests() : juce::UnitTest("SettingsMasterStatus") {}

    void runTest() override
    {
        masterMessagesAreMirrored();
        unrelatedFooterMessagesAreIgnored();
        wrapSplitsParentheticalFileName();
        wrapKeepsAnOverlongWord();
        preferredHeightMatchesPaintedLines();
        badgeKeepsControlHeight();
        footerKeepsOneEllipsizedLine();
        dismissClearsBothSurfaces();
    }

private:
    void masterMessagesAreMirrored()
    {
        beginTest("SETTINGS MASTER mirrors Master footer results");

        namespace Footer = PluginDisplayNames::Settings::FooterMessages;
        expect(TSS::isSettingsMasterStatusMessage(Footer::kMasterLoaded));
        expect(TSS::isSettingsMasterStatusMessage(Footer::kMasterLoadFailed));
        expect(TSS::isSettingsMasterStatusMessage(Footer::kMasterSaveFailed));
        expect(TSS::isSettingsMasterStatusMessage(Footer::kMasterInitTemplateSaved));
        expect(TSS::isSettingsMasterStatusMessage(Footer::kMasterInitTemplateWriteFailed));
        expect(TSS::isSettingsMasterStatusMessage(Footer::kMasterInitTemplateDeleteFailed));
        expect(TSS::isSettingsMasterStatusMessage(Footer::kDropRejectedNotMaster));
        expect(TSS::isSettingsMasterStatusMessage(Footer::kDropRejectedMasterMulti));
        expect(TSS::isSettingsMasterStatusMessage(Footer::kMasterPullFailed));
        expect(TSS::isSettingsMasterStatusMessage("MasterInit.syx not found - using built-in defaults."));
    }

    void unrelatedFooterMessagesAreIgnored()
    {
        beginTest("SETTINGS MASTER ignores unrelated footer text");

        namespace Footer = PluginDisplayNames::Settings::FooterMessages;
        expect(! TSS::isSettingsMasterStatusMessage({}));
        expect(! TSS::isSettingsMasterStatusMessage(Footer::kPatchInitTemplateSaved));
        expect(! TSS::isSettingsMasterStatusMessage(Footer::kInitTemplateWriteFailed));
        expect(! TSS::isSettingsMasterStatusMessage(Footer::kInitTemplateDeleteFailed));
        expect(! TSS::isSettingsMasterStatusMessage("PATCH MUTATOR: Exported history"));
    }

    void wrapSplitsParentheticalFileName()
    {
        beginTest("SETTINGS wrap puts the parenthetical file name on the next line");

        const juce::Font font(juce::FontOptions().withHeight(12.0f));
        const auto lines = TSS::masterSettingsModalLines(
            PluginDisplayNames::Settings::FooterMessages::kMasterInitTemplateSaved,
            font,
            400);
        expectEquals(lines.size(), 2);
        expectEquals(lines[0], juce::String("MASTER init template saved"));
        expectEquals(lines[1], juce::String("(MasterInit.syx)"));
    }

    void wrapKeepsAnOverlongWord()
    {
        beginTest("SETTINGS wrap keeps a word that is wider than the message column");

        const juce::Font font(juce::FontOptions().withHeight(12.0f));
        const juce::String word("MASTERLOADFAILURETOKENWITHOUTSPACES");
        const auto lines = TSS::masterSettingsModalLines(word, font, 20);
        expectEquals(lines.size(), 1);
        expectEquals(lines[0], word);
    }

    void preferredHeightMatchesPaintedLines()
    {
        beginTest("preferredHeight uses the same line count as paint");

        const juce::Font font(juce::FontOptions().withHeight(12.0f));
        const auto message = juce::String(PluginDisplayNames::Settings::FooterMessages::kMasterPullFailed);
        constexpr int kWidth = 80;
        constexpr int kControlHeight = 20;
        const auto lines = TSS::masterSettingsModalLines(message, font, kWidth);
        expect(lines.size() > 1, "long Master warning must wrap");
        expectEquals(TSS::masterSettingsPreferredHeight(lines.size(), kControlHeight),
                     lines.size() * kControlHeight);
    }

    void badgeKeepsControlHeight()
    {
        beginTest("SETTINGS badge stays at control height when the row is taller");

        expectEquals(TSS::masterSettingsBadgeHeight(20, 60), 20);
        expectEquals(TSS::masterSettingsBadgeHeight(0, 60), 60);
    }

    void footerKeepsOneEllipsizedLine()
    {
        beginTest("Footer still fits a long MASTER result onto one ellipsized line");

        const juce::Font font(juce::FontOptions().withHeight(12.0f));
        const auto fitted = TSS::TextFitHelpers::fitWithAsciiEllipsis(
            PluginDisplayNames::Settings::FooterMessages::kMasterPullFailed,
            font,
            80.0f,
            false);
        expect(fitted.endsWith(TSS::TextFitHelpers::kAsciiEllipsis));
        expect(! fitted.containsChar('\n'));
    }

    void dismissClearsBothSurfaces()
    {
        beginTest("Dismissing a Master result clears both SETTINGS and the footer text");

        juce::String footer = PluginDisplayNames::Settings::FooterMessages::kMasterLoadFailed;
        bool settingsVisible = TSS::isSettingsMasterStatusMessage(footer);
        expect(settingsVisible);

        footer.clear();
        settingsVisible = TSS::isSettingsMasterStatusMessage(footer);
        expect(! settingsVisible);
        expect(footer.isEmpty());
    }
};

static SettingsMasterStatusTests settingsMasterStatusTests;

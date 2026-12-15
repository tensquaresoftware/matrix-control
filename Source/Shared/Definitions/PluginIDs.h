#pragma once

// PluginIDs.h
// Central file for all plugin IDs (unique identifiers) and small constexpr helpers.
// Most entries are string IDs; Settings::ScaleLevels also defines UI scale factors (float[] + lookup).

#include <array>

#include "Matrix1000Limits.h"

namespace PluginIDs
{
    namespace Settings
    {
        constexpr const char* kGuiScale = "settingsGuiScale";
        constexpr const char* kSkinVariant = "settingsSkinVariant";
        constexpr const char* kHardwareLatencyMs = "settingsHardwareLatencyMs";
        // Legacy session property — no longer used for live Init resolve (fixed app-data Init/).
        // Kept so older sessions that persist this key still load cleanly.
        constexpr const char* kInitTemplatesFolderPath = "settingsInitTemplatesFolderPath";
        constexpr const char* kTestWidget = "settingsTestWidget";
        // Persistence keys keep historical string values for session compatibility.
        constexpr const char* kComputerPatchesNamesPolicy =
            "settingsComputerPatchesNameReconciliationPolicy";
        constexpr const char* kUnsavedStatePolicy =
            "settingsUnsavedEditWarningPolicy";
        constexpr const char* kContextualHelp =
            "settingsContextualHelp";
        constexpr const char* kInfoMessage =
            "settingsInfoMessage";
        constexpr const char* kDeleteWarningPolicy =
            "settingsMutatorDeleteWarningPolicy";
        constexpr const char* kUnsavedMutationsPolicy =
            "settingsMutatorUnsavedMutationsPolicy";
        constexpr const char* kMatrix1000PatchesNamesMode =
            "settingsPatchNameDisplayMode";
        constexpr const char* kEpromType = "settingsEpromType";
        constexpr const char* kEpromTypePromptDone = "settingsEpromTypePromptDone";
        // Transient: Core requests a one-time editor prompt; editor clears after show/handle.
        constexpr const char* kEpromTypePromptPending = "settingsEpromTypePromptPending";
        constexpr const char* kPresenceCheck = "settingsPresenceCheck";
        constexpr const char* kLastSettingsTab = "settingsLastTab";
        constexpr const char* kDiagnosticLogging = "settingsDiagnosticLogging";

        namespace ComputerPatchesNamesPolicy
        {
            constexpr int kDisplaySysexNames = 1;
            constexpr int kDisplayFileNames = 2;
            constexpr int kAskOncePerLoad = 3;
            constexpr int kDefault = kDisplaySysexNames;
        }

        namespace EpromType
        {
            constexpr int kFactory = 1;
            constexpr int kGligli = 2;
            constexpr int kTauntek = 3;
            constexpr int kUntergeek = 4;
            constexpr int kUnknown = 5;
            constexpr int kDefault = kUnknown;
        }

        namespace PresenceCheck
        {
            constexpr int kOnceOnConnect = 1;
            constexpr int kEvery5s = 2;
            constexpr int kEvery15s = 3;
            constexpr int kEvery30s = 4;
            constexpr int kDefault = kEvery15s;
        }

        namespace UnsavedStatePolicy
        {
            constexpr int kAlwaysWarn = 1;
            constexpr int kNeverWarn = 2;
            constexpr int kDefault = kAlwaysWarn;
        }

        namespace ContextualHelp
        {
            constexpr int kShow = 1;
            constexpr int kHide = 2;
            constexpr int kDefault = kShow;
        }

        namespace InfoMessage
        {
            constexpr int kKeep = 1;
            constexpr int kAutoClear = 2;
            constexpr int kDefault = kKeep;
            constexpr int kAutoClearDurationMs = 5000;
        }

        namespace DiagnosticLogging
        {
            constexpr int kOff = 1;
            constexpr int kOn = 2;
            constexpr int kDefault = kOff;
        }

        namespace DeleteWarningPolicy
        {
            constexpr int kAlwaysWarn = 1;
            constexpr int kNeverWarn = 2;
            constexpr int kDefault = kAlwaysWarn;
        }

        namespace UnsavedMutationsPolicy
        {
            constexpr int kAlwaysWarn = 1;
            constexpr int kNeverWarn = 2;
            constexpr int kDefault = kAlwaysWarn;
        }

        namespace Matrix1000PatchesNamesMode
        {
            constexpr int kDisplayMusicalNames = 1;
            constexpr int kDisplayHardwareNames = 2;
            constexpr int kDefault = kDisplayMusicalNames;
        }

        namespace LastTab
        {
            // Tabs after GETTING STARTED insert + MIDI&DEVICE merge (2026-10-09).
            // Legacy: UI=1 Device=2 Midi=3 Audio=4 Patch=5 Mutator=6 Master=7.
            // New: GS=8 UI=1 MidiDevice=2 Audio=4 Patch=5 Mutator=6 Master=7.
            // Legacy Device(2) keeps MidiDevice(2). Legacy Midi(3) remaps → MidiDevice(2).
            constexpr int kUserInterface = 1;
            constexpr int kMidiAndDevice = 2;
            constexpr int kAudio = 4;
            constexpr int kPatch = 5;
            constexpr int kPatchMutator = 6;
            constexpr int kMaster = 7;
            constexpr int kGettingStarted = 8;
            constexpr int kSupport = 9;
            /** @deprecated Prefer kMidiAndDevice (same value as legacy Device). */
            constexpr int kDevice = kMidiAndDevice;
            /** @deprecated Legacy MIDI tab id — normalize() remaps to kMidiAndDevice. */
            constexpr int kMidi = 3;
            constexpr int kDefault = kUserInterface;
            constexpr int kMaxCount = 8;
            constexpr int kStandaloneCount = 8;
            constexpr int kPluginCount = 7;

            inline int count(bool isPluginMode) noexcept
            {
                return isPluginMode ? kPluginCount : kStandaloneCount;
            }

            inline bool isValid(int raw, bool isPluginMode) noexcept
            {
                switch (raw)
                {
                    case kGettingStarted:
                    case kUserInterface:
                    case kMidiAndDevice:
                    case kPatch:
                    case kPatchMutator:
                    case kMaster:
                    case kSupport:
                        return true;
                    case kAudio:
                        return ! isPluginMode;
                    default:
                        return false;
                }
            }

            inline int idAt(int index, bool isPluginMode) noexcept
            {
                static constexpr int kStandaloneIds[] = {
                    kGettingStarted, kUserInterface, kMidiAndDevice, kAudio, kPatch,
                    kPatchMutator, kMaster, kSupport
                };
                static constexpr int kPluginIds[] = {
                    kGettingStarted, kUserInterface, kMidiAndDevice, kPatch, kPatchMutator,
                    kMaster, kSupport
                };

                if (isPluginMode)
                {
                    if (index < 0 || index >= kPluginCount)
                        return kDefault;

                    return kPluginIds[index];
                }

                if (index < 0 || index >= kStandaloneCount)
                    return kDefault;

                return kStandaloneIds[index];
            }

            inline int indexOf(int tabId, bool isPluginMode) noexcept
            {
                const int n = count(isPluginMode);
                for (int i = 0; i < n; ++i)
                {
                    if (idAt(i, isPluginMode) == tabId)
                        return i;
                }

                return 0;
            }

            inline int normalize(int raw, bool isPluginMode = false) noexcept
            {
                if (raw == kMidi)
                    return kMidiAndDevice;

                if (isValid(raw, isPluginMode))
                    return raw;

                return kDefault;
            }
        }

        namespace SkinVariants
        {
            constexpr int kBlack = 1;
            constexpr int kCream = 2;
            constexpr int kBlackChroma = 3;
            constexpr int kBlackMinimal = 4;
            constexpr int kCreamMinimal = 5;
            constexpr int kCreamChroma = 6;
            constexpr int kTonesCherry = 7;
            constexpr int kTonesCoral = 8;
            constexpr int kTonesSaffron = 9;
            constexpr int kTonesOchre = 10;
            constexpr int kTonesGold = 11;
            constexpr int kTonesOlive = 12;
            constexpr int kTonesLime = 13;
            constexpr int kTonesEmerald = 14;
            constexpr int kTonesKigee = 15;
            constexpr int kTonesPetrol = 16;
            constexpr int kTonesAzur = 17;
            constexpr int kTonesMarine = 18;
            constexpr int kTonesPurple = 19;
            constexpr int kTonesIndigo = 20;
            constexpr int kTonesFuchsia = 21;
            constexpr int kDefault = kBlack;
            constexpr int kMax = kTonesFuchsia;

            constexpr bool isValid(int id) noexcept
            {
                return id >= kBlack && id <= kMax;
            }

            constexpr int normalize(int id) noexcept
            {
                return isValid(id) ? id : kDefault;
            }
        }

        namespace ScaleLevels
        {
            constexpr int k50   = 1;
            constexpr int k75   = 2;
            constexpr int k100  = 3;
            constexpr int k125  = 4;
            constexpr int k150  = 5;
            constexpr int k175  = 6;
            constexpr int k200  = 7;

            constexpr int kDefault = k100;
            constexpr int kMin = k50;
            constexpr int kMax = k200;

            constexpr float kUiScales[] = {
                0.0f,
                0.5f,
                0.75f,
                1.0f,
                1.25f,
                1.5f,
                1.75f,
                2.0f
            };

            constexpr float getUiScale(int scaleId)
            {
                if (scaleId >= kMin && scaleId <= kMax)
                    return kUiScales[scaleId];
                return kUiScales[kDefault];
            }
        }

        /** Settings → User Interface Getting Started auto-open combo (machine-scoped). */
        namespace GettingStartedAutoOpen
        {
            constexpr int kShowWhenIncomplete = 1;
            constexpr int kNeverAtLaunch = 2;
            constexpr int kDefault = kShowWhenIncomplete;

            constexpr int normalize(int raw) noexcept
            {
                if (raw == kShowWhenIncomplete || raw == kNeverAtLaunch)
                    return raw;

                return kDefault;
            }
        }
    }

    // PropertiesFile keys for machine-global DEVICE SETUP defaults (not APVTS session ids).
    namespace MachineDefaults
    {
        constexpr const char* kDeviceSetupPromptDone = "deviceSetupPromptDone";
        constexpr const char* kMidiInputPortId = "midiInputPortId";
        constexpr const char* kMidiOutputPortId = "midiOutputPortId";
        constexpr const char* kEpromType = "settingsEpromType";
        constexpr const char* kPresenceCheck = "settingsPresenceCheck";
        // Getting Started auto-open preference (machine-scoped; not Device Setup promptDone).
        constexpr const char* kGettingStartedAutoOpen = "gettingStartedAutoOpen";
        // Per-step durable completion (machine-scoped; plugin and Standalone share keys,
        // applicability decides which matter). Never merge with sceneAudioSafetyDefaultsApplied.
        constexpr const char* kGettingStartedUserInterfaceDone = "gettingStartedUserInterfaceDone";
        constexpr const char* kGettingStartedSynthCommunicationDone =
            "gettingStartedSynthCommunicationDone";
        constexpr const char* kGettingStartedMidiKeyboardDone = "gettingStartedMidiKeyboardDone";
        constexpr const char* kGettingStartedAudioDone = "gettingStartedAudioDone";
        // Configure-later arm: 0 = normal auto-open, 1 = one reminder left, 2 = silenced.
        constexpr const char* kGettingStartedConfigureLaterArm = "gettingStartedConfigureLaterArm";
        // Last format seen while silenced (true = plugin); used to rearm when Audio becomes applicable.
        constexpr const char* kGettingStartedLastSilencedWasPlugin =
            "gettingStartedLastSilencedWasPlugin";
        // True after Continue from intro (or migrated legacy setup); false → auto-open at intro.
        constexpr const char* kGettingStartedHasLeftIntro = "gettingStartedHasLeftIntro";
    }

    namespace Mode
    {
        constexpr const char* kMaster = "masterMode";
        constexpr const char* kPatch  = "patchMode";
    }

    namespace MasterEditSection
    {
        constexpr const char* kGroupId = "masterEditSection";

        namespace MidiModule
        {
            constexpr const char* kGroupId = "midiModule";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit = "midiInit";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kChannel      = "midiChannel";
                constexpr const char* kMidiEcho     = "midiEcho";
                constexpr const char* kControllers  = "midiControllers";
                constexpr const char* kPatchChanges = "midiPatchChanges";
                constexpr const char* kPedal1Select = "midiPedal1Select";
                constexpr const char* kPedal2Select = "midiPedal2Select";
                constexpr const char* kLever2Select = "midiLever2Select";
                constexpr const char* kLever3Select = "midiLever3Select";
            }
        }

        namespace VibratoModule
        {
            constexpr const char* kGroupId = "vibratoModule";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit = "vibratoInit";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kSpeed          = "vibratoSpeed";
                constexpr const char* kSpeedModSource = "vibratoSpeedModSource";
                constexpr const char* kSpeedModAmount = "vibratoSpeedModAmount";
                constexpr const char* kWaveform       = "vibratoWaveform";
                constexpr const char* kAmplitude      = "vibratoAmplitude";
                constexpr const char* kAmpModSource   = "vibratoAmpModSource";
                constexpr const char* kAmpModAmount   = "vibratoAmpModAmount";
            }
        }

        namespace MiscModule
        {
            constexpr const char* kGroupId = "miscModule";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit = "miscInit";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kMasterTune          = "miscMasterTune";
                constexpr const char* kMasterTranspose     = "miscMasterTranspose";
                constexpr const char* kBendRange           = "miscBendRange";
                constexpr const char* kUnisonEnable        = "miscUnisonEnable";
                constexpr const char* kUnisonDetune        = "miscUnisonDetune";
                constexpr const char* kVolumeInvertEnable  = "miscVolumeInvertEnable";
                constexpr const char* kBankLockEnable      = "miscBankLockEnable";
                constexpr const char* kMemoryProtectEnable = "miscMemoryProtectEnable";
            }
        }
    }

    namespace PatchEditSection
    {
        constexpr const char* kGroupId = "patchEditSection";

        namespace Dco1Module
        {
            constexpr const char* kGroupId = "dco1Module";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit         = "dco1Init";
                constexpr const char* kCopy         = "dco1Copy";
                constexpr const char* kPaste        = "dco1Paste";
                constexpr const char* kPasteEnabled = "dco1PasteEnabled";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kFrequency           = "dco1Frequency";
                constexpr const char* kFrequencyModByLfo1  = "dco1FrequencyModByLfo1";
                constexpr const char* kPulseWidth          = "dco1PulseWidth";
                constexpr const char* kPulseWidthModByLfo2 = "dco1PulseWidthModByLfo2";
                constexpr const char* kWaveShape           = "dco1WaveShape";
                constexpr const char* kSync                = "dco1Sync";
                constexpr const char* kWaveSelect          = "dco1WaveSelect";
                constexpr const char* kLevers              = "dco1Levers";
                constexpr const char* kKeyboardPortamento  = "dco1KeyboardPortamento";
                constexpr const char* kKeyClick            = "dco1KeyClick";
            }
        }

        namespace Dco2Module
        {
            constexpr const char* kGroupId = "dco2Module";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit         = "dco2Init";
                constexpr const char* kCopy         = "dco2Copy";
                constexpr const char* kPaste        = "dco2Paste";
                constexpr const char* kPasteEnabled = "dco2PasteEnabled";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kFrequency           = "dco2Frequency";
                constexpr const char* kFrequencyModByLfo1  = "dco2FrequencyModByLfo1";
                constexpr const char* kDetune              = "dco2Detune";
                constexpr const char* kPulseWidth          = "dco2PulseWidth";
                constexpr const char* kPulseWidthModByLfo2 = "dco2PulseWidthModByLfo2";
                constexpr const char* kWaveShape           = "dco2WaveShape";
                constexpr const char* kWaveSelect          = "dco2WaveSelect";
                constexpr const char* kLevers              = "dco2Levers";
                constexpr const char* kKeyboardPortamento  = "dco2KeyboardPortamento";
                constexpr const char* kKeyClick            = "dco2KeyClick";
            }
        }

        namespace VcfVcaModule
        {
            constexpr const char* kGroupId = "vcfVcaModule";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit = "vcfVcaInit";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kBalance                = "vcfVcaBalance";
                constexpr const char* kFrequency              = "vcfVcaFrequency";
                constexpr const char* kFrequencyModByEnv1     = "vcfVcaFrequencyModByEnv1";
                constexpr const char* kFrequencyModByPressure = "vcfVcaFrequencyModByPressure";
                constexpr const char* kResonance              = "vcfVcaResonance";
                constexpr const char* kVca1Volume             = "vcfVcaVca1Volume";
                constexpr const char* kVca1ModByVelocity      = "vcfVcaVca1ModByVelocity";
                constexpr const char* kVca2ModByEnv2          = "vcfVcaVca2ModByEnv2";
                constexpr const char* kLevers                 = "vcfVcaLevers";
                constexpr const char* kKeyboardPortamento     = "vcfVcaKeyboardPortamento";
            }
        }

        namespace FmTrackModule
        {
            constexpr const char* kGroupId = "fmTrackModule";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit = "fmTrackInit";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kFmAmount        = "fmTrackFmAmount";
                constexpr const char* kFmModByEnv3     = "fmTrackFmModByEnv3";
                constexpr const char* kFmModByPressure = "fmTrackFmModByPressure";
                constexpr const char* kTrackPoint1     = "fmTrackPoint1";
                constexpr const char* kTrackPoint2     = "fmTrackPoint2";
                constexpr const char* kTrackPoint3     = "fmTrackPoint3";
                constexpr const char* kTrackPoint4     = "fmTrackPoint4";
                constexpr const char* kTrackPoint5     = "fmTrackPoint5";
                constexpr const char* kTrackInput      = "fmTrackInput";
            }
        }

        namespace RampPortamentoModule
        {
            constexpr const char* kGroupId = "rampPortamentoModule";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit               = "rampPortamentoInit";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kRamp1Rate               = "rampPortamentoRamp1Rate";
                constexpr const char* kRamp2Rate               = "rampPortamentoRamp2Rate";
                constexpr const char* kPortamentoRate          = "rampPortamentoPortamentoRate";
                constexpr const char* kPortamentoModByVelocity = "rampPortamentoPortamentoModByVelocity";
                constexpr const char* kRamp1Trigger            = "rampPortamentoRamp1Trigger";
                constexpr const char* kRamp2Trigger            = "rampPortamentoRamp2Trigger";
                constexpr const char* kPortamentoMode          = "rampPortamentoPortamentoMode";
                constexpr const char* kPortamentoLegato        = "rampPortamentoPortamentoLegato";
                constexpr const char* kPortamentoKeyboardMode  = "rampPortamentoPortamentoKeyboardMode";
            }
        }

        namespace Envelope1Module
        {
            constexpr const char* kGroupId = "envelope1Module";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit         = "env1Init";
                constexpr const char* kCopy         = "env1Copy";
                constexpr const char* kPaste        = "env1Paste";
                constexpr const char* kPasteEnabled = "env1PasteEnabled";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kDelay                  = "env1Delay";
                constexpr const char* kAttack                 = "env1Attack";
                constexpr const char* kDecay                  = "env1Decay";
                constexpr const char* kSustain                = "env1Sustain";
                constexpr const char* kRelease                = "env1Release";
                constexpr const char* kAmplitude              = "env1Amplitude";
                constexpr const char* kAmplitudeModByVelocity = "env1AmplitudeModByVelocity";
                constexpr const char* kTriggerMode            = "env1TriggerMode";
                constexpr const char* kEnvelopeMode           = "env1EnvelopeMode";
                constexpr const char* kLfo1Trigger            = "env1Lfo1Trigger";
            } 
        }

        namespace Envelope2Module
        {
            constexpr const char* kGroupId = "envelope2Module";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit         = "env2Init";
                constexpr const char* kCopy         = "env2Copy";
                constexpr const char* kPaste        = "env2Paste";
                constexpr const char* kPasteEnabled = "env2PasteEnabled";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kDelay                  = "env2Delay";
                constexpr const char* kAttack                 = "env2Attack";
                constexpr const char* kDecay                  = "env2Decay";
                constexpr const char* kSustain                = "env2Sustain";
                constexpr const char* kRelease                = "env2Release";
                constexpr const char* kAmplitude              = "env2Amplitude";
                constexpr const char* kAmplitudeModByVelocity = "env2AmplitudeModByVelocity";
                constexpr const char* kTriggerMode            = "env2TriggerMode";
                constexpr const char* kEnvelopeMode           = "env2EnvelopeMode";
                constexpr const char* kLfo1Trigger            = "env2Lfo1Trigger";
            }
        }

        namespace Envelope3Module
        {
            constexpr const char* kGroupId = "envelope3Module";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit         = "env3Init";
                constexpr const char* kCopy         = "env3Copy";
                constexpr const char* kPaste        = "env3Paste";
                constexpr const char* kPasteEnabled = "env3PasteEnabled";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kDelay                  = "env3Delay";
                constexpr const char* kAttack                 = "env3Attack";
                constexpr const char* kDecay                  = "env3Decay";
                constexpr const char* kSustain                = "env3Sustain";
                constexpr const char* kRelease                = "env3Release";
                constexpr const char* kAmplitude              = "env3Amplitude";
                constexpr const char* kAmplitudeModByVelocity = "env3AmplitudeModByVelocity";
                constexpr const char* kTriggerMode            = "env3TriggerMode";
                constexpr const char* kEnvelopeMode           = "env3EnvelopeMode";
                constexpr const char* kLfo1Trigger            = "env3Lfo1Trigger";
            }
        }

        namespace Lfo1Module
        {
            constexpr const char* kGroupId = "lfo1Module";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit         = "lfo1Init";
                constexpr const char* kCopy         = "lfo1Copy";
                constexpr const char* kPaste        = "lfo1Paste";
                constexpr const char* kPasteEnabled = "lfo1PasteEnabled";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kSpeed               = "lfo1Speed";
                constexpr const char* kSpeedModByPressure  = "lfo1SpeedModByPressure";
                constexpr const char* kRetriggerPoint      = "lfo1RetriggerPoint";
                constexpr const char* kAmplitude           = "lfo1Amplitude";
                constexpr const char* kAmplitudeModByRamp1 = "lfo1AmplitudeModByRamp1";
                constexpr const char* kWaveform            = "lfo1Waveform";
                constexpr const char* kTriggerMode         = "lfo1TriggerMode";
                constexpr const char* kLag                 = "lfo1Lag";
                constexpr const char* kSampleInput         = "lfo1SampleInput";
            }
        }

        namespace Lfo2Module
        {
            constexpr const char* kGroupId = "lfo2Module";

            namespace StandaloneWidgets
            {
                constexpr const char* kInit         = "lfo2Init";
                constexpr const char* kCopy         = "lfo2Copy";
                constexpr const char* kPaste        = "lfo2Paste";
                constexpr const char* kPasteEnabled = "lfo2PasteEnabled";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kSpeed               = "lfo2Speed";
                constexpr const char* kSpeedModByKeyboard  = "lfo2SpeedModByKeyboard";
                constexpr const char* kRetriggerPoint      = "lfo2RetriggerPoint";
                constexpr const char* kAmplitude           = "lfo2Amplitude";
                constexpr const char* kAmplitudeModByRamp2 = "lfo2AmplitudeModByRamp2";
                constexpr const char* kWaveform            = "lfo2Waveform";
                constexpr const char* kTriggerMode         = "lfo2TriggerMode";
                constexpr const char* kLag                 = "lfo2Lag";
                constexpr const char* kSampleInput         = "lfo2SampleInput";
            }
        }

        namespace PatchNameModule
        {
            constexpr const char* kPatchName = "patchEditPatchName";
        }
    }

    namespace MatrixModulationSection
    {
        constexpr const char* kGroupId = "matrixModulationSection";

        namespace StandaloneWidgets
        {
            constexpr const char* kMatrixModulationInit         = "matrixModulationInit";
            constexpr const char* kMatrixModulationCopy         = "matrixModulationCopy";
            constexpr const char* kMatrixModulationPaste        = "matrixModulationPaste";
            constexpr const char* kMatrixModulationPasteEnabled = "matrixModulationPasteEnabled";
        }

        namespace ModulationBus
        {
            constexpr const char* kBus0 = "modulationBus0";
            constexpr const char* kBus1 = "modulationBus1";
            constexpr const char* kBus2 = "modulationBus2";
            constexpr const char* kBus3 = "modulationBus3";
            constexpr const char* kBus4 = "modulationBus4";
            constexpr const char* kBus5 = "modulationBus5";
            constexpr const char* kBus6 = "modulationBus6";
            constexpr const char* kBus7 = "modulationBus7";
            constexpr const char* kBus8 = "modulationBus8";
            constexpr const char* kBus9 = "modulationBus9";

            namespace StandaloneWidgets
            {
                constexpr const char* kBus0Init = "modulationBus0Init";
                constexpr const char* kBus1Init = "modulationBus1Init";
                constexpr const char* kBus2Init = "modulationBus2Init";
                constexpr const char* kBus3Init = "modulationBus3Init";
                constexpr const char* kBus4Init = "modulationBus4Init";
                constexpr const char* kBus5Init = "modulationBus5Init";
                constexpr const char* kBus6Init = "modulationBus6Init";
                constexpr const char* kBus7Init = "modulationBus7Init";
                constexpr const char* kBus8Init = "modulationBus8Init";
                constexpr const char* kBus9Init = "modulationBus9Init";
            }

            namespace ParameterWidgets
            {
                constexpr const char* kBus0Source      = "modulationBus0Source";
                constexpr const char* kBus0Amount      = "modulationBus0Amount";
                constexpr const char* kBus0Destination = "modulationBus0Destination";

                constexpr const char* kBus1Source      = "modulationBus1Source";
                constexpr const char* kBus1Amount      = "modulationBus1Amount";
                constexpr const char* kBus1Destination = "modulationBus1Destination";

                constexpr const char* kBus2Source      = "modulationBus2Source";
                constexpr const char* kBus2Amount      = "modulationBus2Amount";
                constexpr const char* kBus2Destination = "modulationBus2Destination";

                constexpr const char* kBus3Source      = "modulationBus3Source";
                constexpr const char* kBus3Amount      = "modulationBus3Amount";
                constexpr const char* kBus3Destination = "modulationBus3Destination";

                constexpr const char* kBus4Source      = "modulationBus4Source";
                constexpr const char* kBus4Amount      = "modulationBus4Amount";
                constexpr const char* kBus4Destination = "modulationBus4Destination";

                constexpr const char* kBus5Source      = "modulationBus5Source";
                constexpr const char* kBus5Amount      = "modulationBus5Amount";
                constexpr const char* kBus5Destination = "modulationBus5Destination";

                constexpr const char* kBus6Source      = "modulationBus6Source";
                constexpr const char* kBus6Amount      = "modulationBus6Amount";
                constexpr const char* kBus6Destination = "modulationBus6Destination";

                constexpr const char* kBus7Source      = "modulationBus7Source";
                constexpr const char* kBus7Amount      = "modulationBus7Amount";
                constexpr const char* kBus7Destination = "modulationBus7Destination";

                constexpr const char* kBus8Source      = "modulationBus8Source";
                constexpr const char* kBus8Amount      = "modulationBus8Amount";
                constexpr const char* kBus8Destination = "modulationBus8Destination";

                constexpr const char* kBus9Source      = "modulationBus9Source";
                constexpr const char* kBus9Amount      = "modulationBus9Amount";
                constexpr const char* kBus9Destination = "modulationBus9Destination";
            }
        }

        inline const std::array<const char*, Matrix1000Limits::kModulationBusCount> kModulationBusGroupIds = {
            ModulationBus::kBus0,
            ModulationBus::kBus1,
            ModulationBus::kBus2,
            ModulationBus::kBus3,
            ModulationBus::kBus4,
            ModulationBus::kBus5,
            ModulationBus::kBus6,
            ModulationBus::kBus7,
            ModulationBus::kBus8,
            ModulationBus::kBus9
        };
    }

    namespace PatchManagerSection
    {
        constexpr const char* kGroupId = "patchManagerSection";

        namespace StateProperties
        {
            // False until the plugin knows which slot the synth sits on. The Matrix cannot be
            // queried at launch, so bank select, the first Internal Prev/Next, or a successful
            // OPEN is what establishes the coordinates.
            constexpr const char* kPatchCoordinatesEstablished =
                "patchManagerCoordinatesEstablished";
            // Which browser last drove patch navigation — see NavigationFocus below.
            constexpr const char* kNavigationFocus = "patchManagerNavigationFocus";
        }

        // Single owner of the navigation-focus highlight (red text).
        namespace NavigationFocus
        {
            constexpr int kNone     = 0;
            constexpr int kInternal = 1;
            constexpr int kComputer = 2;
            constexpr int kDefault  = kNone;
        }

        namespace BankUtilityModule
        {
            constexpr const char* kGroupId = "bankUtilityModule";

            namespace StateProperties
            {
                constexpr const char* kSelectedBank = "patchManagerSelectedBank";
                // Persisted last OS folder pickers (plugin state) — parent for EXPORT, source for IMPORT.
                constexpr const char* kExportParentFolderPath = "bankUtilityExportParentFolderPath";
                constexpr const char* kImportFolderPath = "bankUtilityImportFolderPath";
                // Musical names for RAM slots — Matrix firmware rewrites SysEx name bytes to BNK.
                constexpr const char* kPatchNameOverlay = "patchManagerPatchNameOverlay";
            }

            namespace StandaloneWidgets
            {
                constexpr const char* kSelectBank0 = "bankUtilitySelectBank0";
                constexpr const char* kSelectBank1 = "bankUtilitySelectBank1";
                constexpr const char* kSelectBank2 = "bankUtilitySelectBank2";
                constexpr const char* kSelectBank3 = "bankUtilitySelectBank3";
                constexpr const char* kSelectBank4 = "bankUtilitySelectBank4";
                constexpr const char* kSelectBank5 = "bankUtilitySelectBank5";
                constexpr const char* kSelectBank6 = "bankUtilitySelectBank6";
                constexpr const char* kSelectBank7 = "bankUtilitySelectBank7";
                constexpr const char* kSelectBank8 = "bankUtilitySelectBank8";
                constexpr const char* kSelectBank9 = "bankUtilitySelectBank9";
                constexpr const char* kCopyBank    = "bankUtilityCopyBank";
                constexpr const char* kPasteBank   = "bankUtilityPasteBank";
                constexpr const char* kPasteBankEnabled = "bankUtilityPasteBankEnabled";
                constexpr const char* kImportBank  = "bankUtilityImportBank";
                constexpr const char* kExportBank  = "bankUtilityExportBank";
            }
        }

        namespace InternalPatchesModule
        {
            constexpr const char* kGroupId        = "internalPatchesModule";
            constexpr const char* kBrowserGroupId = "internalPatchesBrowserGroup";
            constexpr const char* kMemoryGroupId  = "internalPatchesMemoryGroup";

            namespace StandaloneWidgets
            {
                constexpr const char* kLoadPreviousPatch  = "internalPatchesLoadPrevious";
                constexpr const char* kLoadNextPatch      = "internalPatchesLoadNext";
                constexpr const char* kCurrentBankNumber  = "internalPatchesCurrentBankNumber";
                constexpr const char* kCurrentPatchNumber = "internalPatchesCurrentPatchNumber";
                constexpr const char* kInitPatch          = "internalPatchesInit";
                constexpr const char* kCopyPatch          = "internalPatchesCopy";
                constexpr const char* kPastePatch         = "internalPatchesPaste";
                constexpr const char* kPastePatchEnabled  = "internalPatchesPasteEnabled";
                constexpr const char* kStorePatch         = "internalPatchesStore";
                constexpr const char* kHeaderClick        = "internalPatchesHeaderClick";
            }
        }

        namespace ComputerPatchesModule
        {
            constexpr const char* kGroupId        = "computerPatchesModule";
            constexpr const char* kBrowserGroupId = "computerPatchesBrowserGroup";
            constexpr const char* kStorageGroupId = "computerPatchesStorageGroup";

            namespace StateProperties
            {
                constexpr const char* kFolderPath   = "computerPatchesFolderPath";
                constexpr const char* kScanRevision = "computerPatchesScanRevision";
                // Written by the combo before changing kSelectPatchFile so Cancel can restore
                // the prior browser selection when no successful load has committed an id yet.
                constexpr const char* kSelectPatchCancelBaseline = "computerPatchesSelectCancelBaseline";
            }

            namespace StandaloneWidgets
            {
                constexpr const char* kLoadPreviousPatchFile = "computerPatchesLoadPrevious";
                constexpr const char* kLoadNextPatchFile     = "computerPatchesLoadNext";
                constexpr const char* kSelectPatchFile       = "computerPatchesSelectPatch";
                constexpr const char* kOpenPatchFolder       = "computerPatchesOpenFolder";
                constexpr const char* kSavePatchAs           = "computerPatchesSaveAs";
                constexpr const char* kSavePatchFile         = "computerPatchesSave";
                constexpr const char* kHeaderClick           = "computerPatchesHeaderClick";
            }
        }

        namespace PatchMutatorModule
        {
            constexpr const char* kGroupId = "patchMutatorModule";

            namespace StateProperties
            {
                constexpr const char* kHistoryMutateList = "patchMutatorHistoryMList";
                constexpr const char* kHistoryRetryList  = "patchMutatorHistoryRList";
                // Per-root retry menus for hierarchical History: "0=—|R00;5=—|R01" (ephemeral).
                constexpr const char* kHistoryRetryListsByRoot = "patchMutatorHistoryRetryListsByRoot";
                constexpr const char* kSelectedMutateRootIndex = "patchMutatorSelectedM";
                constexpr const char* kSelectedRetryIndex    = "patchMutatorSelectedR";
                constexpr const char* kCompareActive = "patchMutatorCompareActive";
                // HISTORY INITIAL row: origin snapshot selected without the full Compare lock.
                constexpr const char* kInitialSelected = "patchMutatorInitialSelected";
                constexpr int kSelectedRetryRootOnly = -1; // matches Core::MutationHistoryStore::kRootOnly

                // uiMirror — session origin snapshot exists, so HISTORY can offer the INITIAL row
                constexpr const char* kInitialSnapshotAvailable = "patchMutatorInitialAvailable";

                // uiMirror — action button enabled flags (Core → GUI; not persisted in session XML).
                // kMutateEnabled / kRetryEnabled are other-gates-only (recipe / selection); allocation
                // and Defrag-recovery use the blocked / recovery mirrors below. GUI still ANDs Compare.
                constexpr const char* kMutateEnabled = "patchMutatorMutateEnabled";
                constexpr const char* kRetryEnabled  = "patchMutatorRetryEnabled";
                constexpr const char* kExportEnabled = "patchMutatorExportEnabled";
                constexpr const char* kDeleteEnabled = "patchMutatorDeleteEnabled";
                constexpr const char* kClearEnabled  = "patchMutatorClearEnabled";

                // uiMirror — allocation blocked vs Defrag-recovery (ephemeral; not session XML)
                constexpr const char* kMutateAllocationBlocked = "patchMutatorMutateAllocationBlocked";
                constexpr const char* kRetryAllocationBlocked  = "patchMutatorRetryAllocationBlocked";
                constexpr const char* kMutateDefragRecovery    = "patchMutatorMutateDefragRecovery";
                constexpr const char* kRetryDefragRecovery     = "patchMutatorRetryDefragRecovery";
            }

            namespace StandaloneWidgets
            {
                // Legacy recipe percentages — persisted for session migration only; MODE owns
                // Amount / Random at MUTATE / RETRY time.
                constexpr const char* kAmount         = "patchMutatorAmount";
                constexpr const char* kRandom         = "patchMutatorRandom";

                constexpr const char* kMode           = "patchMutatorMode";
                constexpr const char* kPitch          = "patchMutatorPitch";
                // Second level of the PITCH combo: octave window for CONSONANT / DISSONANT.
                constexpr const char* kPitchOctaves   = "patchMutatorPitchOctaves";

                constexpr const char* kHistory          = "patchMutatorHistory";
                constexpr const char* kHistoryPrevious  = "patchMutatorHistoryPrevious";
                constexpr const char* kHistoryNext      = "patchMutatorHistoryNext";

                constexpr const char* kMutate         = "patchMutatorMutate";
                constexpr const char* kRetry          = "patchMutatorRetry";
                constexpr const char* kCompare        = "patchMutatorCompare";
                constexpr const char* kDelete         = "patchMutatorDelete";
                constexpr const char* kClear          = "patchMutatorClear";
                constexpr const char* kExport         = "patchMutatorExport";

                constexpr const char* kEnableDco1           = "patchMutatorEnableDco1";
                constexpr const char* kEnableDco2           = "patchMutatorEnableDco2";
                constexpr const char* kEnableVcfVca         = "patchMutatorEnableVcfVca";
                constexpr const char* kEnableFmTrack        = "patchMutatorEnableFmTrack";
                constexpr const char* kEnableRampPortamento = "patchMutatorEnableRampPortamento";
                constexpr const char* kEnableEnvelope1      = "patchMutatorEnableEnvelope1";
                constexpr const char* kEnableEnvelope2      = "patchMutatorEnableEnvelope2";
                constexpr const char* kEnableEnvelope3      = "patchMutatorEnableEnvelope3";
                constexpr const char* kEnableLfo1           = "patchMutatorEnableLfo1";
                constexpr const char* kEnableLfo2           = "patchMutatorEnableLfo2";
                constexpr const char* kEnableMatrixMod      = "patchMutatorEnableMatrixMod";
            }
        }
    }

    // Ephemeral GUI mirrors for type-aware Copy/Paste blink (not persisted).
    namespace ClipboardFeedback
    {
        constexpr const char* kActive  = "clipboardFeedbackActive";
        constexpr const char* kCopyLit = "clipboardFeedbackCopyLit";
        // Set by GUI immediately before a module Copy timestamp; Core reads and clears.
        constexpr const char* kCopyEnvelopeShapeOnly = "clipboardCopyEnvelopeShapeOnly";

        constexpr const char* kDco1Copy = "dco1CopyFeedback";
        constexpr const char* kDco2Copy = "dco2CopyFeedback";
        constexpr const char* kEnv1Copy = "env1CopyFeedback";
        constexpr const char* kEnv2Copy = "env2CopyFeedback";
        constexpr const char* kEnv3Copy = "env3CopyFeedback";
        constexpr const char* kLfo1Copy = "lfo1CopyFeedback";
        constexpr const char* kLfo2Copy = "lfo2CopyFeedback";
        constexpr const char* kMatrixModulationCopy = "matrixModulationCopyFeedback";
        constexpr const char* kInternalPatchesCopy  = "internalPatchesCopyFeedback";
        constexpr const char* kBankUtilityCopy      = "bankUtilityCopyFeedback";

        constexpr const char* kDco1Paste = "dco1PasteFeedback";
        constexpr const char* kDco2Paste = "dco2PasteFeedback";
        constexpr const char* kEnv1Paste = "env1PasteFeedback";
        constexpr const char* kEnv2Paste = "env2PasteFeedback";
        constexpr const char* kEnv3Paste = "env3PasteFeedback";
        constexpr const char* kLfo1Paste = "lfo1PasteFeedback";
        constexpr const char* kLfo2Paste = "lfo2PasteFeedback";
        constexpr const char* kMatrixModulationPaste = "matrixModulationPasteFeedback";
        constexpr const char* kInternalPatchesPaste  = "internalPatchesPasteFeedback";
        constexpr const char* kBankUtilityPaste      = "bankUtilityPasteFeedback";
    }
}

#pragma once

#include <atomic>
#include <bitset>
#include <cstdint>
#include <functional>
#include <memory>
#include <map>
#include <optional>
#include <unordered_set>

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_devices/juce_audio_devices.h>

#include "Core/Actions/BankTransferProgressPresenter.h"
#include "Core/Services/DeviceMemoryLimits.h"
#include "Core/Services/MasterM1kmLoadPolicy.h"
#include "Core/Services/PatchFileNameReconciler.h"
#include "Core/Services/PatchMutator/PatchLoadContext.h"
#include "Core/Services/PatchMutator/PatchMutatorEngine.h"
#include "Core/Services/UnsavedEditWarningPolicy.h"

#include "Core/MIDI/MatrixModBusParameterSysExDispatcher.h"
#include "Shared/Definitions/Matrix1000Limits.h"
#include "Shared/Definitions/PluginDescriptors.h"

class MidiManager;
class SysExDecoder;
class SysExParser;

namespace Core
{
    struct ActionExecutionHooks;
    class PatchModel;
    class ApvtsPatchMapper;
    class MasterModel;
    class ApvtsMasterMapper;
    class PatchNameSyncer;
    class MasterParameterSysExDispatcher;
    class ComboboxPatchSendDebouncer;
    class MatrixModBusParameterSysExDispatcher;
    class MatrixModBusReorderService;
    class MatrixModInitService;
    class MasterModuleInitService;
    class PatchModuleInitService;
    class InitTemplateLoader;
    struct InitTemplateLoadResult;
    class PatchParameterSysExDispatcher;
    class MidiOutboundQueue;
    class ActiveNoteRegistry;
    class InstrumentMidiForwarder;
    class KeyboardFromMidiInput;
    class AudioPassthroughProcessor;
    class MidiActivityTracker;
    class ClipboardService;
    class DirtyPatchTracker;
    class PatchFileService;
    class PatchMutatorEngine;
    class ActionDispatcher;
    class ModuleActionHandler;
    class PatchManagerActionHandler;
    class MutatorActionHandler;
    class PatchInitService;
    class PatchSelectionMidiSync;
}

class PluginProcessor : public juce::AudioProcessor, public juce::ValueTree::Listener
{
public:
    PluginProcessor();
    ~PluginProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using juce::AudioProcessor::processBlock;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override;
    
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;
    
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;
    
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getApvts() noexcept { return apvts; }
    const juce::AudioProcessorValueTreeState& getApvts() const noexcept { return apvts; }

    juce::UndoManager& getUndoManager() noexcept { return undoManager_; }
    const juce::UndoManager& getUndoManager() const noexcept { return undoManager_; }

    bool canPerformEditorialUndo() const;
    bool canPerformEditorialRedo() const;
    bool isEditorialUndoRedoEnabled() const;
    bool performEditorialUndo();
    bool performEditorialRedo();

    void beginEditorialTransaction(const juce::String& transactionName);
    void establishEditorialCheckpoint();

    void startMidiThread();
    void stopMidiThread();

    MidiManager& getMidiManager() noexcept { return *midiManager; }
    const MidiManager& getMidiManager() const noexcept { return *midiManager; }

    Core::PatchModel& getPatchModel() noexcept { return *patchModel_; }
    const Core::PatchModel& getPatchModel() const noexcept { return *patchModel_; }

    Core::ApvtsPatchMapper& getApvtsPatchMapper() noexcept { return *apvtsPatchMapper_; }
    const Core::ApvtsPatchMapper& getApvtsPatchMapper() const noexcept { return *apvtsPatchMapper_; }

    Core::MasterModel& getMasterModel() noexcept { return *masterModel_; }
    const Core::MasterModel& getMasterModel() const noexcept { return *masterModel_; }

    Core::ApvtsMasterMapper& getApvtsMasterMapper() noexcept { return *apvtsMasterMapper_; }
    const Core::ApvtsMasterMapper& getApvtsMasterMapper() const noexcept { return *apvtsMasterMapper_; }

    Core::PatchNameSyncer& getPatchNameSyncer() noexcept { return *patchNameSyncer_; }
    const Core::PatchNameSyncer& getPatchNameSyncer() const noexcept { return *patchNameSyncer_; }

    // Patch Name inline rename gate: computer-file origin is always editable; device origin
    // follows ROM + Hardware Names (banked Matrix-1000) rules; Compare always blocks.
    bool canEditPatchName() const;

    // Applies a committed rename from the Patch Name inline editor: model + APVTS + dirty
    // (buffer memcmp) + frozen export basename refresh + live full-patch MIDI push (0x0D).
    // Empty / all-spaces name is a no-op (belt-and-suspenders — the widget already keeps
    // the previous name on an empty commit).
    // When suppressAuditionSysEx is true (pending STORE name-required), skip the audition
    // push — STORE sendPatch alone writes the named patch to the current slot.
    // Pending-STORE rename is allowed even when normal rename is gated (e.g. Hardware Names),
    // so the STORE path can replace `* INIT *` in the model before sendPatch.
    void commitPatchNameRename(const juce::String& newName, bool suppressAuditionSysEx = false);

    // Re-enters Internal STORE after a successful name-required commit (Editor pending STORE).
    void executeInternalPatchStore();

    // Re-resolve displayed Patch Name after MATRIX-1000 PATCHES display Settings change.
    void refreshPatchNameDisplayForSettingsMode();

    // Re-apply COMPUTER PATCHES DISPLAY SYSEX / FILE NAMES for a loaded .syx.
    void refreshComputerPatchNameDisplayForSettingsPolicy();

    bool setMidiInputPort(const juce::String& deviceId);
    bool setMidiOutputPort(const juce::String& deviceId);
    bool setKeyboardFromPort(const juce::String& deviceId);
    /** Force-reopen current MIDI ports so powered-off devices drop out of UI lists. */
    void revalidateOpenMidiPortsForUiRefresh();
    /** Reopen remembered SYNTH FROM/TO (+ KEYBOARD FROM) when OS devices are back. */
    void ensureRememberedMidiPortsOpen();
    juce::String getKeyboardFromOpenDeviceId() const;

    void setInputGainDb(float gainDb);
    void setHardwareLatencyMs(float latencyMs);
    float getHardwareLatencyMs() const;
    int getGuiScaleId() const;
    void setGuiScaleId(int scaleId);
    void setDiagnosticLoggingEnabled(bool enabled);
    void revealDiagnosticLogsFolder();
    bool isDiagnosticLoggingEnabled() const noexcept;
    int getSkinVariantId() const;
    void setSkinVariantId(int skinVariantId);
    void syncHardwareLatencyFromState();
    void syncMidiPortsFromState(bool reportOpenFailures = true);
    void restoreMidiPortsForHost();
    void setAudioFromChannelMode(int mode);
    void setAudioFromSourceId(const juce::String& sourceId);
    void bindAudioFromInputDeviceIdentity(const juce::String& deviceName);
    /** Stash AUDIO FROM then clear it when the Input device disappears / falls back. */
    void suspendAudioFromForDeviceAbsence();
    /** Re-apply stashed AUDIO FROM when the bound Input device is back with a live catalog. */
    bool tryReviveSuspendedAudioFrom();
    /** Drop a pending revive (user chose NO INPUT while the interface was absent). */
    void clearSuspendedAudioFrom();
    void syncAudioPassthroughFromSourceId(const juce::String& sourceId);
    juce::StringArray getAudioInputSourceNames() const;
    juce::StringArray getAudioInputSourceIds() const;

    void swapMatrixModBusContents(int fromBus, int toBus);

    // Escape: empty clipboard and stop Copy/Paste blink feedback.
    // Returns false when there was nothing to cancel (so Escape can propagate).
    bool clearClipboardFeedbackFromEscape();

    Core::AudioPassthroughProcessor& getAudioPassthroughProcessor() noexcept { return *audioPassthroughProcessor_; }
    const Core::AudioPassthroughProcessor& getAudioPassthroughProcessor() const noexcept { return *audioPassthroughProcessor_; }

    Core::MidiActivityTracker& getMidiActivityTracker() noexcept { return *midiActivityTracker_; }
    const Core::MidiActivityTracker& getMidiActivityTracker() const noexcept { return *midiActivityTracker_; }

    bool isStandalone() const;

    // Chantier 3 — session / close warning (reuses FR-51 gate; no Mutator history).
    bool isCurrentPatchAtRisk();
    bool confirmSessionCloseGateIfNeeded();

    using PatchFolderPicker = std::function<juce::File()>;

    void setPatchFolderPicker(PatchFolderPicker picker);

    using MutatorExportFolderPicker = std::function<juce::File()>;

    void setMutatorExportFolderPicker(MutatorExportFolderPicker picker);

    using MutatorDefragLimitModalGate = std::function<void(std::function<void()>)>;

    void setMutatorDefragLimitModalGate(MutatorDefragLimitModalGate gate);

    using MutatorExportCollisionModalGate =
        std::function<void(std::function<void(Core::ExportCollisionResolution)>)>;

    void setMutatorExportCollisionModalGate(MutatorExportCollisionModalGate gate);

    using MutatorHistoryGateModalGate = std::function<Core::MutatorHistoryGateChoice()>;

    void setMutatorHistoryGateModalGate(MutatorHistoryGateModalGate gate);

    // FR-51 unsaved/at-risk modal: Cancel / Discard / Persist (Store or Save As).
    using UnsavedEditConfirmModalGate =
        std::function<Core::UnsavedEditConfirmChoice(Core::UnsavedEditPersistKind persistKind)>;

    void setUnsavedEditConfirmModalGate(UnsavedEditConfirmModalGate gate);

    // STORE-after-INIT: Editor arms name-required + owns pending STORE (may be empty).
    using NameRequiredBeforeStoreRequest = std::function<void()>;
    void setNameRequiredBeforeStoreRequest(NameRequiredBeforeStoreRequest request);

    // Patch Mutator Flush (F): returns true for Continue, false for Cancel.
    using MutatorFlushConfirmModalGate = std::function<bool()>;

    void setMutatorFlushConfirmModalGate(MutatorFlushConfirmModalGate gate);

    // Patch Mutator Delete (D): returns true for Delete, false for Cancel.
    using MutatorDeleteConfirmModalGate = std::function<bool()>;

    void setMutatorDeleteConfirmModalGate(MutatorDeleteConfirmModalGate gate);

    using PatchSaveFilePicker = std::function<juce::File(juce::File suggestedFolder, juce::String suggestedStem)>;

    void setPatchSaveFilePicker(PatchSaveFilePicker picker);

    using PatchNameReconciliationPicker = Core::PatchFileNameReconciler::Picker;

    void setPatchNameReconciliationPicker(PatchNameReconciliationPicker picker);

    // Bank Utility EXPORT/IMPORT: OS folder pickers (reuse PatchFolderPicker), the ordered
    // Cancel/Continue confirm gate for IMPORT, and the progress-modal presenter. Forwarded
    // straight to the handler — it already exists by the time the editor wires these.
    void setBankExportFolderPicker(PatchFolderPicker picker);
    void setBankImportFolderPicker(PatchFolderPicker picker);

    using BankImportConfirmGate = std::function<bool()>;
    using BankPasteConfirmGate = std::function<bool(int sourceBank, int targetBank)>;
    using M1kpSiblingSyxOverwriteConfirmGate =
        std::function<bool(const juce::String& existingSyxFileName)>;

    void setBankImportConfirmGate(BankImportConfirmGate gate);
    void setBankExportOverwriteConfirmGate(BankImportConfirmGate gate);
    void setBankPasteConfirmGate(BankPasteConfirmGate gate);
    void setM1kpSiblingSyxOverwriteConfirmGate(M1kpSiblingSyxOverwriteConfirmGate gate);
    void setBankTransferProgressPresenter(Core::BankTransferProgressPresenter presenter);

    Core::PatchFileService& getPatchFileService() noexcept { return *patchFileService_; }
    const Core::PatchFileService& getPatchFileService() const noexcept { return *patchFileService_; }

    // Settings — system Init templates and Master utility (message thread).
    void savePatchAsInitTemplate();
    void saveMasterAsInitTemplate();
    void deletePatchInitTemplate();
    void deleteMasterInitTemplate();
    bool patchInitTemplateExists() const;
    bool masterInitTemplateExists() const;
    void initAllMasterModulesFromTemplate();
    bool loadMasterFromUserFile(const juce::File& file);
    // Decodes .m1km into packedOut (172 bytes) without touching the live master.
    // On failure publishes the MASTER load failed footer and returns false.
    bool tryDecodeMasterM1kmUserFile(const juce::File& file, juce::uint8* packedOut172);
    // Commits a previously decoded .m1km buffer after the Groups/cascade choice modal.
    // On failure publishes the MASTER load failed footer and returns false.
    bool commitMasterM1kmUserLoad(const juce::uint8* packed172, Core::MasterM1kmGroupsPolicy policy);
    void saveMasterToUserFile(const juce::File& file);

    // Settings — Patch Mutator mutation-history defrag (message thread).
    bool hasMutationHistory() const;
    void defragMutationHistory();

    // Unit-test seam — see ComboboxPatchSendDebouncer::flushPendingSynchronouslyForTests().
    void flushMasterEditSysExDebouncerForTests();

    // Drag-drop Computer Patches selection onto the editor (single .syx / folder / multi-mix).
    // Reject / success / cancel footers and browser restore are handled in Core.
    void loadDroppedComputerPatchFile(const juce::File& file);
    void loadDroppedComputerPatchSelection(const juce::StringArray& paths);

    void valueTreePropertyChanged(juce::ValueTree& treeWhosePropertyHasChanged,
                                 const juce::Identifier& property) override;
    void valueTreeChildAdded(juce::ValueTree& parentTree,
                            juce::ValueTree& childWhichHasBeenAdded) override;
    void valueTreeChildRemoved(juce::ValueTree& parentTree,
                              juce::ValueTree& childWhichHasBeenRemoved,
                              int indexFromWhichChildWasRemoved) override;
    void valueTreeChildOrderChanged(juce::ValueTree& parentTreeWhoseChildrenHaveChanged,
                                   int oldIndex, int newIndex) override;
    void valueTreeParentChanged(juce::ValueTree& treeWhoseParentHasChanged) override;
    void valueTreeRedirected(juce::ValueTree& treeWhichHasBeenChanged) override;

private:
    struct DeferredMidiPortSyncTimer final : juce::Timer
    {
        explicit DeferredMidiPortSyncTimer(PluginProcessor& processorIn);

        void startRetrySeries();

    private:
        static constexpr int kMaxAttempts_ = 4;

        void timerCallback() override;
        void scheduleNextAttempt();
        static int delayMsForAttempt(int attemptIndex);

        PluginProcessor& processor;
        int attemptIndex_ = 0;
    };

    struct MatrixModSysExCoalesceTimer final : juce::Timer
    {
        // Above stock Matrix-1000 SysEx gate (10 ms) so live edits do not saturate the wire.
        static constexpr int kCoalesceDelayMs = 40;

        explicit MatrixModSysExCoalesceTimer(Core::MatrixModBusParameterSysExDispatcher& dispatcherIn) noexcept
            : dispatcher_(dispatcherIn)
        {
        }

        void noteParameterChanged(const juce::String& parameterId)
        {
            const int busIndex = dispatcher_.busIndexForParameterId(parameterId);
            if (busIndex < 0)
                return;

            pendingBuses_.set(static_cast<size_t>(busIndex));

            if (!isTimerRunning())
                startTimer(kCoalesceDelayMs);
        }

        void cancelPending() noexcept
        {
            stopTimer();
            pendingBuses_.reset();
        }

    private:
        void timerCallback() override
        {
            stopTimer();

            for (int bus = 0; bus < Matrix1000Limits::kModulationBusCount; ++bus)
            {
                if (!pendingBuses_.test(static_cast<size_t>(bus)))
                    continue;

                pendingBuses_.reset(static_cast<size_t>(bus));
                dispatcher_.dispatchBus(bus);
            }
        }

        Core::MatrixModBusParameterSysExDispatcher& dispatcher_;
        std::bitset<Matrix1000Limits::kModulationBusCount> pendingBuses_;
    };

    static BusesProperties makeBusesProperties();
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void validatePluginDescriptorsAtStartup();

    // Construction phases (keep the constructor under the quality-gate thresholds).
    void createSysExDispatchers();
    void createInitAndFileServices();
    void createActionSubsystem();
    void createPatchMutatorEngine(Core::ActionExecutionHooks& hooks);
    void createModuleActionHandler(const Core::ActionExecutionHooks& hooks);
    void createPatchManagerActionHandler(const Core::ActionExecutionHooks& hooks);
    void createMutatorActionHandler();
    void finishConstructionSetup();

    void initializeMidiPortProperties();
    void initializeAudioProperties();
    void initializeHardwareLatencyProperty();
    void initializeComputerPatchesFolderProperty();
    void initializeComputerPatchesNamesPolicyProperty();
    void initializeUnsavedStatePolicyProperty();
    void initializeContextualHelpProperty();
    void initializeInfoMessageProperty();
    void initializeDeleteWarningPolicyProperty();
    void initializeUnsavedMutationsPolicyProperty();
    void initializeMatrix1000PatchesNamesModeProperty();
    void initializeEpromTypeProperties();
    void initializeSettingsPolicyProperties();
    void seedDeviceConnectionDefaultsFromMachine();
    void applyHardwareLatencyToHost();
    void notifyNonParameterStateChanged();
    void scheduleDeferredMidiPortSync();
    void scheduleDeferredMidiPortSyncForPluginHost();
    void syncMidiPortsFromStateImpl(bool reportOpenFailures, bool forceReopenPorts = false);
    void syncMidiInputPortFromState(bool reportOpenFailures, bool forceReopenPorts = false);
    void handleMidiDeviceListChanged();
    void installMidiDeviceListConnection();
    void syncMidiOutputPortFromState(bool reportOpenFailures, bool forceReopenPorts = false);
    bool arePersistedMidiPortsOpen() const;
    void initializePatchNameProperty();
    void rememberOverlayNameAfterRenameIfNeeded();
    void sendPatchNameRenameAudition();
    bool getInstrumentPathEnabled(const juce::MidiBuffer& midiMessages) const;
    void ensureAudioInputBusEnabled();
    int getAudioFromInputChannelCount() const noexcept;
    int getMainOutputChannelCount() const noexcept;
    void refreshAudioPassthroughLayout(double sampleRate);
    void syncAudioRuntimeFromState();
    static float dbToLinearGain(float gainDb) noexcept;
    void enableFileLoggingForSession();
    void closeLogFileForSession();
    void enableApvtsLogging();
    void disableApvtsLogging();
    void ensureDevelopmentLoggingStarted();
    void initializeDiagnosticLoggingProperty();
    void applyDiagnosticLoggingFromState();
    bool shouldEmitApvtsLogs() const;

    juce::String getThreadNameForLogging() const;
    static juce::String simplifyThreadNameForLogging(const juce::String& threadName);
    juce::String resolveParameterIdFromTree(juce::ValueTree& tree, const juce::Identifier& property) const;
    juce::String resolveParameterIdFromValueProperty(juce::ValueTree& tree, const juce::Identifier& property) const;
    juce::String getCanonicalParameterId(const juce::String& parameterId) const;
    juce::String findParameterIdInDirectTree(juce::ValueTree& tree) const;
    juce::String findParameterIdInParentTree(juce::ValueTree& tree) const;
    juce::String findParameterIdInChildren(juce::ValueTree& changedTree, const juce::var& newValue) const;

    void buildChoiceParameterMap();
    std::optional<juce::String> getChoiceLabel(const juce::String& parameterId, int value) const;
    juce::String getChoiceLabelForNumericValue(const juce::String& parameterId, const juce::var& newValue) const;
    juce::String resolveComputerPatchesSelectLabel(int selectedId) const;
    void handleBankNumberChange(const juce::String& parameterId);
    void handlePatchNumberChange(const juce::String& parameterId);
    void trackSuppressedPatchNumberChange(const juce::String& parameterId);
    bool clampPatchNumberIfOutOfRange(const juce::String& parameterId, int patchNumber, int clampedPatch);
    void applyAcceptedPatchNumberChange(const juce::String& parameterId, int clampedPatch);
    void sendPatchSelectionForAcceptedChange(int clampedPatch);
    void updateDevicePatchLoadContext();
    bool confirmPatchContextChangeGate(bool includeUnsavedEditWarning = true);
    bool confirmUnsavedEditGateIfNeeded();
    bool applyUnsavedEditConfirmChoice(Core::UnsavedEditConfirmChoice choice,
                                       Core::UnsavedEditPersistKind persistKind);
    bool requireMessageThreadForModalGate() const;
    bool runMutatorHistoryGateChoice();
    bool runMutatorExportForGate();
    void publishMutatorExportCancelledFooter();
    bool resolveMutatorExportCollision(const juce::File& folder, Core::MutatorActionResult& result);
    void applyRestoredPluginState(juce::ValueTree restoredState);
    void dispatchPatchOrMatrixModParameterChange(const juce::String& parameterId);
    void dispatchUnisonDetuneChange(const juce::String& parameterId);
    void dispatchMasterParameterChange(const juce::String& parameterId);
    void dispatchMutatorHistorySelectionChange(const juce::String& parameterId);
    void handleDeviceTypePropertyChange(const juce::String& propertyName);
    void applyInboundMasterDump(const std::vector<juce::uint8>& packedMaster);
    void cancelMasterEditSysExDebounce() noexcept;
    void commitMasterUserLoadToApvtsAndSynth();
    void firePendingMasterEditSysEx();
    void resyncSynthAfterEditorialUndoRedo();
    void beginEditorialResyncGranularMidiQuietPeriod();
    bool isEditorialResyncGranularMidiQuiet() const;
    void initializeClipboardPasteEnabledProperties();
    void refreshClipboardPasteEnabledProperties();
    void initializeClipboardFeedbackProperties();
    void refreshClipboardFeedbackProperties();
    void armClipboardFeedbackSession();
    void armBankCopyFeedbackPending();
    void clearBankCopyFeedbackPending();
    void disarmClipboardFeedbackSession();
    void notifyClipboardCrossPatchReadyFromPatchLoad();
    int getSelectedBankForClipboardTargets() const;
    void initializeMutatorRecipeState();
    void stripEphemeralMutatorStateForPersistence(juce::ValueTree& state);
    void resetEphemeralMutatorStateAfterSessionLoad();
    void initializeMutatorActionEnabledMirrorsForEmptyHistory();
    int getCurrentPatchNumberForMutator() const;
    Core::DeviceMemoryLimits getResolvedDeviceMemoryLimits() const;
    bool isMasterEditOutboundAllowed() const;
    void reconcilePatchManagerCoordinatesForDeviceType();
    void applyPreferredStandaloneAudioFromForDeviceType();
    void resetInternalPatchCoordinatesToDefaults();
    void buildPatchParameterIdSet();
    void buildMasterParameterIdSet();
    void buildMatrixModParameterIdSet();

    juce::UndoManager undoManager_;
    juce::AudioProcessorValueTreeState apvts;
    std::unique_ptr<Core::MidiActivityTracker> midiActivityTracker_;
    std::unique_ptr<Core::MidiOutboundQueue> outboundQueue_;
    std::unique_ptr<Core::ActiveNoteRegistry> activeNoteRegistry_;
    std::unique_ptr<Core::InstrumentMidiForwarder> instrumentForwarder_;
    std::unique_ptr<Core::AudioPassthroughProcessor> audioPassthroughProcessor_;
    std::unique_ptr<Core::KeyboardFromMidiInput> keyboardFromMidiInput_;
    std::atomic<float> inputGainLinear_{ 1.0f };
    double audioPassthroughSampleRate_ { 44100.0 };
    std::unique_ptr<MidiManager> midiManager;
    std::unique_ptr<Core::PatchModel> patchModel_;
    std::unique_ptr<Core::ApvtsPatchMapper> apvtsPatchMapper_;
    std::unique_ptr<Core::MasterModel> masterModel_;
    std::unique_ptr<Core::ApvtsMasterMapper> apvtsMasterMapper_;
    std::unique_ptr<Core::PatchNameSyncer> patchNameSyncer_;
    std::unique_ptr<Core::PatchParameterSysExDispatcher> patchParameterSysExDispatcher_;
    std::unique_ptr<Core::MasterParameterSysExDispatcher> masterParameterSysExDispatcher_;
    std::unique_ptr<Core::MatrixModBusParameterSysExDispatcher> matrixModBusParameterSysExDispatcher_;
    std::unique_ptr<MatrixModSysExCoalesceTimer> matrixModSysExCoalesceTimer_;
    std::unique_ptr<Core::ComboboxPatchSendDebouncer> masterEditSysExDebouncer_;
    std::unique_ptr<Core::MatrixModBusReorderService> matrixModBusReorderService_;
    std::unique_ptr<Core::MatrixModInitService> matrixModInitService_;
    std::unique_ptr<SysExParser> sysExParser_;
    std::unique_ptr<SysExDecoder> sysExDecoder_;
    std::unique_ptr<Core::InitTemplateLoader> initTemplateLoader_;
    std::unique_ptr<Core::MasterModuleInitService> masterModuleInitService_;
    std::unique_ptr<Core::PatchModuleInitService> patchModuleInitService_;
    std::unique_ptr<Core::PatchInitService> patchInitService_;
    std::unique_ptr<Core::PatchSelectionMidiSync> patchSelectionMidiSync_;
    std::unique_ptr<Core::ClipboardService> clipboardService_;
    bool clipboardFeedbackActive_ = false;
    bool clipboardFeedbackCrossPatchReady_ = false;
    bool clipboardFeedbackBankCopyPending_ = false;
    Core::PatchLoadContext clipboardFeedbackOriginContext_;

    std::unique_ptr<Core::DirtyPatchTracker> dirtyPatchTracker_;
    std::unique_ptr<Core::PatchFileService> patchFileService_;
    std::unique_ptr<Core::PatchMutatorEngine> patchMutatorEngine_;
    PatchFolderPicker patchFolderPicker_;
    MutatorExportFolderPicker mutatorExportFolderPicker_;
    MutatorDefragLimitModalGate mutatorDefragLimitModalGate_;
    MutatorExportCollisionModalGate mutatorExportCollisionModalGate_;
    MutatorHistoryGateModalGate mutatorHistoryGateModalGate_;
    UnsavedEditConfirmModalGate unsavedEditConfirmModalGate_;
    NameRequiredBeforeStoreRequest nameRequiredBeforeStoreRequest_;
    MutatorFlushConfirmModalGate mutatorFlushConfirmModalGate_;
    MutatorDeleteConfirmModalGate mutatorDeleteConfirmModalGate_;
    Core::PatchLoadContext patchLoadContext_;
    int lastKnownPatchNumber_ = 0;
    bool lastKnownPatchNumberInitialized_ = false;
    PatchSaveFilePicker patchSaveFilePicker_;
    PatchNameReconciliationPicker patchNameReconciliationPicker_;
    std::unique_ptr<Core::ModuleActionHandler> moduleActionHandler_;
    std::unique_ptr<Core::PatchManagerActionHandler> patchManagerActionHandler_;
    std::unique_ptr<Core::MutatorActionHandler> mutatorActionHandler_;
    std::unique_ptr<Core::ActionDispatcher> actionDispatcher_;
    std::map<juce::String, PluginDescriptors::ChoiceParameterDescriptor> choiceParameterMap_;
    std::unordered_set<juce::String> patchParameterIds_;
    std::unordered_set<juce::String> masterParameterIds_;
    std::unordered_set<juce::String> matrixModParameterIds_;
    bool suppressMatrixModParameterSysEx_ { false };
    bool suppressMasterParameterSysEx_ { false };
    bool suppressPatchParameterSysEx_ { false };
    bool suppressPatchSelectionMidiSync_ { false };
    bool suppressMutatorHistorySelectionDebounce_ { false };
    juce::uint32 editorialResyncGranularMidiQuietUntilMs_ { 0 };
    bool developmentLoggingStarted_ { false };
    bool diagnosticLoggingEnabled_ { false };
    std::uint32_t loggingInstanceId_ { 0 };
    std::unique_ptr<DeferredMidiPortSyncTimer> deferredMidiPortSyncTimer_;
    juce::MidiDeviceListConnection midiDeviceListConnection_;
    
    static constexpr int kThreadStopTimeoutMs_ {5000};

    JUCE_DECLARE_WEAK_REFERENCEABLE(PluginProcessor)
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginProcessor)
};
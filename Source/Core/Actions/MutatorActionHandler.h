#pragma once

#include <functional>

#include <juce_audio_processors/juce_audio_processors.h>

#include "Core/Actions/IActionHandler.h"
#include "Core/Services/PatchMutator/PatchMutatorEngine.h"
#include "Core/Util/ComboboxPatchSendDebouncer.h"

namespace Core
{

    // Routes Mutator panel action properties to PatchMutatorEngine (Story 7.4).
    // Extension points: Settings manual Defrag (Story 7.7 Phase B) via engine->defragHistory().
    class MutatorActionHandler final : public IActionHandler
    {
    public:
        using ExportFolderPicker = std::function<juce::File()>;
        using DefragLimitModalGate = std::function<void(std::function<void()>)>;
        using ExportCollisionModalGate =
            std::function<void(std::function<void(ExportCollisionResolution)>)>;
        // true = Continue (flush); false = Cancel / abort.
        using FlushConfirmModalGate = std::function<bool()>;
        // true = Delete; false = Cancel / abort.
        using DeleteConfirmModalGate = std::function<bool()>;

        struct Dependencies
        {
            juce::AudioProcessorValueTreeState& apvts;
            PatchMutatorEnginePort* engine = nullptr;
            ExportFolderPicker pickExportFolder;
            DefragLimitModalGate showDefragLimitModal;
            ExportCollisionModalGate showExportCollisionModal;
            FlushConfirmModalGate showFlushConfirmModal;
            DeleteConfirmModalGate showDeleteConfirmModal;
            int historySelectionDebounceMs = kComboboxPatchSendDebounceMs;
        };

        explicit MutatorActionHandler(Dependencies dependencies);

        void handleAction(const juce::String& propertyId, const juce::var& newValue) override;

        void onHistorySelectionChanged(bool rootSelectionChanged = false);

        // Drains a pending HISTORY audition (same path MUTATE/RETRY use in production).
        void flushHistorySelectionDebouncerForTests()
        {
            historySelectionDebouncer_.flushPendingSynchronously();
        }

    private:
        void handleMutate();
        void handleRetry();
        void handleCompare();
        void handleDelete();
        void handleClear();
        void handleExport();
        void handleHistoryPrevious();
        void handleHistoryNext();
        void propagateFooterMessage(const juce::String& message, const juce::String& severity);
        void handleEngineResult(const MutatorActionResult& result);

        juce::AudioProcessorValueTreeState& apvts_;
        PatchMutatorEnginePort* engine_;
        ExportFolderPicker pickExportFolder_;
        DefragLimitModalGate showDefragLimitModal_;
        ExportCollisionModalGate showExportCollisionModal_;
        FlushConfirmModalGate showFlushConfirmModal_;
        DeleteConfirmModalGate showDeleteConfirmModal_;
        ComboboxPatchSendDebouncer historySelectionDebouncer_;
    };

} // namespace Core

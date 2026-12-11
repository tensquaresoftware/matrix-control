#include "Core/Actions/MutatorActionHandler.h"

#include "Shared/Definitions/PluginDisplayNames.h"
#include "Shared/Definitions/PluginIDs.h"

namespace Core
{

    MutatorActionHandler::MutatorActionHandler(Dependencies dependencies)
        : apvts_(dependencies.apvts)
        , engine_(dependencies.engine)
        , pickExportFolder_(std::move(dependencies.pickExportFolder))
        , showDefragLimitModal_(std::move(dependencies.showDefragLimitModal))
        , showExportCollisionModal_(std::move(dependencies.showExportCollisionModal))
        , showFlushConfirmModal_(std::move(dependencies.showFlushConfirmModal))
        , showDeleteConfirmModal_(std::move(dependencies.showDeleteConfirmModal))
        , historySelectionDebouncer_(dependencies.historySelectionDebounceMs)
    {
    }

    void MutatorActionHandler::handleAction(const juce::String& propertyId, const juce::var&)
    {
        using namespace PluginIDs::PatchManagerSection::PatchMutatorModule::StandaloneWidgets;

        if (propertyId == kMutate)
            handleMutate();
        else if (propertyId == kRetry)
            handleRetry();
        else if (propertyId == kCompare)
            handleCompare();
        else if (propertyId == kDelete)
            handleDelete();
        else if (propertyId == kClear)
            handleClear();
        else if (propertyId == kExport)
            handleExport();
        else if (propertyId == kHistoryPrevious)
            handleHistoryPrevious();
        else if (propertyId == kHistoryNext)
            handleHistoryNext();
    }

    void MutatorActionHandler::onHistorySelectionChanged(bool rootSelectionChanged)
    {
        if (engine_ == nullptr)
            return;

        if (rootSelectionChanged)
            engine_->rebuildHistoryListMirrors();

        historySelectionDebouncer_.schedule([this]()
        {
            if (engine_ != nullptr)
                engine_->auditionSelectedHistoryEntry();
        });
    }

    void MutatorActionHandler::handleMutate()
    {
        if (engine_ == nullptr)
            return;

        // Apply a pending HISTORY audition before seeding from live.
        historySelectionDebouncer_.flushPendingSynchronously();
        handleEngineResult(engine_->mutate());
    }

    void MutatorActionHandler::handleRetry()
    {
        if (engine_ == nullptr)
            return;

        historySelectionDebouncer_.flushPendingSynchronously();
        handleEngineResult(engine_->retry());
    }

    void MutatorActionHandler::handleCompare()
    {
        if (engine_ == nullptr)
            return;

        // Drop a pending HISTORY audition so it cannot overwrite INITIAL after Compare locks.
        historySelectionDebouncer_.cancel();
        handleEngineResult(engine_->toggleCompare());
    }

    void MutatorActionHandler::handleDelete()
    {
        if (engine_ == nullptr)
            return;

        using namespace PluginIDs::PatchManagerSection::PatchMutatorModule::StateProperties;

        const bool deleteEnabled =
            static_cast<bool>(apvts_.state.getProperty(kDeleteEnabled, false));

        if (deleteEnabled && showDeleteConfirmModal_ && ! showDeleteConfirmModal_())
            return;

        handleEngineResult(engine_->deleteSelected());
    }

    void MutatorActionHandler::handleClear()
    {
        if (engine_ == nullptr)
            return;

        using namespace PluginIDs::PatchManagerSection::PatchMutatorModule::StateProperties;

        const bool historyNonEmpty =
            static_cast<bool>(apvts_.state.getProperty(kClearEnabled, false));

        if (historyNonEmpty && showFlushConfirmModal_ && ! showFlushConfirmModal_())
            return;

        handleEngineResult(engine_->clearHistory());
    }

    void MutatorActionHandler::handleExport()
    {
        if (engine_ == nullptr || ! pickExportFolder_)
            return;

        const juce::File folder = pickExportFolder_();
        if (! folder.isDirectory())
            return;

        const auto result = engine_->exportHistory(folder);

        if (result.exportCollisionModalRequested && showExportCollisionModal_)
        {
            showExportCollisionModal_([this, folder](ExportCollisionResolution resolution)
            {
                if (engine_ != nullptr)
                    handleEngineResult(engine_->exportHistoryResolved(folder, resolution));
            });
            return;
        }

        if (result.exportCollisionModalRequested)
        {
            propagateFooterMessage(
                PluginDisplayNames::PatchManagerSection::PatchMutatorModule::Messages::kExportCancelledFooter,
                "info");
            return;
        }

        handleEngineResult(result);
    }

    void MutatorActionHandler::handleHistoryPrevious()
    {
        if (engine_ == nullptr)
            return;

        engine_->advanceHistorySelection(false);
    }

    void MutatorActionHandler::handleHistoryNext()
    {
        if (engine_ == nullptr)
            return;

        engine_->advanceHistorySelection(true);
    }

    void MutatorActionHandler::propagateFooterMessage(const juce::String& message,
                                                      const juce::String& severity)
    {
        apvts_.state.setProperty("uiMessageText", message, nullptr);
        apvts_.state.setProperty("uiMessageSeverity", severity, nullptr);
    }

    void MutatorActionHandler::handleEngineResult(const MutatorActionResult& result)
    {
        if (! result.footerMessage.isEmpty())
            propagateFooterMessage(result.footerMessage, result.footerSeverity);

        if (result.defragModalRequested && showDefragLimitModal_)
        {
            showDefragLimitModal_([this]()
            {
                if (engine_ == nullptr)
                    return;

                handleEngineResult(engine_->defragHistory());
            });
        }
    }

} // namespace Core

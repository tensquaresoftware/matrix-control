#pragma once

#include "Shared/Definitions/PluginIDs.h"

namespace Core
{
    namespace MutatorUnsavedMutationsWarning
    {
        // Settings policy: prompt before leaving a patch with non-empty Mutator history
        // unless the user chose never-warn. Empty history is handled by the caller.
        inline bool shouldPrompt(int policyId) noexcept
        {
            using namespace PluginIDs::Settings::UnsavedMutationsPolicy;

            return policyId != kNeverWarn;
        }
    }
} // namespace Core

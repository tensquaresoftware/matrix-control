# JUCE audio plugin project (CMake). Do not remove cmake_minimum_required / project() order.
cmake_minimum_required(VERSION 3.22)

# IDE: compile_commands.json (Ninja / Makefile generators). Set before project() so generation picks it up.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Platform-specific configuration
if(APPLE)
    # Real host arch (uname -m): reliable on Apple Silicon even when CMake runs under Rosetta
    execute_process(COMMAND uname -m OUTPUT_VARIABLE HOST_ARCH OUTPUT_STRIP_TRAILING_WHITESPACE)
    # End-user floor: macOS 11 Big Sur (must be set before project()). Xcode 27 SDK
    # documents 12.0 as MinimumDeploymentTarget; 11.0 is intentional for older Intel Macs
    # and still accepted by the current clang. Revisit if a future Xcode rejects it.
    if(NOT CMAKE_OSX_DEPLOYMENT_TARGET)
        set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS version (Big Sur)")
    endif()
    # Architecture is set per-preset in CMakePresets.json (arm64 for Apple Silicon, x86_64 for Intel)
    if(NOT CMAKE_OSX_ARCHITECTURES)
        set(CMAKE_OSX_ARCHITECTURES "arm64" CACHE STRING "Build architectures for macOS (arm64 or x86_64)")
    endif()
    # Preset vs host consistency: avoid wrong preset for the current machine
    # - Apple Silicon: reject "macOS Intel" (native); use "macOS Intel-Rosetta"
    # - Mac Intel: reject "macOS Intel-Rosetta" and "macOS Apple Silicon" (ARM); use "macOS Intel" (native)
    if(HOST_ARCH STREQUAL "arm64")
        # Rosetta builds use .../Intel-Rosetta, so they do not match .../Intel/?$ at end of path.
        if(CMAKE_BINARY_DIR MATCHES "Builds/macOS/Intel/?$")
            message(FATAL_ERROR
                "On Apple Silicon, do not use the 'macOS Intel' preset (default-macos-x86_64; meant for native Mac Intel). Use 'macOS Intel-Rosetta' instead (preset default-macos-x86_64-rosetta): in Cursor select that preset. To list all presets: cmake --list-presets.")
        endif()
    elseif(HOST_ARCH STREQUAL "x86_64" OR HOST_ARCH STREQUAL "i386")
        if(CMAKE_BINARY_DIR MATCHES "Intel-Rosetta")
            message(FATAL_ERROR
                "On Mac Intel, do not use the 'macOS Intel-Rosetta' preset (default-macos-x86_64-rosetta; meant for Apple Silicon). Use 'macOS Intel' instead (preset default-macos-x86_64): in Cursor select that preset. To list all presets: cmake --list-presets.")
        endif()
        if(CMAKE_BINARY_DIR MATCHES "Builds/macOS/ARM/?$")
            message(FATAL_ERROR
                "On Mac Intel, do not use the 'macOS Apple Silicon' preset (default-macos-arm64). Use 'macOS Intel' instead (preset default-macos-x86_64): in Cursor select that preset. To list all presets: cmake --list-presets.")
        endif()
    endif()
    # Use Ninja generator on macOS if not specified
    if(NOT CMAKE_GENERATOR)
        find_program(NINJA_EXE ninja)
        if(NINJA_EXE)
            set(CMAKE_GENERATOR "Ninja" CACHE INTERNAL "")
        endif()
    endif()
elseif(WIN32)
    # Use Visual Studio generator on Windows if not specified (prefer VS 2026; CMake 4.2+)
    if(NOT CMAKE_GENERATOR)
        set(CMAKE_GENERATOR "Visual Studio 18 2026" CACHE INTERNAL "")
    endif()
endif()

project(Matrix-Control VERSION 1.0.0)

string(TIMESTAMP MATRIX_CONTROL_BUILD_DATE "%Y-%m-%d" UTC)
# FORCE: CMakeLists is SSOT for the prerelease label; without FORCE a stale cache keeps the old suffix.
set(MATRIX_CONTROL_PRERELEASE_SUFFIX "beta.5"
    CACHE STRING "Pre-release suffix appended to version (empty string for release builds)" FORCE)

# Windows ASIO (Steinberg): ON now that the countersigned licence is on file.
# Override: cmake -DMATRIX_CONTROL_ENABLE_ASIO=OFF ...
option(MATRIX_CONTROL_ENABLE_ASIO
    "Enable Steinberg ASIO in Windows builds (requires written Steinberg licence)"
    ON)

# BUILD_DATE must stay on PluginVersion.cpp only. Putting it on the Matrix-Control
# target invalidates every TU (including amalgamated JUCE modules) whenever CMake
# reconfigures on a new UTC day — e.g. Cursor CMake Tools configureOnOpen each morning.
set_source_files_properties(
    Source/Shared/Definitions/PluginVersion.cpp
    PROPERTIES
        COMPILE_DEFINITIONS "MATRIX_CONTROL_BUILD_DATE=\"${MATRIX_CONTROL_BUILD_DATE}\""
)

# =============================================================================
# PLUGIN COPY CONFIGURATION
# COPY_TO_SYSTEM_FOLDERS: ON/OFF — copies plugins to standard DAW scan locations
#   Windows: VST3 → C:\Program Files\Common Files\VST3\ (UAC prompt)
#   macOS: AU → ~/Library/Audio/Plug-Ins/Components/, VST3 → ~/Library/Audio/Plug-Ins/VST3/
#   Linux: VST3 → ~/.vst3/
# COPY_TO_ARTEFACTS_DIR: ON/OFF — copies build outputs to a central custom folder
#   (ARTEFACTS_DIR_WINDOWS/MACOS/LINUX, organized by platform and architecture)
# Default OFF so a public clone does not write maintainer paths. Opt in:
#   cmake --preset <name> -DUSER_COPY_TO_ARTEFACTS_DIR=ON -DARTEFACTS_DIR_MACOS=/path
#   or an untracked CMakeUserPresets.json (see CMakeUserPresets.json.example).
# Stale cache: cmake -U USER_COPY_TO_ARTEFACTS_DIR -U COPY_TO_ARTEFACTS_DIR, then reconfigure.
# =============================================================================

set(USER_COPY_TO_SYSTEM_FOLDERS ON CACHE BOOL "Default: copy plugins to system folders after build")
set(USER_COPY_TO_ARTEFACTS_DIR OFF CACHE BOOL "Default: copy build outputs to central artefacts folder")

set(COPY_TO_SYSTEM_FOLDERS ${USER_COPY_TO_SYSTEM_FOLDERS} CACHE BOOL "Copy plugins to system folders after build (all OS)" FORCE)
set(COPY_TO_ARTEFACTS_DIR ${USER_COPY_TO_ARTEFACTS_DIR} CACHE BOOL "Copy build outputs to central artefacts folder (organized by platform/architecture)" FORCE)

set(ARTEFACTS_DIR_WINDOWS "" CACHE PATH "Optional artefacts destination on Windows (used only if USER_COPY_TO_ARTEFACTS_DIR=ON)")
set(ARTEFACTS_DIR_MACOS   "" CACHE PATH "Optional artefacts destination on macOS (used only if USER_COPY_TO_ARTEFACTS_DIR=ON)")
set(ARTEFACTS_DIR_LINUX   "" CACHE PATH "Optional artefacts destination on Linux (used only if USER_COPY_TO_ARTEFACTS_DIR=ON)")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optional extra JUCE search roots after -DJUCE_DIR / env JUCE_DIR. Leave empty
# for a public clone; set locally if you keep JUCE outside the usual locations.
set(JUCE_DIR_WINDOWS "")
set(JUCE_DIR_MACOS   "")
set(JUCE_DIR_LINUX   "")

# Flat checkout (…/JUCE-9/modules) or nested zip (…/JUCE-9/JUCE/modules).
function(matrix_resolve_juce_dir input_path out_var)
    if(input_path STREQUAL "")
        set(${out_var} "" PARENT_SCOPE)
        return()
    endif()
    if(EXISTS "${input_path}/modules" AND EXISTS "${input_path}/CMakeLists.txt")
        set(${out_var} "${input_path}" PARENT_SCOPE)
    elseif(EXISTS "${input_path}/JUCE/modules" AND EXISTS "${input_path}/JUCE/CMakeLists.txt")
        set(${out_var} "${input_path}/JUCE" PARENT_SCOPE)
    else()
        set(${out_var} "" PARENT_SCOPE)
    endif()
endfunction()

# Reference JUCE: priority cache (preset/-D), then ENV, then workspace per-OS, then platform default
# Portable logic - works on any platform regardless of where the project was generated
set(JUCE_DIR_CANDIDATE "")
set(_MATRIX_JUCE_TRY_PATHS "")
if(DEFINED JUCE_DIR AND NOT JUCE_DIR STREQUAL "")
    list(APPEND _MATRIX_JUCE_TRY_PATHS "${JUCE_DIR}")
endif()
if(DEFINED ENV{JUCE_DIR} AND NOT "$ENV{JUCE_DIR}" STREQUAL "")
    list(APPEND _MATRIX_JUCE_TRY_PATHS "$ENV{JUCE_DIR}")
endif()
if(WIN32)
    list(APPEND _MATRIX_JUCE_TRY_PATHS "${JUCE_DIR_WINDOWS}" "C:/Program Files/JUCE")
elseif(APPLE)
    list(APPEND _MATRIX_JUCE_TRY_PATHS "${JUCE_DIR_MACOS}" "/Applications/JUCE")
elseif(UNIX)
    list(APPEND _MATRIX_JUCE_TRY_PATHS "${JUCE_DIR_LINUX}" "/usr/local/JUCE")
endif()

foreach(_MATRIX_JUCE_TRY IN LISTS _MATRIX_JUCE_TRY_PATHS)
    matrix_resolve_juce_dir("${_MATRIX_JUCE_TRY}" _MATRIX_JUCE_RESOLVED)
    if(NOT _MATRIX_JUCE_RESOLVED STREQUAL "")
        set(JUCE_DIR_CANDIDATE "${_MATRIX_JUCE_RESOLVED}")
        break()
    endif()
endforeach()
unset(_MATRIX_JUCE_TRY_PATHS)
unset(_MATRIX_JUCE_TRY)
unset(_MATRIX_JUCE_RESOLVED)

if(JUCE_DIR_CANDIDATE STREQUAL "")
    message(FATAL_ERROR "JUCE not found. Set JUCE_DIR (e.g. export JUCE_DIR=/Applications/JUCE) or use -DJUCE_DIR=/path/to/JUCE")
endif()

set(JUCE_DIR "${JUCE_DIR_CANDIDATE}" CACHE PATH "Path to JUCE installation" FORCE)

if(NOT EXISTS "${JUCE_DIR}/modules")
    message(FATAL_ERROR "JUCE not found at ${JUCE_DIR}. Check JUCE_DIR path.")
endif()

add_subdirectory(${JUCE_DIR} "${CMAKE_BINARY_DIR}/JUCE")

# ============================================================================
# BINARY DATA (Fonts)
# ============================================================================

juce_add_binary_data(PluginFonts
    HEADER_NAME PluginFontsData.h
    NAMESPACE PluginFontsData
    SOURCES
        Assets/Fonts/PTSansNarrow-Regular.ttf
        Assets/Fonts/PTSansNarrow-Bold.ttf
        Assets/Fonts/Orbitron-Bold.ttf
        Assets/Fonts/Montserrat-Regular.ttf
        Assets/Fonts/Montserrat-Bold.ttf
        Assets/Fonts/Inter-Regular.ttf
        Assets/Fonts/Inter-Medium.ttf
        Assets/Fonts/Inter-Bold.ttf
        Assets/Fonts/JetBrainsMono-Regular.ttf
)

# ============================================================================
# SOURCE FILES
# Add your new .cpp files here (keep them sorted alphabetically for clarity)
# ============================================================================

set(PLUGIN_SOURCES
    # Core
    Source/Core/PluginProcessor.cpp
    Source/Core/PluginProcessorAudio.cpp
    Source/Core/PluginProcessorClipboard.cpp
    Source/Core/PluginProcessorInitTemplates.cpp
    Source/Core/PluginProcessorConstruction.cpp
    Source/Core/PluginProcessorGates.cpp
    Source/Core/PluginProcessorMidiPorts.cpp
    Source/Core/PluginProcessorParameters.cpp
    Source/Core/PluginProcessorState.cpp
    Source/Core/PluginProcessorValueTree.cpp
    Source/Core/PluginProcessorDiagnosticLogging.cpp
    Source/Core/Audio/AudioPassthroughProcessor.cpp
    Source/Core/Audio/AudioInputSourceCatalog.cpp
    Source/Core/Audio/AudioFromSourceSync.cpp
    Source/Core/Audio/AudioDeviceProfiles.cpp
    Source/Core/Audio/HardwareLatency.cpp
    Source/Core/Audio/InstrumentMidiForwarder.cpp
    Source/Core/Audio/StandaloneAudioInputRouter.cpp
    Source/Core/MIDI/KeyboardFromMidiInput.cpp
    Source/Core/MIDI/MidiDevicePresence.cpp
    Source/Core/Init/InitDefaults.cpp
    Source/Core/Init/InitTemplateLoader.cpp
    Source/Core/Init/InitTemplateWriter.cpp
    Source/Core/Init/MasterModuleInitService.cpp
    Source/Core/Init/PatchModuleInitService.cpp
    Source/Core/Init/PatchInitService.cpp
    Source/Core/Init/MatrixModInitService.cpp
    Source/Core/Factories/ApvtsFactory.cpp
    Source/Core/Models/ApvtsMasterMapper.cpp
    Source/Core/Models/ApvtsPatchMapper.cpp
    Source/Core/Models/MasterModel.cpp
    Source/Core/Models/MidiChannelMasterCodec.cpp
    Source/Core/Models/PatchNameSyncer.cpp
    Source/Core/Models/PackedFieldCodec.cpp
    Source/Core/Models/PatchModel.cpp
    Source/Core/Services/ClipboardService.cpp
    Source/Core/Services/ClipboardModulePasteHelpers.cpp
    Source/Core/Services/ClipboardFeedbackResolver.cpp
    Source/Core/Services/DirtyPatchTracker.cpp
    Source/Core/Services/SessionPersistencePolicy.cpp
    Source/Core/Services/PatchMutator/MutationHistoryStore.cpp
    Source/Core/Services/PatchMutator/MutationNaming.cpp
    Source/Core/Services/PatchMutator/HistoryDefragService.cpp
    Source/Core/Services/PatchMutator/MutationAlgorithm.cpp
    Source/Core/Services/PatchMutator/MutationPolicy.cpp
    Source/Core/Services/PatchMutator/MutationPitchPolicy.cpp
    Source/Core/Services/PatchMutator/MutationMatrixModPolicy.cpp
    Source/Core/Services/PatchMutator/MutationMatrixModOpeners.cpp
    Source/Core/Services/PatchMutator/MutationPostApply.cpp
    Source/Core/Services/PatchMutator/PatchMutatorEngine.cpp
    Source/Core/Services/PatchMutator/PatchMutatorEngineActions.cpp
    Source/Core/Services/PatchMutator/PatchMutatorEngineHistory.cpp
    Source/Core/Services/PatchMutator/PatchLoadContext.cpp
    Source/Core/Util/ComboboxPatchSendDebouncer.cpp
    Source/Core/Services/ClipboardPasteEnabledResolver.cpp
    Source/Core/Services/DeviceMemoryLimits.cpp
    Source/Core/Services/DeviceTypeRegistry.cpp
    Source/Core/Services/DeviceConnectionMachineDefaults.cpp
    Source/Core/Services/GettingStartedMachineDefaults.cpp
    Source/Core/Services/EpromTypePolicy.cpp
    Source/Core/Services/PatchFileService.cpp
    Source/Core/Services/PatchFileServiceSelection.cpp
    Source/Core/Services/PatchFileServiceMutatorExport.cpp
    Source/Core/Services/PatchM1kpCodec.cpp
    Source/Core/Services/MasterM1kmCodec.cpp
    Source/Core/Services/MasterFileAssess.cpp
    Source/Core/Services/MasterM1kmLoadPolicy.cpp
    Source/Core/Services/PatchFileNameSanitizer.cpp
    Source/Core/Services/PatchNameOverlayStore.cpp
    Source/Core/Services/PatchNameResolver.cpp
    Source/Core/Services/BankImportPlanner.cpp
    Source/Core/Services/PatchNameEditRules.cpp
    Source/Core/Services/Matrix1000FactoryPatchNames.cpp
    Source/Core/Services/PatchFileNameReconciler.cpp
    Source/Core/Actions/ActionDispatcher.cpp
    Source/Core/Actions/ActionPropertyRegistry.cpp
    Source/Core/Actions/ModuleActionHandler.cpp
    Source/Core/Actions/PatchManagerActionHandler.cpp
    Source/Core/Actions/PatchManagerActionHandlerSnapshot.cpp
    Source/Core/Actions/PatchManagerActionHandlerInternalPatches.cpp
    Source/Core/Actions/PatchManagerActionHandlerInitSentinel.cpp
    Source/Core/Actions/PatchManagerActionHandlerHeaderClick.cpp
    Source/Core/Actions/PatchManagerActionHandlerComputerBrowser.cpp
    Source/Core/Actions/PatchManagerActionHandlerComputerDrop.cpp
    Source/Core/Actions/PatchManagerActionHandlerComputerLoadSave.cpp
    Source/Core/Actions/PatchManagerActionHandlerComputerNameReapply.cpp
    Source/Core/Actions/PatchManagerActionHandlerM1kpSiblingSave.cpp
    Source/Core/Actions/PatchManagerActionHandlerDeviceLoad.cpp
    Source/Core/Actions/PatchManagerActionHandlerBankExport.cpp
    Source/Core/Actions/PatchManagerActionHandlerBankImport.cpp
    Source/Core/Actions/PatchManagerActionHandlerBankImportWrite.cpp
    Source/Core/Actions/PatchManagerActionHandlerBankCopyPaste.cpp
    Source/Core/Actions/MutatorActionHandler.cpp
    Source/Core/Factories/ApvtsValidator.cpp
    Source/Core/Factories/ApvtsLayoutBuilder.cpp
    Source/Shared/Definitions/PluginHelpers.cpp
    Source/Shared/Definitions/PluginVersion.cpp
    Source/Shared/Definitions/PluginDescriptors.cpp
    Source/Shared/Definitions/PluginDescriptorsMasterEdit.cpp
    Source/Shared/Definitions/PluginDescriptorsPatchEdit.cpp
    Source/Shared/Definitions/PluginDescriptorsPatchEditVcfVca.cpp
    Source/Shared/Definitions/PluginDescriptorsPatchEditFmRamp.cpp
    Source/Shared/Definitions/PluginDescriptorsPatchEditEnvelopes.cpp
    Source/Shared/Definitions/PluginDescriptorsPatchEditEnvelope3.cpp
    Source/Shared/Definitions/PluginDescriptorsPatchEditLfo.cpp
    Source/Shared/Definitions/PluginDescriptorsMatrixModulation.cpp
    Source/Shared/Definitions/PluginDescriptorsPatchManager.cpp
    Source/GUI/PluginEditor.cpp
    Source/GUI/PluginEditorAlerts.cpp
    Source/GUI/PluginEditorTimers.cpp
    Source/GUI/PluginEditorPatchBindings.cpp
    Source/GUI/PluginEditorBankBindings.cpp
    Source/GUI/PluginEditorUiConstruction.cpp
    Source/GUI/PluginEditorWindows.cpp
    Source/GUI/PluginEditorSettingsOverlay.cpp
    Source/GUI/PluginEditorSettings.cpp
    Source/GUI/PluginEditorSettingsDiagnostic.cpp
    Source/GUI/PluginEditorSettingsDevice.cpp
    Source/GUI/PluginEditorSettingsAppearance.cpp
    Source/GUI/PluginEditorGettingStarted.cpp
    Source/GUI/PluginEditorSkinScale.cpp
    Source/GUI/PluginEditorHeader.cpp
    Source/GUI/PluginEditorAudio.cpp
    Source/GUI/PluginEditorFileDragDrop.cpp
    Source/GUI/About/AboutPanel.cpp
    Source/GUI/About/AboutWindow.cpp
    Source/GUI/Dialogs/BankTransferProgressDialog.cpp
    Source/GUI/Dialogs/DialogMatrixHelpers.cpp
    Source/GUI/Dialogs/EpromTypePromptDialog.cpp
    Source/GUI/Dialogs/EpromTypePromptDialogLayout.cpp
    Source/GUI/Dialogs/GettingStartedWizardDialog.cpp
    Source/GUI/Dialogs/GettingStartedWizardDialogControls.cpp
    Source/GUI/Dialogs/GettingStartedWizardDialogDevice.cpp
    Source/GUI/Dialogs/MasterInitConfirmDialog.cpp
    Source/GUI/Dialogs/MasterM1kmLoadChoiceDialog.cpp
    Source/GUI/Dialogs/MatrixOrderedConfirmDialog.cpp
    Source/GUI/Dialogs/MutatorHistoryDefragConfirmDialog.cpp
    Source/GUI/Factories/WidgetFactory.cpp
    Source/GUI/Factories/DimensionFactory.cpp
    Source/GUI/Factories/DimensionFactoryBuilders.cpp
    Source/GUI/Helpers/GrayedControlHelper.cpp
    Source/GUI/Helpers/StrigUnisonGateHelper.cpp
    Source/GUI/Helpers/ApvtsUndoableParameterAttachments.cpp
    Source/GUI/Helpers/CompareLockBinder.cpp
    Source/GUI/Helpers/ContextualHelpBinder.cpp
    Source/GUI/Helpers/ClipboardFeedbackButtonBinding.cpp
    Source/GUI/Helpers/LockDimmingFilm.cpp
    Source/GUI/Factories/WidgetFactoryValidator.cpp
    Source/GUI/Layout/WidgetDimensionRegistry.cpp
    
    # Core - MIDI Communication Layer
    Source/Core/MIDI/Ports/MidiInputPort.cpp
    Source/Core/MIDI/Ports/MidiOutputPort.cpp
    Source/Core/MIDI/Transport/MidiSender.cpp
    Source/Core/MIDI/Transport/MidiReceiver.cpp
    Source/Core/MIDI/EditorPath.cpp
    Source/Core/MIDI/MasterParameterSysExDispatcher.cpp
    Source/Core/MIDI/MatrixModBusParameterSysExDispatcher.cpp
    Source/Core/MIDI/MatrixModBusReorderService.cpp
    Source/Core/MIDI/MidiActivityTracker.cpp
    Source/Core/MIDI/MidiManager.cpp
    Source/Core/MIDI/MidiManagerPorts.cpp
    Source/Core/MIDI/MidiManagerOutbound.cpp
    Source/Core/MIDI/MidiManagerAsyncPatch.cpp
    Source/Core/MIDI/MidiManagerAsyncMaster.cpp
    Source/Core/MIDI/MidiManagerDeviceInquiry.cpp
    Source/Core/MIDI/MidiManagerDeviceInquiryFallback.cpp
    Source/Core/MIDI/MidiManagerUnisonDetune.cpp
    Source/Core/MIDI/MidiManagerPanic.cpp
    Source/Core/MIDI/MidiPortOpenFeedback.cpp
    Source/Core/MIDI/PatchParameterSysExDispatcher.cpp
    Source/Core/MIDI/PatchSelectionMidiSync.cpp
    Source/Core/MIDI/Queue/MidiOutboundQueue.cpp
    Source/Core/MIDI/Queue/SysExDelayProfile.cpp
    Source/Core/MIDI/Queue/SysExInterMessageDelay.cpp
    Source/Core/MIDI/SysEx/SysExParser.cpp
    Source/Core/MIDI/SysEx/SysExDecoder.cpp
    Source/Core/MIDI/SysEx/SysExEncoder.cpp
    
    # GUI - Skins
    Source/GUI/Skins/Skin.cpp
    Source/GUI/Skins/SkinColourAccessors.cpp
    Source/GUI/Skins/SkinZoneOverlay.cpp
    Source/GUI/Skins/Dev/DevSkinColourElementList.cpp
    # Product Minimal variants (Skin::create) — not Skin-Designer-only
    Source/GUI/Skins/Dev/DevSkinMinimalSeedBlack.cpp
    Source/GUI/Skins/Dev/DevSkinMinimalSeedCream.cpp
    
    # GUI - Looks
    Source/GUI/Looks/LookBuilders.cpp
    Source/GUI/Looks/LookBuildersMultiSet.cpp
    Source/GUI/Looks/TypographyStyles.cpp
    
    # GUI - Main Component
    Source/GUI/MainComponent.cpp
    
    # GUI - Panels
    Source/GUI/Panels/MainComponent/FooterPanel/FooterPanel.cpp
    Source/GUI/Panels/MainComponent/FooterPanel/FooterPanelStickyMessage.cpp
    Source/GUI/Panels/MainComponent/HeaderPanel/HeaderPanel.cpp
    Source/GUI/Panels/MainComponent/HeaderPanel/HeaderPanelLayout.cpp
    Source/GUI/Panels/MainComponent/HeaderPanel/HeaderPanelSetup.cpp
    Source/GUI/Settings/AudioDeviceSetupSync.cpp
    Source/GUI/Settings/SettingsAudioPage.cpp
    Source/GUI/Settings/SettingsAudioPageDevices.cpp
    Source/GUI/Settings/SettingsAudioPageLayout.cpp
    Source/GUI/Settings/SettingsMidiPage.cpp
    Source/GUI/Settings/MasterLoadFailureRow.cpp
    Source/GUI/Settings/SettingsPanel.cpp
    Source/GUI/Settings/SettingsPanelMasterStatus.cpp
    Source/GUI/Settings/SettingsPanelSetup.cpp
    Source/GUI/Settings/SettingsPanelDevice.cpp
    Source/GUI/Settings/SettingsTabRail.cpp
    Source/GUI/Settings/SettingsWindow.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/BodyPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/MasterEditPanel/MasterEditPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/MasterEditPanel/Modules/MidiPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/MasterEditPanel/Modules/MiscPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/MasterEditPanel/Modules/VibratoPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/MatrixModulationPanel/MatrixModulationPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/MatrixModulationPanel/MatrixModulationPanelContextualHelp.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditBottomModulesPanel/PatchEditBottomModulesPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditBottomModulesPanel/Modules/Env1Panel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditBottomModulesPanel/Modules/Env2Panel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditBottomModulesPanel/Modules/Env3Panel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditBottomModulesPanel/Modules/Lfo1Panel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditBottomModulesPanel/Modules/Lfo2Panel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditDisplaysPanel/Modules/EnvelopeDisplayApvtsBinding.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditDisplaysPanel/Modules/TrackGeneratorDisplayApvtsBinding.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditDisplaysPanel/Modules/PatchNameDisplayPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditDisplaysPanel/PatchEditDisplaysPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditTopModulesPanel/PatchEditTopModulesPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditTopModulesPanel/Modules/Dco1Panel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditTopModulesPanel/Modules/Dco2Panel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditTopModulesPanel/Modules/FmTrackPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditTopModulesPanel/Modules/RampPortamentoPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditTopModulesPanel/Modules/VcfVcaPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/PatchManagerPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/BankUtilityPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/BankUtilityPanelSetup.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/ComputerPatchesPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/ComputerPatchesPanelContextualHelp.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/InternalPatchesPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/InternalPatchesPanelSetup.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/PatchMutatorPanel.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/PatchMutatorPanelContextualHelp.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/PatchMutatorPanelHistory.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/PatchMutatorPanelLayout.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/PatchManagerPanel/Modules/PatchMutatorPanelSetup.cpp
    Source/GUI/Panels/MainComponent/BodyPanel/SharedPanel/SharedPanel.cpp
    
    # GUI - Panels - Reusable
    Source/GUI/Panels/Reusable/BaseModulePanel.cpp
    Source/GUI/Panels/Reusable/ModulePanelConfigBuilder.cpp
    
    # GUI - Widgets
    Source/GUI/Widgets/Button.cpp
    Source/GUI/Widgets/ComboBox.cpp
    Source/GUI/Widgets/ComboBoxControlPainter.cpp
    Source/GUI/Widgets/HierarchicalComboBox.cpp
    Source/GUI/Widgets/HierarchicalPopupMenu.cpp
    Source/GUI/Widgets/HierarchicalPopupMenuLayout.cpp
    Source/GUI/Widgets/HierarchicalPopupMenuPainting.cpp
    Source/GUI/Widgets/Toggle.cpp
    Source/GUI/Widgets/EnvelopeDisplay.cpp
    Source/GUI/Widgets/GroupLabel.cpp
    Source/GUI/Widgets/HorizontalSeparator.cpp
    Source/GUI/Widgets/Label.cpp
    Source/GUI/Widgets/Logo.cpp
    Source/GUI/Widgets/HeaderLogoPopupMenu.cpp
    Source/GUI/Widgets/HeaderLogoPopupMenuFlyout.cpp
    Source/GUI/Widgets/HeaderLogoPopupMenuItems.cpp
    Source/GUI/Widgets/HeaderLogoPopupMenuLayout.cpp
    Source/GUI/Widgets/HeaderLogoPopupMenuPainting.cpp
    Source/GUI/Widgets/ModulationBusCell.cpp
    Source/GUI/Widgets/ModulationBusHeader.cpp
    Source/GUI/Widgets/ModuleHeader.cpp
    Source/GUI/Widgets/ModuleHeaderTitleClick.cpp
    Source/GUI/Widgets/MultiColumnPopupMenu.cpp
    Source/GUI/Widgets/NumberBox.cpp
    Source/GUI/Widgets/ParameterCell.cpp
    Source/GUI/Widgets/Led.cpp
    Source/GUI/Widgets/PeakIndicator.cpp
    Source/GUI/Widgets/PatchNameDisplay.cpp
    Source/GUI/Widgets/PatchNameDisplayPaint.cpp
    Source/GUI/Widgets/PatchNameDisplayInput.cpp
    Source/GUI/Widgets/PopupMenuBase.cpp
    Source/GUI/Widgets/PopupMenuCustomScrollBar.cpp
    Source/GUI/Widgets/PopupMenuOutsideDismissWatcher.cpp
    Source/GUI/Widgets/PopupMenuPositioner.cpp
    Source/GUI/Widgets/PopupMenuRenderer.cpp
    Source/GUI/Widgets/ScrollablePopupMenu.cpp
    Source/GUI/Widgets/SectionHeader.cpp
    Source/GUI/Widgets/Slider.cpp
    Source/GUI/Widgets/SliderEditing.cpp
    Source/GUI/Widgets/TrackGeneratorDisplay.cpp
    
    # Shared
    Source/Shared/ProjectPaths.cpp

    # Loggers
    Source/Core/Loggers/MidiLogger.cpp
    Source/Core/Loggers/MidiLoggerFormatting.cpp
    Source/Core/Loggers/ApvtsLogger.cpp
    Source/Core/Loggers/ApvtsLoggerFormatting.cpp
    Source/Core/Loggers/LogSessionHeader.cpp
)

# ============================================================================
# UNIT TEST RUNNER (console app)
# Unit tests use juce::UnitTest and must NOT be linked into AU/VST3/Standalone
# (static UnitTest registrars crash some hosts). They build into a dedicated
# console target instead. Enable with -DMC_BUILD_TESTS=ON, then:
#   cmake --build <buildDir> --target Matrix-Control_Tests
#   "<buildDir>/Matrix-Control_Tests_artefacts/<config>/Matrix-Control Tests"
# Only Core sources under test are compiled here — no GUI, no plugin target.
# ============================================================================
option(MC_BUILD_TESTS "Build the Matrix-Control unit test runner" OFF)

# Dev author tool: Matrix-Control Skin Designer + Standalone Dev thin-bridge receiver.
# Keep OFF for Release user packaging / AU / VST3. Enable for local invent work:
#   cmake --preset macos-debug-arm64 -DMC_BUILD_SKIN_DESIGNER=ON
option(MC_BUILD_SKIN_DESIGNER "Build Skin Designer app and Standalone Dev skin receiver" OFF)

# Legacy aliases (accept -DMATRIX_BUILD_*=ON from older scripts/docs).
option(MATRIX_BUILD_TESTS "Deprecated alias for MC_BUILD_TESTS" OFF)
option(MATRIX_BUILD_SKIN_DESIGNER "Deprecated alias for MC_BUILD_SKIN_DESIGNER" OFF)
if(MATRIX_BUILD_TESTS)
    set(MC_BUILD_TESTS ON CACHE BOOL "Build the Matrix-Control unit test runner" FORCE)
endif()
if(MATRIX_BUILD_SKIN_DESIGNER)
    set(MC_BUILD_SKIN_DESIGNER ON CACHE BOOL "Build Skin Designer app and Standalone Dev skin receiver" FORCE)
endif()

# Shared Dev-layer + editor client sources (no BridgeServer — Standalone-only).
set(MATRIX_SKIN_DEV_LAYER_SOURCES
    Source/GUI/Skins/SkinZoneOverlay.cpp
    Source/GUI/Skins/Dev/DevSkinApplier.cpp
    Source/GUI/Skins/Dev/DevSkinBridgeClient.cpp
    Source/GUI/Skins/Dev/DevSkinBridgeProtocol.cpp
    Source/GUI/Skins/Dev/DevSkinBridgeSession.cpp
    Source/GUI/Skins/Dev/DevSkinColourElementList.cpp
    Source/GUI/Skins/Dev/DevSkinInventory.cpp
    Source/GUI/Skins/Dev/DevSkinJson.cpp
    Source/GUI/Skins/Dev/DevSkinJsonMapping.cpp
    Source/GUI/Skins/Dev/DevSkinKeyNames.cpp
    Source/GUI/Skins/Dev/DevSkinLayer.cpp
    Source/GUI/Skins/Dev/DevSkinLayerCreate.cpp
    Source/GUI/Skins/Dev/DevSkinLayerPastille.cpp
    Source/GUI/Skins/Dev/DevSkinPaletteCatalog.cpp
    Source/GUI/Skins/Dev/DevSkinSession.cpp
    Source/GUI/Skins/Dev/DevSkinSsotSeed.cpp
    Source/GUI/Skins/Dev/DevSkinKindCodec.cpp
    Source/GUI/Skins/Dev/DevSkinMinimalSeedBlack.cpp
    Source/GUI/Skins/Dev/DevSkinMinimalSeedCream.cpp
    Source/GUI/Skins/Dev/DevSkinStandalonePaintState.cpp
)

set(MATRIX_SKIN_DEV_RECEIVER_SOURCES
    Source/GUI/Skins/Dev/DevSkinReceiverController.cpp
)

if(MC_BUILD_TESTS)
    juce_add_console_app(Matrix-Control_Tests PRODUCT_NAME "Matrix-Control Tests")

    target_compile_definitions(Matrix-Control_Tests PRIVATE
        $<$<CONFIG:Debug>:MC_DEV_MIDI_LOG=1>
        $<$<CONFIG:Debug>:MC_DEV_APVTS_LOG=1>
        $<$<NOT:$<CONFIG:Debug>>:MC_DEV_MIDI_LOG=0>
        $<$<NOT:$<CONFIG:Debug>>:MC_DEV_APVTS_LOG=0>
    )

    target_sources(Matrix-Control_Tests PRIVATE
        Tests/TestMain.cpp
        Tests/Unit/ClipboardServiceTests.cpp
        Tests/Unit/ClipboardBankServiceTests.cpp
        Tests/Unit/ClipboardFeedbackResolverTests.cpp
        Tests/Unit/DirtyPatchTrackerTests.cpp
        Tests/Unit/PluginProcessorCloseGateTests.cpp
        Tests/Unit/MutatorUnsavedMutationsWarningPolicyTests.cpp
        Tests/Unit/StandaloneWindowPlacementTests.cpp
        Tests/Unit/MutationHistoryStoreTests.cpp
        Tests/Unit/MutationNamingTests.cpp
        Tests/Unit/HistoryDefragServiceTests.cpp
        Tests/Unit/MutationAlgorithmTests.cpp
        Tests/Unit/MutationCalibrationTests.cpp
        Tests/Unit/MutationAntiSilenceTests.cpp
        Tests/Unit/MutationPlayabilityOracle.cpp
        Tests/Unit/MutationPlayabilityCorpusTests.cpp
        Tests/Unit/MutationFilterPathRearmTests.cpp
        Tests/Unit/PatchMutatorEngineTestSupport.cpp
        Tests/Unit/PatchMutatorEngineMutateTests.cpp
        Tests/Unit/PatchMutatorEngineRetryTests.cpp
        Tests/Unit/PatchMutatorEngineSyncAuditionTests.cpp
        Tests/Unit/PatchMutatorEngineCompareSnapshotTests.cpp
        Tests/Unit/PatchMutatorEngineDeleteClearTests.cpp
        Tests/Unit/PatchMutatorEngineDefragTests.cpp
        Tests/Unit/PatchMutatorEngineDefragRecoveryEnabledTests.cpp
        Tests/Unit/PatchMutatorEngineExportTests.cpp
        Tests/Unit/PatchMutatorEngineEnabledResetAdvanceTests.cpp
        Tests/Unit/PatchMutatorEngineAdvanceTests.cpp
        Tests/Unit/PatchLoadContextTests.cpp
        Tests/Unit/Matrix1000FactoryPatchNamesTests.cpp
        Tests/Unit/MutatorRecipePersistenceTests.cpp
        Tests/Unit/SessionPersistencePolicyTests.cpp
        Tests/Unit/ComboboxPatchSendDebouncerTests.cpp
        Tests/Unit/ClipboardPasteEnabledResolverTests.cpp
        Tests/Unit/ApvtsMasterMapperTests.cpp
        Tests/Unit/HostParameterNameUniquenessTests.cpp
        Tests/Unit/UnisonKeyboardModePolicyTests.cpp
        Tests/Unit/MidiChannelMasterCodecTests.cpp
        Tests/Unit/DeviceMemoryLimitsTests.cpp
        Tests/Unit/DeviceTypeRegistryTests.cpp
        Tests/Unit/DeviceInquiryTriggerTests.cpp
        Tests/Unit/DeviceInquiryCaptureFilterTests.cpp
        Tests/Unit/Matrix6MasterResponseFilterTests.cpp
        Tests/Unit/Matrix6MasterFallbackPolicyTests.cpp
        Tests/Unit/Matrix6MasterFallbackMidiManagerTests.cpp
        Tests/Unit/DeviceVersionDisplayFormatTests.cpp
        Tests/Unit/DropPathParseTests.cpp
        Tests/Unit/DeviceAudioInputPreferenceTests.cpp
        Tests/Unit/EditorOutboundGateTests.cpp
        Tests/Unit/LockDimmingFilmPolicyTests.cpp
        Tests/Unit/ContextualHelpOverlayTests.cpp
        Tests/Unit/SettingsMasterStatusTests.cpp
        Tests/Unit/StickyInfoMessagePolicyTests.cpp
        Tests/Unit/InitDefaultsTests.cpp
        Tests/Unit/InitTemplateLoaderTests.cpp
        Tests/Unit/InitTemplateWriterTests.cpp
        Tests/Unit/MasterM1kmCodecTests.cpp
        Tests/Unit/MasterFileAssessTests.cpp
        Tests/Unit/MasterM1kmCommitPathTests.cpp
        Tests/Unit/InitTemplateSentinelSaveTests.cpp
        Tests/Unit/ApvtsPatchMapperTests.cpp
        Tests/Unit/PluginVersionTests.cpp
        Tests/Unit/ProjectPathsTests.cpp
        Tests/Unit/PatchNameSyncerTests.cpp
        Tests/Unit/MasterModelTests.cpp
        Tests/Unit/MidiActivityTrackerTests.cpp
        Tests/Unit/MidiManagerTests.cpp
        Tests/Unit/MidiManagerProgramChangeChannelTests.cpp
        Tests/Unit/MidiManagerUnisonDetuneTests.cpp
        Tests/Unit/UnisonDetuneDispatchTests.cpp
        Tests/Unit/MidiManagerRealtimeTests.cpp
        Tests/Unit/PatchModelTests.cpp
        Tests/Unit/SysExEncoderTests.cpp
        Tests/Unit/MasterParameterSysExDispatcherTests.cpp
        Tests/Unit/MasterEditSysExDebounceTests.cpp
        Tests/Unit/MasterPullOnConnectTests.cpp
        Tests/Unit/MatrixModBusParameterSysExDispatcherTests.cpp
        Tests/Unit/MatrixModBusReorderServiceTests.cpp
        Tests/Unit/MasterModuleInitServiceTests.cpp
        Tests/Unit/PatchModuleInitServiceTests.cpp
        Tests/Unit/PatchManagerActionHandlerTestSupport.cpp
        Tests/Unit/PatchManagerActionHandlerBasicTests.cpp
        Tests/Unit/PatchManagerActionHandlerStoreSentinelTests.cpp
        Tests/Unit/PatchManagerActionHandlerBankCopyPasteTests.cpp
        Tests/Unit/PatchManagerActionHandlerBankReclickTests.cpp
        Tests/Unit/PatchManagerActionHandlerGateTests.cpp
        Tests/Unit/PatchManagerActionHandlerUnsavedChantier2Tests.cpp
        Tests/Unit/PatchManagerActionHandlerDeferredGateTests.cpp
        Tests/Unit/PatchManagerActionHandlerBrowserTests.cpp
        Tests/Unit/PatchManagerActionHandlerSaveTests.cpp
        Tests/Unit/PatchManagerActionHandlerM1kpSaveTests.cpp
        Tests/Unit/PatchManagerActionHandlerM1kpNameTests.cpp
        Tests/Unit/PatchManagerActionHandlerLoadTests.cpp
        Tests/Unit/PatchManagerActionHandlerDropLoadTests.cpp
        Tests/Unit/PatchManagerActionHandlerDropLoadExtrasTests.cpp
        Tests/Unit/PatchManagerActionHandlerDropLoadReviewTests.cpp
        Tests/Unit/PatchManagerActionHandlerBankExportFilenameTests.cpp
        Tests/Unit/PatchManagerActionHandlerHeaderClickTests.cpp
        Tests/Unit/ModuleHeaderTitleColourTests.cpp
        Tests/Unit/NumberBoxDisabledBackgroundColourTests.cpp
        Tests/Unit/SkinColourSubstrateTests.cpp
        Tests/Unit/SkinChromeDecorrelationTests.cpp
        Tests/Unit/SkinColourWiringTests.cpp
        Tests/Unit/SkinColourWiringCoverageTests.cpp
        Tests/Unit/SkinZoneRegistryOverlayTests.cpp
        Tests/Unit/SkinZoneMapLayerTests.cpp
        Tests/Unit/DevSkinZoneMapPackJsonTests.cpp
        Tests/Unit/ColourSetModelTests.cpp
        Tests/Unit/DevSkinLayerJsonTests.cpp
        Tests/Unit/DevSkinStarterKitTests.cpp
        Tests/Unit/DevSkinSessionJsonSyncTests.cpp
        Tests/Unit/DevSkinSessionImportWatchTests.cpp
        Tests/Unit/DevSkinWorkspaceFilesTests.cpp
        Tests/Unit/DevSkinColourSetLabelsTests.cpp
        Tests/Unit/DevSkinMappingLinkGroupsTests.cpp
        Tests/Unit/DevSkinLaunchProductTests.cpp
        Tests/Unit/DevSkinCompiledSeedInventoryTests.cpp
        Tests/Unit/DevSkinMatrixTests.cpp
        Tests/Unit/DevSkinPendingPastilleTests.cpp
        Tests/Unit/SkinDesignerPaletteOrderTests.cpp
        Tests/Unit/SkinDesignerMappingModePolicyTests.cpp
        Tests/Unit/SkinDesignerMappingLinkGroupsTests.cpp
        Tests/Unit/SkinDesignerMappingsColumnFilterTests.cpp
        Tests/Unit/SkinDesignerMappingsSortErgoTests.cpp
        Tests/Unit/SkinDesignerChromeLayoutTests.cpp
        Tests/Unit/SkinDesignerColourPickerTests.cpp
        Tests/Unit/SkinDesignerHistoryTests.cpp
        Tools/SkinDesigner/SkinDesignerHistory.cpp
        Tools/SkinDesigner/SkinDesignerChromePanel.cpp
        Tools/SkinDesigner/SkinDesignerColourPicker.cpp
        Tools/SkinDesigner/SkinDesignerSkinsPanel.cpp
        Tools/SkinDesigner/SkinDesignerStepper.cpp
        Tests/Unit/SliderZoneSeedTests.cpp
        Tests/Unit/SkinCreamChromaTests.cpp
        Tests/Unit/SkinTonesCatalogTests.cpp
        Tests/Unit/ProgressBarUcsSeedTests.cpp
        Tests/Unit/PatchManagerActionHandlerComputerNavigationTests.cpp
        Tests/Unit/PatchManagerActionHandlerNavDebounceTests.cpp
        Tests/Unit/PatchFileServiceTests.cpp
        Tests/Unit/PatchFileServiceM1kpTests.cpp
        Tests/Unit/PatchFileServiceAssessTests.cpp
        Tests/Unit/PatchFileServiceMutatorExportTests.cpp
        Tests/Unit/PatchFileNameSanitizerTests.cpp
        Tests/Unit/PatchNameOverlayStoreTests.cpp
        Tests/Unit/PatchNameResolverTests.cpp
        Tests/Unit/BankImportPlannerTests.cpp
        Tests/Unit/PatchNameEditRulesTests.cpp
        Tests/Unit/PatchFileNameReconcilerTests.cpp
        Tests/Unit/MutatorActionHandlerTests.cpp
        Tests/Unit/MutatorActionHandlerHistoryAuditionTests.cpp
        Tests/Unit/MutatorActionHandlerDefragTests.cpp
        Tests/Unit/ModuleActionHandlerTests.cpp
        Tests/Unit/MatrixModInitServiceTests.cpp
        Tests/Unit/UndoManagerApvtsSpikeTests.cpp
        Tests/Unit/UndoManagerDisplayGestureTests.cpp
        Tests/Unit/UndoManagerModuleBulkTestSupport.cpp
        Tests/Unit/UndoManagerModuleBulkTests.cpp
        Tests/Unit/UndoManagerMatrixModReorderTests.cpp
        Tests/Unit/UndoManagerEditorialUndoApiTests.cpp
        Tests/Unit/EditorialUndoRedoShortcutTests.cpp
        Tests/Unit/EditorChromeShortcutTests.cpp
        Tests/Unit/UndoManagerMatrixModSourceChoiceTests.cpp
        Tests/Unit/UndoManagerEditorialUndoMidiTests.cpp
        Tests/Unit/UndoManagerCheckpointPolicyTests.cpp
        Tests/Unit/UndoManagerDirtyStateTests.cpp
        Tests/Unit/UndoManagerSliderArrowTests.cpp
        Tests/Unit/SliderValueEntryTests.cpp
        Tests/Unit/SliderValueEntryApvtsTests.cpp
        Tests/Unit/PatchParameterSysExDispatcherTests.cpp
        Tests/Unit/PatchParameterSysExComplianceTests.cpp
        Tests/Unit/MatrixModBusParameterSysExComplianceTests.cpp
        Tests/Unit/MasterParameterSysExComplianceTests.cpp
        Tests/Unit/EditorPathTests.cpp
        Tests/Unit/AudioPassthroughProcessorTests.cpp
        Tests/Unit/AudioFromSourceSyncTests.cpp
        Tests/Unit/SceneAudioSafetyTests.cpp
        Tests/Unit/AudioDevicePreferredSetupTests.cpp
        Tests/Unit/AudioDeviceProfilesTests.cpp
        Tests/Unit/AudioDeviceProfilesHotPlugTests.cpp
        Tests/Unit/AudioInputSourceCatalogTests.cpp
        Tests/Unit/HardwareLatencyTests.cpp
        Tests/Unit/InstrumentMidiForwarderTests.cpp
        Tests/Unit/KeyboardFromMidiInputTests.cpp
        Tests/Unit/MidiPortOpenFeedbackTests.cpp
        Tests/Unit/MidiPortOpenFailurePropagationTests.cpp
        Tests/Unit/MidiPortStateCoherenceTests.cpp
        Tests/Unit/MidiDevicePresenceMatchTests.cpp
        Tests/Unit/MidiPortRoutingPropertyTests.cpp
        Tests/Unit/MidiOutboundQueueTests.cpp
        Tests/Unit/RealtimeQueuePressureMonitorTests.cpp
        Tests/Unit/SysExDelayProfileTests.cpp
        Tests/Unit/EpromTypePolicyTests.cpp
        Tests/Unit/PresenceCheckPolicyTests.cpp
        Tests/Unit/DeviceSetupDeviceRowTests.cpp
        Tests/Unit/MatrixModalCopyTests.cpp
        Tests/Unit/SettingsTabsShellTests.cpp
        Tests/Unit/DiagnosticLoggingSettingsTests.cpp
        Tests/Unit/LogLayoutSampleFilesTests.cpp
        Tests/Unit/WindowsAsioDeviceTypeTests.cpp
        Tests/Unit/LinuxJackDeviceTypeTests.cpp
        Tests/Unit/DeviceConnectionMachineDefaultsTests.cpp
        Tests/Unit/GettingStartedSettingsContractTests.cpp
        Tests/Unit/GettingStartedWizardContractTests.cpp
        Tests/Unit/GettingStartedFlagsContractTests.cpp
        Tests/Unit/MidiPortComboPopulationTests.cpp
        Tests/Unit/ComboBoxLiveRefreshTests.cpp
        Tests/Unit/ComboBoxPopupMarkTests.cpp
        Tests/Unit/ComboBoxPopupAutoWidthTests.cpp
        Tests/Unit/ComboBoxPopupModeTests.cpp
        Tests/Unit/PopupMenuCustomScrollBarTests.cpp
        Tests/Unit/SysExInterMessageDelayTests.cpp
        Tests/Unit/SysExParserTests.cpp
        Tests/Unit/WidgetDimensionRegistryTests.cpp
        Tests/Unit/ModulePanelConfigBuilderTests.cpp
        Tests/Unit/ActionDispatcherTests.cpp

        Source/GUI/Layout/WidgetDimensionRegistry.cpp
        Source/GUI/Looks/LookBuilders.cpp
        Source/GUI/Looks/LookBuildersMultiSet.cpp
        Source/GUI/Looks/TypographyStyles.cpp
        Source/GUI/Panels/Reusable/ModulePanelConfigBuilder.cpp
        Source/GUI/Skins/Skin.cpp
        Source/GUI/Skins/SkinColourAccessors.cpp
        Source/GUI/Skins/SkinZoneOverlay.cpp
        Source/GUI/Skins/Dev/DevSkinApplier.cpp
        Source/GUI/Skins/Dev/DevSkinBridgeProtocol.cpp
        Source/GUI/Skins/Dev/DevSkinBridgeSession.cpp
        Source/GUI/Skins/Dev/DevSkinColourElementList.cpp
        Source/GUI/Skins/Dev/DevSkinInventory.cpp
        Source/GUI/Skins/Dev/DevSkinJson.cpp
        Source/GUI/Skins/Dev/DevSkinJsonMapping.cpp
        Source/GUI/Skins/Dev/DevSkinKeyNames.cpp
        Source/GUI/Skins/Dev/DevSkinLayer.cpp
        Source/GUI/Skins/Dev/DevSkinLayerCreate.cpp
        Source/GUI/Skins/Dev/DevSkinLayerPastille.cpp
        Source/GUI/Skins/Dev/DevSkinPaletteCatalog.cpp
        Source/GUI/Skins/Dev/DevSkinSession.cpp
        Source/GUI/Skins/Dev/DevSkinSsotSeed.cpp
        Source/GUI/Skins/Dev/DevSkinKindCodec.cpp
        Source/GUI/Skins/Dev/DevSkinMinimalSeedBlack.cpp
        Source/GUI/Skins/Dev/DevSkinMinimalSeedCream.cpp
        Source/GUI/Skins/Dev/DevSkinStandalonePaintState.cpp
        Source/GUI/Widgets/Button.cpp
        Source/GUI/Widgets/ComboBox.cpp
        Source/GUI/Widgets/ComboBoxControlPainter.cpp
        Source/GUI/Widgets/HorizontalSeparator.cpp
        Source/GUI/Widgets/Label.cpp
        Source/GUI/Widgets/Led.cpp
        Source/GUI/Widgets/Logo.cpp
        Source/GUI/Widgets/ModuleHeader.cpp
        Source/GUI/Widgets/ModuleHeaderTitleClick.cpp
        Source/GUI/Widgets/MultiColumnPopupMenu.cpp
        Source/GUI/Widgets/ParameterCell.cpp
        Source/GUI/Widgets/PeakIndicator.cpp
        Source/GUI/Helpers/ClipboardFeedbackButtonBinding.cpp
        Source/GUI/Helpers/GrayedControlHelper.cpp
        Source/GUI/Helpers/LockDimmingFilm.cpp
        Source/GUI/Widgets/PopupMenuBase.cpp
        Source/GUI/Widgets/PopupMenuCustomScrollBar.cpp
        Source/GUI/Widgets/PopupMenuOutsideDismissWatcher.cpp
        Source/GUI/Widgets/PopupMenuPositioner.cpp
        Source/GUI/Widgets/PopupMenuRenderer.cpp
        Source/GUI/Widgets/ScrollablePopupMenu.cpp
        Source/GUI/Widgets/Slider.cpp
        Source/GUI/Widgets/SliderEditing.cpp
        Source/GUI/Factories/WidgetFactory.cpp
        Source/GUI/Factories/WidgetFactoryValidator.cpp
        Source/GUI/Factories/DimensionFactory.cpp
        Source/GUI/Factories/DimensionFactoryBuilders.cpp
        Source/GUI/Helpers/ApvtsUndoableParameterAttachments.cpp
        Tests/Unit/MigratedModulePanelLayouts.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchManager.cpp
        Source/Core/Init/InitDefaults.cpp
        Source/Core/Init/InitTemplateLoader.cpp
        Source/Core/Init/InitTemplateWriter.cpp
        Source/Core/Init/MasterModuleInitService.cpp
        Source/Core/Init/PatchModuleInitService.cpp
        Source/Core/Init/PatchInitService.cpp
        Source/Core/Init/MatrixModInitService.cpp
        Source/Core/Models/ApvtsMasterMapper.cpp
        Source/Core/Models/ApvtsPatchMapper.cpp
        Source/Core/Models/MasterModel.cpp
        Source/Core/Models/MidiChannelMasterCodec.cpp
        Source/Core/Models/PatchModel.cpp
        Source/Core/Services/ClipboardService.cpp
        Source/Core/Services/ClipboardModulePasteHelpers.cpp
        Source/Core/Services/ClipboardFeedbackResolver.cpp
        Source/Core/Services/DirtyPatchTracker.cpp
        Source/Core/Services/SessionPersistencePolicy.cpp
        Source/Core/Services/PatchMutator/MutationHistoryStore.cpp
        Source/Core/Services/PatchMutator/MutationNaming.cpp
        Source/Core/Services/PatchMutator/HistoryDefragService.cpp
        Source/Core/Services/PatchMutator/MutationAlgorithm.cpp
        Source/Core/Services/PatchMutator/MutationPolicy.cpp
        Source/Core/Services/PatchMutator/MutationPitchPolicy.cpp
        Source/Core/Services/PatchMutator/MutationMatrixModPolicy.cpp
    Source/Core/Services/PatchMutator/MutationMatrixModOpeners.cpp
        Source/Core/Services/PatchMutator/MutationPostApply.cpp
        Source/Core/Services/PatchMutator/PatchMutatorEngine.cpp
        Source/Core/Services/PatchMutator/PatchMutatorEngineActions.cpp
        Source/Core/Services/PatchMutator/PatchMutatorEngineHistory.cpp
        Source/Core/Services/PatchMutator/PatchLoadContext.cpp
        Source/Core/Util/ComboboxPatchSendDebouncer.cpp
        Source/Core/Factories/ApvtsFactory.cpp
        Source/Core/Factories/ApvtsValidator.cpp
        Source/Core/Factories/ApvtsLayoutBuilder.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchManager.cpp
        Source/Core/Services/ClipboardPasteEnabledResolver.cpp
        Source/Core/Services/DeviceMemoryLimits.cpp
        Source/Core/Services/DeviceTypeRegistry.cpp
    Source/Core/Services/EpromTypePolicy.cpp
        Source/Core/Services/GettingStartedMachineDefaults.cpp
        Source/Core/Services/PatchFileService.cpp
    Source/Core/Services/PatchFileServiceSelection.cpp
        Source/Core/Services/PatchFileServiceMutatorExport.cpp
        Source/Core/Services/PatchM1kpCodec.cpp
        Source/Core/Services/MasterM1kmCodec.cpp
        Source/Core/Services/MasterFileAssess.cpp
        Source/Core/Services/MasterM1kmLoadPolicy.cpp
        Source/Core/Services/PatchFileNameSanitizer.cpp
        Source/Core/Services/PatchNameOverlayStore.cpp
        Source/Core/Services/PatchNameResolver.cpp
        Source/Core/Services/BankImportPlanner.cpp
        Source/Core/Services/PatchNameEditRules.cpp
        Source/Core/Services/Matrix1000FactoryPatchNames.cpp
        Source/Core/Services/PatchFileNameReconciler.cpp
        Source/Core/Actions/ActionDispatcher.cpp
        Source/Core/Actions/ActionPropertyRegistry.cpp
        Source/Core/Actions/ModuleActionHandler.cpp
        Source/Core/Actions/PatchManagerActionHandler.cpp
        Source/Core/Actions/PatchManagerActionHandlerSnapshot.cpp
        Source/Core/Actions/PatchManagerActionHandlerInternalPatches.cpp
        Source/Core/Actions/PatchManagerActionHandlerInitSentinel.cpp
        Source/Core/Actions/PatchManagerActionHandlerHeaderClick.cpp
        Source/Core/Actions/PatchManagerActionHandlerComputerBrowser.cpp
        Source/Core/Actions/PatchManagerActionHandlerComputerDrop.cpp
        Source/Core/Actions/PatchManagerActionHandlerComputerLoadSave.cpp
        Source/Core/Actions/PatchManagerActionHandlerComputerNameReapply.cpp
        Source/Core/Actions/PatchManagerActionHandlerM1kpSiblingSave.cpp
        Source/Core/Actions/PatchManagerActionHandlerDeviceLoad.cpp
        Source/Core/Actions/PatchManagerActionHandlerBankExport.cpp
        Source/Core/Actions/PatchManagerActionHandlerBankImport.cpp
        Source/Core/Actions/PatchManagerActionHandlerBankImportWrite.cpp
        Source/Core/Actions/PatchManagerActionHandlerBankCopyPaste.cpp
        Source/Core/Actions/MutatorActionHandler.cpp
        Source/Core/Models/PatchNameSyncer.cpp
        Source/Core/Models/PackedFieldCodec.cpp
        Source/Core/Audio/AudioPassthroughProcessor.cpp
        Source/Core/Audio/AudioInputSourceCatalog.cpp
        Source/Core/Audio/AudioFromSourceSync.cpp
        Source/Core/Audio/AudioDeviceProfiles.cpp
        Source/Core/Audio/StandaloneAudioInputRouter.cpp
        Source/Core/Audio/StandaloneAudioInputRouterStubs.cpp
        Source/Core/Audio/HardwareLatency.cpp
        Source/Core/Audio/InstrumentMidiForwarder.cpp
        Source/Core/MIDI/KeyboardFromMidiInput.cpp
        Source/Core/MIDI/MidiDevicePresence.cpp
        Source/Core/MIDI/EditorPath.cpp
        Source/Core/MIDI/MidiActivityTracker.cpp
        Source/Core/MIDI/MidiManager.cpp
        Source/Core/MIDI/MidiManagerPorts.cpp
        Source/Core/MIDI/MidiManagerOutbound.cpp
        Source/Core/MIDI/MidiManagerAsyncPatch.cpp
        Source/Core/MIDI/MidiManagerAsyncMaster.cpp
        Source/Core/MIDI/MidiManagerDeviceInquiry.cpp
        Source/Core/MIDI/MidiManagerDeviceInquiryFallback.cpp
        Source/Core/MIDI/MidiManagerUnisonDetune.cpp
        Source/Core/MIDI/MidiManagerPanic.cpp
        Source/Core/MIDI/MidiPortOpenFeedback.cpp
        Source/Core/MIDI/MasterParameterSysExDispatcher.cpp
        Source/Core/MIDI/MatrixModBusParameterSysExDispatcher.cpp
        Source/Core/MIDI/MatrixModBusReorderService.cpp
        Source/Core/MIDI/PatchParameterSysExDispatcher.cpp
        Source/Core/MIDI/PatchSelectionMidiSync.cpp
        Source/Core/MIDI/Ports/MidiInputPort.cpp
        Source/Core/MIDI/Ports/MidiOutputPort.cpp
        Source/Core/MIDI/Transport/MidiReceiver.cpp
        Source/Core/MIDI/Transport/MidiSender.cpp
        Source/Core/MIDI/Queue/MidiOutboundQueue.cpp
        Source/Core/MIDI/Queue/SysExDelayProfile.cpp
        Source/Core/MIDI/Queue/SysExInterMessageDelay.cpp
        Source/Core/MIDI/SysEx/SysExParser.cpp
        Source/Core/MIDI/SysEx/SysExDecoder.cpp
        Source/Core/MIDI/SysEx/SysExEncoder.cpp
        Source/Core/Loggers/MidiLogger.cpp
        Source/Core/Loggers/MidiLoggerFormatting.cpp
        Source/Core/Loggers/ApvtsLogger.cpp
        Source/Core/Loggers/ApvtsLoggerFormatting.cpp
        Source/Core/Loggers/LogSessionHeader.cpp
        Source/Shared/Definitions/PluginDescriptors.cpp
        Source/Shared/Definitions/PluginDescriptorsMasterEdit.cpp
        Source/Shared/Definitions/PluginDescriptorsMatrixModulation.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEdit.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEditVcfVca.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEditFmRamp.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEditEnvelopes.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEditEnvelope3.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEditLfo.cpp
        Source/Shared/Definitions/PluginHelpers.cpp
        Source/Shared/Definitions/PluginVersion.cpp
        Source/Shared/ProjectPaths.cpp
    )

    target_include_directories(Matrix-Control_Tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Source
        ${CMAKE_CURRENT_SOURCE_DIR}/Tests/Unit
    )

    target_compile_definitions(Matrix-Control_Tests PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_STANDALONE_APPLICATION=1
        JUCE_MODAL_LOOPS_PERMITTED=1
        MATRIX_TEST_FIXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/Tests/Fixtures"
        MATRIX_CONTROL_PROJECT_VERSION="${PROJECT_VERSION}"
        MATRIX_CONTROL_PRERELEASE_SUFFIX="${MATRIX_CONTROL_PRERELEASE_SUFFIX}"
    )

    target_link_libraries(Matrix-Control_Tests PRIVATE
        PluginFonts
        juce::juce_audio_processors
        juce::juce_audio_devices
        juce::juce_core
        juce::juce_gui_basics
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
    )

    # Dev tool: regenerate Tests/Fixtures/Matrix-Control/Init/PatchInit.syx and MasterInit.syx from descriptor defaults.
    juce_add_console_app(GenerateInitFixtures PRODUCT_NAME "GenerateInitFixtures")

    target_sources(GenerateInitFixtures PRIVATE
        Tests/Tools/GenerateInitFixtures.cpp
        Source/Core/Factories/ApvtsLayoutBuilder.cpp
        Source/Core/Models/ApvtsMasterMapper.cpp
        Source/Core/Models/ApvtsPatchMapper.cpp
        Source/Core/Models/MasterModel.cpp
        Source/Core/Models/MidiChannelMasterCodec.cpp
        Source/Core/Models/PatchModel.cpp
        Source/Core/Models/PackedFieldCodec.cpp
        Source/Core/MIDI/SysEx/SysExEncoder.cpp
        Source/Core/MIDI/SysEx/SysExParser.cpp
        Source/Core/Loggers/MidiLogger.cpp
        Source/Core/Loggers/MidiLoggerFormatting.cpp
        Source/Core/Loggers/LogSessionHeader.cpp
        Source/Shared/Definitions/PluginDescriptors.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEdit.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEditVcfVca.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEditFmRamp.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEditEnvelopes.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEditEnvelope3.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchEditLfo.cpp
        Source/Shared/Definitions/PluginDescriptorsMasterEdit.cpp
        Source/Shared/Definitions/PluginDescriptorsMatrixModulation.cpp
        Source/Shared/Definitions/PluginDescriptorsPatchManager.cpp
        Source/Shared/Definitions/PluginHelpers.cpp
        Source/Shared/Definitions/PluginVersion.cpp
        Source/Shared/ProjectPaths.cpp
    )

    target_include_directories(GenerateInitFixtures PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Source
    )

    target_compile_definitions(GenerateInitFixtures PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_STANDALONE_APPLICATION=1
    )

    target_link_libraries(GenerateInitFixtures PRIVATE
        juce::juce_audio_processors
        juce::juce_core
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
    )
endif()

# ============================================================================
# PLUGIN CONFIGURATION
# ============================================================================

# Platform-specific plugin formats (filter out AU on Windows)
set(PLUGIN_FORMATS_LIST AU VST3 Standalone)
if(NOT APPLE)
    # Remove AU from formats on non-Apple platforms
    string(REPLACE "AU " "" PLUGIN_FORMATS_LIST "${PLUGIN_FORMATS_LIST}")
    string(REPLACE " AU" "" PLUGIN_FORMATS_LIST "${PLUGIN_FORMATS_LIST}")
    string(REPLACE "AU" "" PLUGIN_FORMATS_LIST "${PLUGIN_FORMATS_LIST}")
    string(STRIP "${PLUGIN_FORMATS_LIST}" PLUGIN_FORMATS_LIST)
endif()

if(WIN32)
    set(COPY_PLUGIN_AFTER_BUILD_VALUE FALSE)
else()
    set(COPY_PLUGIN_AFTER_BUILD_VALUE ${COPY_TO_SYSTEM_FOLDERS})
endif()

juce_add_plugin(Matrix-Control
    COMPANY_NAME "Ten Square Software"
    COMPANY_COPYRIGHT "2026 © Ten Square Software"
    COMPANY_WEBSITE "https://github.com/tensquaresoftware"
    COMPANY_EMAIL "tensquaresoftware@gmail.com"
    BUNDLE_ID "com.TenSquareSoftware.Matrix-Control"
    PLUGIN_MANUFACTURER_CODE Tssf
    PLUGIN_CODE Mcpi
    FORMATS ${PLUGIN_FORMATS_LIST}
    PRODUCT_NAME "Matrix-Control"
	PLUGIN_NAME "Matrix-Control"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD ${COPY_PLUGIN_AFTER_BUILD_VALUE}
    VST3_CATEGORIES Instrument
    AU_MAIN_TYPE kAudioUnitType_MusicDevice
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "Lets Matrix-Control monitor your synthesizer through an input on your audio interface."
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Assets/Icons/Matrix-Control-Icon.png"
)

target_sources(Matrix-Control PRIVATE
    ${PLUGIN_SOURCES}
)

target_sources(Matrix-Control_Standalone PRIVATE
    Source/Core/Audio/StandaloneAudioDeviceProfileRestore.cpp
    Source/Core/Audio/StandaloneAudioInputRouterStandalone.cpp
    Source/Standalone/MatrixControlStandaloneApp.cpp
    Source/Standalone/StandaloneTitleBarDoubleClick.cpp
)

if(APPLE)
    target_sources(Matrix-Control_Standalone PRIVATE
        Source/Standalone/StandaloneTitleBarDoubleClick_mac.mm
    )
endif()

target_compile_definitions(Matrix-Control_Standalone PRIVATE
    JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1
)

if(MC_BUILD_SKIN_DESIGNER)
    # Shared apply helpers for PluginEditor overlay (no receiver listen socket in AU/VST3).
    target_sources(Matrix-Control PRIVATE
        Source/GUI/Skins/Dev/DevSkinApplier.cpp
        Source/GUI/Skins/Dev/DevSkinBridgeProtocol.cpp
        Source/GUI/Skins/Dev/DevSkinBridgeSession.cpp
        Source/GUI/Skins/Dev/DevSkinInventory.cpp
        Source/GUI/Skins/Dev/DevSkinJson.cpp
        Source/GUI/Skins/Dev/DevSkinJsonMapping.cpp
        Source/GUI/Skins/Dev/DevSkinKeyNames.cpp
        Source/GUI/Skins/Dev/DevSkinLayer.cpp
        Source/GUI/Skins/Dev/DevSkinLayerCreate.cpp
        Source/GUI/Skins/Dev/DevSkinLayerPastille.cpp
        Source/GUI/Skins/Dev/DevSkinPaletteCatalog.cpp
        Source/GUI/Skins/Dev/DevSkinSsotSeed.cpp
        Source/GUI/Skins/Dev/DevSkinKindCodec.cpp
        Source/GUI/Skins/Dev/DevSkinStandalonePaintState.cpp
    )
    target_compile_definitions(Matrix-Control PRIVATE
        MATRIX_SKIN_DESIGNER_DEV_LAYER=1
    )
    target_sources(Matrix-Control_Standalone PRIVATE
        Source/GUI/Skins/Dev/DevSkinBridgeServer.cpp
        ${MATRIX_SKIN_DEV_RECEIVER_SOURCES}
        Source/Standalone/SkinDesignerReceiverStandalone.cpp
    )
    target_compile_definitions(Matrix-Control_Standalone PRIVATE
        MATRIX_SKIN_DESIGNER_DEV_LAYER=1
        MATRIX_SKIN_DESIGNER_RECEIVER=1
    )
endif()

# Plugin format targets (not Standalone) link no-op router stubs.
set(_MATRIX_STANDALONE_ROUTER_STUBS Source/Core/Audio/StandaloneAudioInputRouterStubs.cpp)
if(TARGET Matrix-Control_VST3)
    target_sources(Matrix-Control_VST3 PRIVATE ${_MATRIX_STANDALONE_ROUTER_STUBS})
endif()
if(TARGET Matrix-Control_AU)
    target_sources(Matrix-Control_AU PRIVATE ${_MATRIX_STANDALONE_ROUTER_STUBS})
endif()

target_include_directories(Matrix-Control
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Source
)

target_link_libraries(Matrix-Control
    PRIVATE
        PluginFonts
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

target_compile_definitions(Matrix-Control
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_REPORT_APP_USAGE=0
        JUCE_MODAL_LOOPS_PERMITTED=1
    PRIVATE
        MATRIX_CONTROL_PROJECT_VERSION="${PROJECT_VERSION}"
        MATRIX_CONTROL_PRERELEASE_SUFFIX="${MATRIX_CONTROL_PRERELEASE_SUFFIX}"
        $<$<CONFIG:Debug>:MC_DEV_MIDI_LOG=1>
        $<$<CONFIG:Debug>:MC_DEV_APVTS_LOG=1>
        $<$<NOT:$<CONFIG:Debug>>:MC_DEV_MIDI_LOG=0>
        $<$<NOT:$<CONFIG:Debug>>:MC_DEV_APVTS_LOG=0>
)

# Windows Standalone Settings AUDIO: register JUCE ASIO device type (GH-42).
# Gated by MATRIX_CONTROL_ENABLE_ASIO (default ON; Steinberg countersigned licence on file).
# Shared-target PUBLIC so juce_audio_devices compiles with ASIO; Standalone-only is insufficient.
# Tests link juce_audio_devices separately and need the same flag to assert ASIO registration.
# Uses JUCE bundled Steinberg headers (JUCE_ASIO_USE_EXTERNAL_SDK stays off).
if(WIN32)
    if(MATRIX_CONTROL_ENABLE_ASIO)
        target_compile_definitions(Matrix-Control
            PUBLIC
                JUCE_ASIO=1
                MATRIX_CONTROL_ENABLE_ASIO=1)
        if(TARGET Matrix-Control_Tests)
            target_compile_definitions(Matrix-Control_Tests
                PRIVATE
                    JUCE_ASIO=1
                    MATRIX_CONTROL_ENABLE_ASIO=1)
        endif()

        # Product target must compile with ASIO (COMPILE_DEFINITIONS). INTERFACE-only would leave
        # Standalone without ASIO while Matrix-Control_Tests could still pass via its PRIVATE define.
        get_property(_matrix_control_compile_defs TARGET Matrix-Control PROPERTY COMPILE_DEFINITIONS)
        string(FIND "${_matrix_control_compile_defs}" "JUCE_ASIO=1" _matrix_control_asio_pos)
        if(_matrix_control_asio_pos EQUAL -1)
            message(FATAL_ERROR
                "Matrix-Control must define JUCE_ASIO=1 on Windows COMPILE_DEFINITIONS (GH-42); "
                "Standalone would lack ASIO while Matrix-Control_Tests could still pass.")
        endif()
        unset(_matrix_control_compile_defs)
        unset(_matrix_control_asio_pos)
        message(STATUS "ASIO enabled (MATRIX_CONTROL_ENABLE_ASIO=ON)")
    else()
        target_compile_definitions(Matrix-Control
            PUBLIC
                JUCE_ASIO=0
                MATRIX_CONTROL_ENABLE_ASIO=0)
        if(TARGET Matrix-Control_Tests)
            target_compile_definitions(Matrix-Control_Tests
                PRIVATE
                    JUCE_ASIO=0
                    MATRIX_CONTROL_ENABLE_ASIO=0)
        endif()
        message(STATUS
            "ASIO disabled (MATRIX_CONTROL_ENABLE_ASIO=OFF); "
            "re-enable with -DMATRIX_CONTROL_ENABLE_ASIO=ON")
    endif()
endif()

# Linux Standalone Settings AUDIO: register JUCE JACK device type (alongside ALSA).
# Shared-target PUBLIC so juce_audio_devices compiles with JACK; Standalone-only is insufficient.
# Tests link juce_audio_devices separately and need the same flag to assert JACK registration.
# JUCE loads libjack via dlopen at runtime; build needs jack development headers (e.g. libjack-jackd2-dev).
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_path(MATRIX_JACK_INCLUDE_DIR jack/jack.h
        PATHS /usr/include /usr/local/include
        DOC "JACK client development headers")
    if(NOT MATRIX_JACK_INCLUDE_DIR)
        message(FATAL_ERROR
            "JUCE_JACK=1 requires jack/jack.h (install libjack-jackd2-dev or equivalent). "
            "CI already installs this package; see .github/workflows/build-and-test.yml.")
    endif()
    unset(MATRIX_JACK_INCLUDE_DIR)

    target_compile_definitions(Matrix-Control PUBLIC JUCE_JACK=1)
    if(TARGET Matrix-Control_Tests)
        target_compile_definitions(Matrix-Control_Tests PRIVATE JUCE_JACK=1)
    endif()

    # Product target must compile with JACK (COMPILE_DEFINITIONS). INTERFACE-only would leave
    # Standalone without JACK while Matrix-Control_Tests could still pass via its PRIVATE define.
    get_property(_matrix_control_compile_defs TARGET Matrix-Control PROPERTY COMPILE_DEFINITIONS)
    string(FIND "${_matrix_control_compile_defs}" "JUCE_JACK=1" _matrix_control_jack_pos)
    if(_matrix_control_jack_pos EQUAL -1)
        message(FATAL_ERROR
            "Matrix-Control must define JUCE_JACK=1 on Linux COMPILE_DEFINITIONS; "
            "Standalone would lack JACK while Matrix-Control_Tests could still pass.")
    endif()
    unset(_matrix_control_compile_defs)
    unset(_matrix_control_jack_pos)
endif()


# JUCE links optional ARA/LV2 stub objects with no symbols into the shared-code static library.
if(APPLE)
    set_target_properties(Matrix-Control PROPERTIES
        XCODE_ATTRIBUTE_OTHER_LIBTOOLFLAGS "-no_warning_for_no_symbols")
endif()

# =============================================================================
# DEV TOOL: export Matrix modals to Desktop/Modales PNGs (all UI scales)
#   cmake --build --preset macos-debug-arm64 --target ExportMatrixModals
#   ./Builds/macOS/ARM/Debug/ExportMatrixModals_artefacts/Debug/ExportMatrixModals
# =============================================================================
juce_add_console_app(ExportMatrixModals PRODUCT_NAME "ExportMatrixModals")

target_sources(ExportMatrixModals PRIVATE
    Tools/ExportMatrixModals/Main.cpp
)

target_include_directories(ExportMatrixModals PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Source
)

# juce_add_console_app sets JUCE_STANDALONE_APPLICATION=1; linking Matrix-Control
# also injects JUCE_STANDALONE_APPLICATION=JucePlugin_Build_Standalone. Keep the
# plugin form and drop the console-app duplicate to avoid -Wmacro-redefined.
get_target_property(_export_matrix_modals_defs ExportMatrixModals COMPILE_DEFINITIONS)
if(_export_matrix_modals_defs)
    list(FILTER _export_matrix_modals_defs EXCLUDE REGEX "^JUCE_STANDALONE_APPLICATION(=|$)")
    set_target_properties(ExportMatrixModals PROPERTIES COMPILE_DEFINITIONS "${_export_matrix_modals_defs}")
endif()

target_compile_definitions(ExportMatrixModals PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_MODAL_LOOPS_PERMITTED=1
    MATRIX_CONTROL_PROJECT_VERSION="${PROJECT_VERSION}"
    MATRIX_CONTROL_PRERELEASE_SUFFIX="${MATRIX_CONTROL_PRERELEASE_SUFFIX}"
)

target_link_libraries(ExportMatrixModals PRIVATE
    Matrix-Control
    PluginFonts
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_extra
    juce::juce_gui_basics
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
)

add_dependencies(ExportMatrixModals Matrix-Control)

# =============================================================================
# DEV TOOL: Matrix-Control Skin Designer (native JUCE GUI app)
#   cmake --preset macos-debug-arm64 -DMC_BUILD_SKIN_DESIGNER=ON
#   cmake --build --preset macos-debug-arm64 --target Matrix-Control_SkinDesigner
# Absent from Release user packaging when MC_BUILD_SKIN_DESIGNER=OFF.
# =============================================================================
if(MC_BUILD_SKIN_DESIGNER)
    juce_add_gui_app(Matrix-Control_SkinDesigner
        PRODUCT_NAME "Matrix-Control Skin Designer"
        COMPANY_NAME "Ten Square Software"
        BUNDLE_ID "com.TenSquareSoftware.Matrix-Control-SkinDesigner"
        ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Assets/Icons/Matrix-Control-Skin-Designer-Icon.png"
    )

    target_sources(Matrix-Control_SkinDesigner PRIVATE
        Tools/SkinDesigner/Main.cpp
        Tools/SkinDesigner/SkinDesignerMainWindow.cpp
        Tools/SkinDesigner/SkinDesignerChromePanel.cpp
        Tools/SkinDesigner/SkinDesignerChromeTable.cpp
        Tools/SkinDesigner/SkinDesignerAlertWindow.cpp
        Tools/SkinDesigner/SkinDesignerLookAndFeel.cpp
        Tools/SkinDesigner/SkinDesignerMainComponent.cpp
        Tools/SkinDesigner/SkinDesignerMainComponentActions.cpp
        Tools/SkinDesigner/SkinDesignerMainComponentFiles.cpp
        Tools/SkinDesigner/SkinDesignerMainComponentHistory.cpp
        Tools/SkinDesigner/SkinDesignerMainComponentImportWatch.cpp
        Tools/SkinDesigner/SkinDesignerMainComponentMapping.cpp
        Tools/SkinDesigner/SkinDesignerMainComponentSession.cpp
        Tools/SkinDesigner/SkinDesignerMainComponentSkins.cpp
        Tools/SkinDesigner/SkinDesignerColourPicker.cpp
        Tools/SkinDesigner/SkinDesignerHistory.cpp
        Tools/SkinDesigner/SkinDesignerPalettePanel.cpp
        Tools/SkinDesigner/SkinDesignerPalettePanelClicks.cpp
        Tools/SkinDesigner/SkinDesignerPalettePanelSticky.cpp
        Tools/SkinDesigner/SkinDesignerMappingsPanel.cpp
        Tools/SkinDesigner/SkinDesignerMappingsPanelActionRow.cpp
        Tools/SkinDesigner/SkinDesignerMappingsPanelRows.cpp
        Tools/SkinDesigner/SkinDesignerMappingsPanelFilters.cpp
        Tools/SkinDesigner/SkinDesignerMappingsPanelLink.cpp
        Tools/SkinDesigner/SkinDesignerMappingsFilterMenu.cpp
        Tools/SkinDesigner/SkinDesignerZonesPanel.cpp
        Tools/SkinDesigner/SkinDesignerZonesPanelLists.cpp
        Tools/SkinDesigner/SkinDesignerZonesPanelMatrix.cpp
        Tools/SkinDesigner/SkinDesignerZonesPanelPages.cpp
        Tools/SkinDesigner/SkinDesignerSkinsPanel.cpp
        Tools/SkinDesigner/SkinDesignerStepper.cpp
        ${MATRIX_SKIN_DEV_LAYER_SOURCES}
        Source/GUI/Skins/Skin.cpp
        Source/GUI/Skins/SkinColourAccessors.cpp
        Source/Shared/ProjectPaths.cpp
        Source/Standalone/StandaloneTitleBarDoubleClick.cpp
    )

    if(APPLE)
        target_sources(Matrix-Control_SkinDesigner PRIVATE
            Source/Standalone/StandaloneTitleBarDoubleClick_mac.mm
        )
    endif()

    target_include_directories(Matrix-Control_SkinDesigner PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Source
    )

    target_compile_definitions(Matrix-Control_SkinDesigner PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_MODAL_LOOPS_PERMITTED=1
        JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:Matrix-Control_SkinDesigner,JUCE_PRODUCT_NAME>"
        JUCE_APPLICATION_VERSION_STRING="${PROJECT_VERSION}"
    )

    target_link_libraries(Matrix-Control_SkinDesigner PRIVATE
        PluginFonts
        juce::juce_gui_extra
        juce::juce_gui_basics
        juce::juce_graphics
        juce::juce_events
        juce::juce_core
        juce::juce_data_structures
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
    )

    # Linker ad-hoc seal breaks once Resources land in the bundle; re-sign so
    # Finder does not show a barred icon (spctl "resources must be present").
    # Independent of COPY_TO_ARTEFACTS_DIR so the build-tree app stays valid too.
    if(APPLE)
        add_custom_command(TARGET Matrix-Control_SkinDesigner POST_BUILD
            COMMAND codesign --force --deep --sign - "$<TARGET_BUNDLE_DIR:Matrix-Control_SkinDesigner>"
            COMMENT "Ad-hoc re-sign Skin Designer after Resources"
            VERBATIM
        )
    endif()
endif()

# ============================================================================
# COPY TO CENTRAL ARTEFACTS FOLDER
# When COPY_TO_ARTEFACTS_DIR is ON, copies build outputs to a central custom folder.
# Paths: ARTEFACTS_DIR_WINDOWS, ARTEFACTS_DIR_MACOS, ARTEFACTS_DIR_LINUX (USER OPTIONS block above).
# Structure: {ARTEFACTS_DIR}/{OS}/{arch}/{format}/
# - macOS: ARM/, Intel/, Intel-Rosetta/, Universal/
# - Windows/Linux: no arch subfolder
# Formats: VST3/, AU/ (macOS only), Standalone/ (Matrix-Control + Skin Designer when enabled).
# CLAP/ (Linux, future).
# Intel = x86_64 native (Mac Intel). Intel-Rosetta = x86_64 cross-compiled on Apple Silicon.
# Only copies formats selected for the project.
# =============================================================================

if(COPY_TO_ARTEFACTS_DIR)
    # Determine base artefacts directory for current OS
    if(APPLE)
        set(ARTEFACTS_DIR_BASE "${ARTEFACTS_DIR_MACOS}")
    elseif(WIN32)
        set(ARTEFACTS_DIR_BASE "${ARTEFACTS_DIR_WINDOWS}")
    else()
        set(ARTEFACTS_DIR_BASE "${ARTEFACTS_DIR_LINUX}")
    endif()
    if(ARTEFACTS_DIR_BASE STREQUAL "")
        message(FATAL_ERROR
            "USER_COPY_TO_ARTEFACTS_DIR is ON but the artefacts path for this OS is empty. "
            "Pass -DARTEFACTS_DIR_MACOS=... / _WINDOWS / _LINUX, or disable copy.")
    endif()

    # Determine architecture subfolder (macOS only)
    if(APPLE)
        set(ARCH_LIST ${CMAKE_OSX_ARCHITECTURES})
        list(FIND ARCH_LIST "arm64" IDX_ARM64)
        list(FIND ARCH_LIST "x86_64" IDX_X86_64)
        if(NOT IDX_ARM64 EQUAL -1 AND NOT IDX_X86_64 EQUAL -1)
            set(PLUGIN_ARCH_SUBFOLDER "Universal")
        elseif(NOT IDX_ARM64 EQUAL -1)
            set(PLUGIN_ARCH_SUBFOLDER "ARM")
        elseif(NOT IDX_X86_64 EQUAL -1)
            if(HOST_ARCH STREQUAL "arm64")
                set(PLUGIN_ARCH_SUBFOLDER "Intel-Rosetta")
            else()
                set(PLUGIN_ARCH_SUBFOLDER "Intel")
            endif()
        else()
            set(PLUGIN_ARCH_SUBFOLDER "ARM")
        endif()
        set(ARTEFACTS_DEST "${ARTEFACTS_DIR_BASE}/macOS/${PLUGIN_ARCH_SUBFOLDER}")
    elseif(WIN32)
        set(ARTEFACTS_DEST "${ARTEFACTS_DIR_BASE}/Windows")
    else()
        set(ARTEFACTS_DEST "${ARTEFACTS_DIR_BASE}/Linux")
    endif()

    message(STATUS "Build artefacts will be copied to: ${ARTEFACTS_DEST}")
endif()

# Create custom target that copies all artefacts after build
if(COPY_TO_ARTEFACTS_DIR)
    set(ALL_PLUGIN_TARGETS)
    set(COPY_COMMANDS)
    
    # VST3
    if(PLUGIN_FORMATS_LIST MATCHES "VST3")
        list(APPEND ALL_PLUGIN_TARGETS "Matrix-Control_VST3")
        set(VST3_SOURCE_DIR "${CMAKE_BINARY_DIR}/Matrix-Control_artefacts/$<CONFIG>/VST3/Matrix-Control.vst3")
        set(VST3_DEST_DIR "${ARTEFACTS_DEST}/VST3/Matrix-Control.vst3")
        list(APPEND COPY_COMMANDS
            COMMAND ${CMAKE_COMMAND} -E echo "Copying VST3 to ${ARTEFACTS_DEST}/VST3/"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/VST3"
            COMMAND ${CMAKE_COMMAND} -E remove_directory "${VST3_DEST_DIR}"
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${VST3_SOURCE_DIR}" "${VST3_DEST_DIR}"
        )
    endif()
    
    # Standalone
    if(PLUGIN_FORMATS_LIST MATCHES "Standalone")
        list(APPEND ALL_PLUGIN_TARGETS "Matrix-Control_Standalone")
        if(APPLE)
            set(STANDALONE_SOURCE "${CMAKE_BINARY_DIR}/Matrix-Control_artefacts/$<CONFIG>/Standalone/Matrix-Control.app")
            set(STANDALONE_DEST_DIR "${ARTEFACTS_DEST}/Standalone/Matrix-Control.app")
            list(APPEND COPY_COMMANDS
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Standalone to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E remove_directory "${STANDALONE_DEST_DIR}"
                COMMAND ${CMAKE_COMMAND} -E copy_directory "${STANDALONE_SOURCE}" "${STANDALONE_DEST_DIR}"
            )
        elseif(WIN32)
            set(STANDALONE_SOURCE "${CMAKE_BINARY_DIR}/Matrix-Control_artefacts/$<CONFIG>/Standalone/Matrix-Control.exe")
            set(STANDALONE_DEST "${ARTEFACTS_DEST}/Standalone/Matrix-Control.exe")
            list(APPEND COPY_COMMANDS
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Standalone to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E copy "${STANDALONE_SOURCE}" "${STANDALONE_DEST}"
            )
        else()
            set(STANDALONE_SOURCE "${CMAKE_BINARY_DIR}/Matrix-Control_artefacts/$<CONFIG>/Standalone/Matrix-Control")
            set(STANDALONE_DEST "${ARTEFACTS_DEST}/Standalone/Matrix-Control")
            list(APPEND COPY_COMMANDS
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Standalone to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E copy "${STANDALONE_SOURCE}" "${STANDALONE_DEST}"
            )
        endif()
    endif()
    
    # AU (macOS only)
    if(APPLE AND PLUGIN_FORMATS_LIST MATCHES "AU")
        list(APPEND ALL_PLUGIN_TARGETS "Matrix-Control_AU")
        set(AU_SOURCE_DIR "${CMAKE_BINARY_DIR}/Matrix-Control_artefacts/$<CONFIG>/AU/Matrix-Control.component")
        set(AU_DEST_DIR "${ARTEFACTS_DEST}/AU/Matrix-Control.component")
        list(APPEND COPY_COMMANDS
            COMMAND ${CMAKE_COMMAND} -E echo "Copying AU to ${ARTEFACTS_DEST}/AU/"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/AU"
            COMMAND ${CMAKE_COMMAND} -E remove_directory "${AU_DEST_DIR}"
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${AU_SOURCE_DIR}" "${AU_DEST_DIR}"
        )
    endif()

    # Skin Designer (dev author tool — lands next to Matrix-Control in Standalone/)
    if(MC_BUILD_SKIN_DESIGNER AND TARGET Matrix-Control_SkinDesigner)
        list(APPEND ALL_PLUGIN_TARGETS "Matrix-Control_SkinDesigner")
        if(APPLE)
            set(SKIN_DESIGNER_SOURCE "${CMAKE_BINARY_DIR}/Matrix-Control_SkinDesigner_artefacts/$<CONFIG>/Matrix-Control Skin Designer.app")
            set(SKIN_DESIGNER_DEST_DIR "${ARTEFACTS_DEST}/Standalone/Matrix-Control Skin Designer.app")
            list(APPEND COPY_COMMANDS
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Skin Designer to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E remove_directory "${SKIN_DESIGNER_DEST_DIR}"
                COMMAND ${CMAKE_COMMAND} -E copy_directory "${SKIN_DESIGNER_SOURCE}" "${SKIN_DESIGNER_DEST_DIR}"
                COMMAND codesign --force --deep --sign - "${SKIN_DESIGNER_DEST_DIR}"
                COMMAND xattr -cr "${SKIN_DESIGNER_DEST_DIR}"
            )
        elseif(WIN32)
            set(SKIN_DESIGNER_SOURCE "${CMAKE_BINARY_DIR}/Matrix-Control_SkinDesigner_artefacts/$<CONFIG>/Matrix-Control Skin Designer.exe")
            set(SKIN_DESIGNER_DEST "${ARTEFACTS_DEST}/Standalone/Matrix-Control Skin Designer.exe")
            list(APPEND COPY_COMMANDS
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Skin Designer to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E copy "${SKIN_DESIGNER_SOURCE}" "${SKIN_DESIGNER_DEST}"
            )
        else()
            set(SKIN_DESIGNER_SOURCE "${CMAKE_BINARY_DIR}/Matrix-Control_SkinDesigner_artefacts/$<CONFIG>/Matrix-Control Skin Designer")
            set(SKIN_DESIGNER_DEST "${ARTEFACTS_DEST}/Standalone/Matrix-Control Skin Designer")
            list(APPEND COPY_COMMANDS
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Skin Designer to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E copy "${SKIN_DESIGNER_SOURCE}" "${SKIN_DESIGNER_DEST}"
            )
        endif()
    endif()
    
    # Create the custom target with all copy commands
    add_custom_target(CopyToArtefactsDir ALL
        ${COPY_COMMANDS}
        DEPENDS ${ALL_PLUGIN_TARGETS}
        COMMENT "Copying all plugin artefacts to ${ARTEFACTS_DEST}"
        VERBATIM
    )

    # Skin Designer solo builds (`--target Matrix-Control_SkinDesigner`) copy here too when enabled.
    if(MC_BUILD_SKIN_DESIGNER AND TARGET Matrix-Control_SkinDesigner)
        if(APPLE)
            # Build bundle is re-signed by the unconditional POST_BUILD above; here
            # re-sign + clear xattrs on the artefacts copy after solo-target builds.
            add_custom_command(TARGET Matrix-Control_SkinDesigner POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Skin Designer to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E remove_directory "${ARTEFACTS_DEST}/Standalone/Matrix-Control Skin Designer.app"
                COMMAND ${CMAKE_COMMAND} -E copy_directory
                    "$<TARGET_BUNDLE_DIR:Matrix-Control_SkinDesigner>"
                    "${ARTEFACTS_DEST}/Standalone/Matrix-Control Skin Designer.app"
                COMMAND codesign --force --deep --sign -
                    "${ARTEFACTS_DEST}/Standalone/Matrix-Control Skin Designer.app"
                COMMAND xattr -cr "${ARTEFACTS_DEST}/Standalone/Matrix-Control Skin Designer.app"
                COMMENT "Copy Skin Designer app to artefacts"
                VERBATIM
            )
        elseif(WIN32)
            add_custom_command(TARGET Matrix-Control_SkinDesigner POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Skin Designer to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E copy
                    "$<TARGET_FILE:Matrix-Control_SkinDesigner>"
                    "${ARTEFACTS_DEST}/Standalone/Matrix-Control Skin Designer.exe"
                COMMENT "Copy Skin Designer exe to artefacts"
                VERBATIM
            )
        else()
            add_custom_command(TARGET Matrix-Control_SkinDesigner POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Skin Designer to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E copy
                    "$<TARGET_FILE:Matrix-Control_SkinDesigner>"
                    "${ARTEFACTS_DEST}/Standalone/Matrix-Control Skin Designer"
                COMMENT "Copy Skin Designer binary to artefacts"
                VERBATIM
            )
        endif()
    endif()
endif()

# =============================================================================
# COPY TO SYSTEM FOLDERS (Windows only - global folder, UAC elevation)
# On Windows, we copy to C:\Program Files\Common Files\VST3\ (Ableton/DAW standard).
# Copy runs elevated via PowerShell (UAC prompt); if user cancels, build still succeeds.
# macOS and Linux use JUCE's built-in copy.
# =============================================================================
if(WIN32 AND COPY_TO_SYSTEM_FOLDERS AND PLUGIN_FORMATS_LIST MATCHES "VST3")
    set(VST3_SYSTEM_DEST "C:/Program Files/Common Files/VST3")
    set(VST3_ELEVATED_SCRIPT "${CMAKE_SOURCE_DIR}/CMake/CopyVst3Elevated.ps1")
    set(VST3_SOURCE_PATH "${CMAKE_BINARY_DIR}/Matrix-Control_artefacts/$<CONFIG>/VST3/Matrix-Control.vst3")
    set(VST3_ARGS_FILE "${CMAKE_BINARY_DIR}/vst3_copy_args.txt")
    add_custom_target(CopyVST3ToSystemFolder ALL
        COMMAND ${CMAKE_COMMAND} -E echo "Copying VST3 to ${VST3_SYSTEM_DEST} (UAC may prompt for admin rights)..."
        COMMAND PowerShell -NoProfile -ExecutionPolicy Bypass -Command "Set-Content -LiteralPath '${VST3_ARGS_FILE}' -Value '${VST3_SOURCE_PATH}','${VST3_SYSTEM_DEST}' -Encoding UTF8"
        COMMAND PowerShell -NoProfile -ExecutionPolicy Bypass -Command "Start-Process PowerShell -Verb RunAs -Wait -ArgumentList '-NoProfile','-ExecutionPolicy','Bypass','-File','${VST3_ELEVATED_SCRIPT}','-ArgsFile','${VST3_ARGS_FILE}'; exit 0"
        DEPENDS Matrix-Control_VST3
        COMMENT "Copying VST3 to ${VST3_SYSTEM_DEST} (elevated)"
        VERBATIM
    )
endif()

# IDE: filtered compile_commands.json at repo root (excludes BinaryData blobs that hang clangd).
find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_FOUND AND CMAKE_EXPORT_COMPILE_COMMANDS AND EXISTS "${CMAKE_BINARY_DIR}/compile_commands.json")
    execute_process(
        COMMAND "${Python3_EXECUTABLE}"
                "${CMAKE_CURRENT_SOURCE_DIR}/CMake/filter-ide-compile-commands.py"
                --project-root "${CMAKE_CURRENT_SOURCE_DIR}"
                --build-dir "${CMAKE_BINARY_DIR}"
        RESULT_VARIABLE _matrix_control_filter_compile_commands_result
        OUTPUT_VARIABLE _matrix_control_filter_compile_commands_output
        ERROR_VARIABLE _matrix_control_filter_compile_commands_error
    )
    if(NOT _matrix_control_filter_compile_commands_result EQUAL 0)
        message(WARNING "IDE compile_commands filter failed: ${_matrix_control_filter_compile_commands_error}")
    else()
        string(STRIP "${_matrix_control_filter_compile_commands_output}" _matrix_control_filter_compile_commands_output)
        if(NOT _matrix_control_filter_compile_commands_output STREQUAL "")
            message(STATUS "${_matrix_control_filter_compile_commands_output}")
        endif()
    endif()
endif()

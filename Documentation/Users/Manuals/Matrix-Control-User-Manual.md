---
Organization: Ten Square Software
Author: Guillaume DUPONT
Project: Matrix-Control
Title: Matrix-Control — User Manual
Version: 1.0
Product-Version: 1.0.0-beta.1
Revision: 2026-12-02
---

# Matrix-Control — User Manual

> **Glossary.** The technical terms and acronyms used in this manual are explained at the end of the document, in the [glossary](#glossary). You can return to it at any time.

## Contents

- [1. Welcome to Matrix-Control](#1-welcome-to-matrix-control)
  - [Matrix-1000, Matrix-6, and Matrix-6R](#matrix-1000-matrix-6-and-matrix-6r)
  - [Matrix-Control basics](#matrix-control-basics)
  - [Supported file formats](#supported-file-formats)
  - [Credits and contact](#credits-and-contact)
- [2. What you need](#2-what-you-need)
  - [Hardware](#hardware)
  - [Computer](#computer)
  - [Software](#software)
- [3. Installing Matrix-Control](#3-installing-matrix-control)
  - [Manual installation](#manual-installation)
  - [ZIP archive contents](#zip-archive-contents)
  - [Installing on macOS](#installing-on-macos)
  - [Installing on Windows](#installing-on-windows)
  - [Installing on Linux](#installing-on-linux)
- [4. Connecting the synth and establishing MIDI communication](#4-connecting-the-synth-and-establishing-midi-communication)
  - [Cabling example](#cabling-example)
  - [Selecting MIDI ports](#selecting-midi-ports)
  - [MIDI activity indicators](#midi-activity-indicators)
  - [Multiple instances of Matrix-Control](#multiple-instances-of-matrix-control)
  - [Synth not detected](#synth-not-detected)
  - [Windows and MIDI ports already in use](#windows-and-midi-ports-already-in-use)
- [5. Launching Matrix-Control](#5-launching-matrix-control)
  - [Standalone application](#standalone-application)
  - [DAW and plugin](#daw-and-plugin)
    - [Playing and editing the synth from a DAW](#playing-and-editing-the-synth-from-a-daw)
    - [Example in Ableton Live](#example-in-ableton-live)
    - [Other DAWs](#other-daws)
    - [Rescanning plugins in the DAW](#rescanning-plugins-in-the-daw)
- [6. First-launch assistant](#6-first-launch-assistant)
  - [Setup help for Matrix-Control](#setup-help-for-matrix-control)
  - [Setup steps](#setup-steps)
  - [MIDI master keyboard](#midi-master-keyboard)
  - [Audio monitoring](#audio-monitoring)
  - [Finishing or relaunching the assistant](#finishing-or-relaunching-the-assistant)
- [7. Matrix-Control main window](#7-matrix-control-main-window)
  - [Overview](#overview)
  - [HEADER panel](#header-panel)
  - [BODY panel](#body-panel)
  - [FOOTER panel](#footer-panel)
- [8. Allowing writes to the synth](#8-allowing-writes-to-the-synth)
  - [Patches and Master: what is affected](#patches-and-master-what-is-affected)
  - [Matrix-1000](#matrix-1000)
    - [Allowing writes in Matrix-Control](#allowing-writes-in-matrix-control)
    - [Allowing writes from the synth front panel](#allowing-writes-from-the-synth-front-panel)
    - [Factory banks 2-9](#factory-banks-2-9)
  - [Matrix-6/6R](#matrix-66r)
- [9. Managing banks and transferring patches](#9-managing-banks-and-transferring-patches)
  - [Selecting a bank](#selecting-a-bank)
  - [Copying and pasting a bank](#copying-and-pasting-a-bank)
  - [Exporting a bank](#exporting-a-bank)
  - [Importing a bank](#importing-a-bank)
- [10. Managing patches in the synth](#10-managing-patches-in-the-synth)
  - [Browsing patches](#browsing-patches)
  - [Initializing the current patch](#initializing-the-current-patch)
  - [Copying and pasting a patch](#copying-and-pasting-a-patch)
  - [Storing a patch in memory](#storing-a-patch-in-memory)
  - [When storing fails](#when-storing-fails)
  - [Banks 2 to 9 (Matrix-1000)](#banks-2-to-9-matrix-1000)
- [11. Managing patches on the computer](#11-managing-patches-on-the-computer)
  - [Browsing a patch folder](#browsing-a-patch-folder)
  - [Saving a patch to a .syx file](#saving-a-patch-to-a-syx-file)
  - [Dragging and dropping a patch file](#dragging-and-dropping-a-patch-file)
  - [File name differs from internal name](#file-name-differs-from-internal-name)
- [12. Switching between internal patches and .syx files](#12-switching-between-internal-patches-and-syx-files)
  - [Giving browsing focus](#giving-browsing-focus)
  - [Browsing the active source](#browsing-the-active-source)
  - [Unsaved patch](#unsaved-patch)
- [13. Editing a patch](#13-editing-a-patch)
  - [Synthesis modules](#synthesis-modules)
  - [Adjusting a slider](#adjusting-a-slider)
  - [Adjusting a dropdown menu](#adjusting-a-dropdown-menu)
  - [Initializing, copying, and pasting a module](#initializing-copying-and-pasting-a-module)
  - [Patch names](#patch-names)
    - [Renaming the current patch](#renaming-the-current-patch)
    - [Factory patches](#factory-patches)
    - [.syx patches](#syx-patches)
    - [Initialized patch](#initialized-patch)
- [14. Editing the modulation matrix](#14-editing-the-modulation-matrix)
  - [Modulation buses](#modulation-buses)
  - [Initializing, copying, and pasting](#initializing-copying-and-pasting)
  - [Reordering buses](#reordering-buses)
- [15. Creating patch variations](#15-creating-patch-variations)
  - [Module switches](#module-switches)
  - [Patch Mutator settings](#patch-mutator-settings)
  - [Patch Mutator actions](#patch-mutator-actions)
  - [Compare mode and edit lock](#compare-mode-and-edit-lock)
  - [Exporting the mutation history](#exporting-the-mutation-history)
- [16. Managing Master parameters](#16-managing-master-parameters)
  - [MIDI, VIBRATO, and MISC modules](#midi-vibrato-and-misc-modules)
  - [Memory protection reminder](#memory-protection-reminder)
  - [Loading a Master](#loading-a-master)
    - [Via the SETTINGS… window](#via-the-settings-window)
    - [By drag and drop](#by-drag-and-drop)
  - [Saving or resetting a Master](#saving-or-resetting-a-master)
  - [Groups (Matrix-1000)](#groups-matrix-1000)
  - [When the synth stops responding](#when-the-synth-stops-responding)
- [17. Undoing and redoing a change](#17-undoing-and-redoing-a-change)
- [18. Silencing stuck MIDI notes](#18-silencing-stuck-midi-notes)
- [19. Skin and window size](#19-skin-and-window-size)
  - [MATRIX-CONTROL logo menu](#matrix-control-logo-menu)
  - [Keyboard shortcuts](#keyboard-shortcuts)
- [20. Software preferences](#20-software-preferences)
  - [GETTING STARTED tab](#getting-started-tab)
  - [USER INTERFACE tab](#user-interface-tab)
  - [MIDI & DEVICE tab](#midi--device-tab)
  - [AUDIO tab](#audio-tab)
  - [PATCH tab](#patch-tab)
  - [MASTER tab](#master-tab)
  - [PATCH MUTATOR tab](#patch-mutator-tab)
  - [SUPPORT tab](#support-tab)
- [21. Standalone application vs plugin](#21-standalone-application-vs-plugin)
  - [Differences in use](#differences-in-use)
  - [How settings are remembered](#how-settings-are-remembered)
    - [In the standalone application](#in-the-standalone-application)
    - [In the plugin](#in-the-plugin)
  - [What is not restored](#what-is-not-restored)
- [22. Troubleshooting guide](#22-troubleshooting-guide)
- [Glossary](#glossary)


# 1. Welcome to Matrix-Control

**Matrix-Control** is a modern **MIDI editor** for the Oberheim **Matrix-1000**, **Matrix-6**, and **Matrix-6R** synthesizers. It is a complete rewrite of my Max for Live device *Matrix-1000 Editor*, released in December 2020 on [maxforlive.com](https://maxforlive.com/library/device/6806/matrix-1000-editor). Designed first of all for the **Matrix-1000** — because it cannot be programmed from its front panel — Matrix-Control is also very useful to **Matrix-6** and **Matrix-6R** owners. It was developed with the help of artificial intelligence ([Cursor](https://cursor.com/)) and the [BMad method](https://bmadcode.com/), and is written entirely in C++, a reference language in digital audio.

![Matrix-Control main window with an Oberheim Matrix-1000 synth detected.](Screenshots/01-main-window-matrix-1000.png){width=100%}

## Matrix-1000, Matrix-6, and Matrix-6R

The Oberheim **Matrix-1000**, **Matrix-6**, and **Matrix-6R** synthesizers form a single family. They largely share the same sound architecture: two oscillators (DCO), a resonant low-pass filter (VCF), two amplifiers (VCA), three envelopes (ENV), two cyclic modulators (LFO), and a very comprehensive modulation matrix (MATRIX MODULATION) — the "Matrix heart" that gave these machines their name.

![Oberheim Matrix-1000 synthesizer (1987, Black version).](Screenshots/01-oberheim-matrix-1000.jpg){width=100%}

Main differences in use:

| | **Matrix-1000** | **Matrix-6/6R** |
|---|-----------------|----------------|
| **Front panel** | Not programmable from the front panel (very few buttons): an external editor becomes essential to unlock the machine's full potential | Programmable from the front panel — keyboard version (Matrix-6) or rack version (Matrix-6R) |
| **Memory** | **10 banks** (0–9), **100 patches** per bank | **100 patches** only (no banks) |
| **Global settings (Master)** | Master including the **Groups** specific to the Matrix-1000 (not yet editable in Matrix-Control — see [section 16](#groups-matrix-1000)) | Master differs in a few respects; **no Groups** |
| **Other differences** | No Split mode; mono audio output only | Split mode; stereo audio output; more direct controls on the front panel |

On the Matrix-1000, banks **0** and **1** are rewritable (user memory). Banks **2 to 9** are read-only (factory memory): you can browse the original sounds there, but you cannot overwrite them.

## Matrix-Control basics

Matrix-Control acts as an on-screen MIDI remote control — buttons, sliders, menus, and displays — exchanging MIDI "System Exclusive" (SysEx) messages with the machine. The software does not produce any sound: the sound is always generated by your synth. The audio path (from the synth output to your monitoring system) is set up in your hardware configuration; details are in [section 4](#4-connecting-the-synth-and-establishing-midi-communication).

You can use Matrix-Control:

- **As a standalone application** (Standalone), without a DAW
- **As a plugin in a DAW** (Ableton Live, Logic Pro, Reason Studios, Bitwig Studio, Cubase, Reaper, GarageBand, etc.), opened as a virtual instrument that controls the synth over MIDI

Once the MIDI connections are working, Matrix-Control asks the synth to identify itself. At the bottom right, the `DEVICE` badge then shows the detected **model** (for example "Matrix-1000") and, when the information is available, an indication related to the **EPROM**. If communication is not yet established, the badge shows `NOT CONNECTED`.

> **Please note.** When queried over MIDI, the Matrix-6 and Matrix-6R do not return information as detailed as a Matrix-1000. With these models, the `DEVICE` badge therefore simply shows `Matrix-6/6R`, without a version number.

## Supported file formats

Matrix-Control relies **natively** on the standard **`.syx`** format (SysEx files) for Patches and Masters, both when saving and when loading data. The **`.syx`** files it generates can also be sent back to the synth with a classic SysEx utility — for example [SysEx Librarian](https://www.snoize.com/SysExLibrarian/) (macOS) or [MIDI-OX](https://www.midiox.com/) (Windows) — without opening or installing Matrix-Control. This is handy if you only want to load a Patch or a Master from another computer (quick audition, restoring a backup, a stage machine not equipped with Matrix-Control, etc.).

Sharing between Matrix-1000, Matrix-6, or Matrix-6R owners is just as simple: you e-mail or upload a folder or ZIP archive of Patches and Masters. The recipient does **not** need to install Matrix-Control to send these `.syx` files to the synth; a SysEx utility and a MIDI interface are enough.

For **backward compatibility** with the *Matrix-1000 Editor*, Matrix-Control also reads the older **`.m1kp`** (Patch) and **`.m1km`** (Master) formats. These files remain supported for loading; saving from Matrix-Control, however, produces a `.syx` (the original `.m1kp` or `.m1km` is not rewritten). Usage details are in [sections 11](#11-managing-patches-on-the-computer) and [16](#16-managing-master-parameters).

## Credits and contact

Click the `MATRIX-CONTROL` logo, then the `ABOUT…` menu. The Matrix-Control version and the developer's contact details are shown there.

# 2. What you need

## Hardware

- An Oberheim **Matrix-1000**, **Matrix-6**, or **Matrix-6R** synthesizer
- A MIDI interface: a dedicated USB-MIDI box, or an audio interface with 5-pin DIN MIDI connectors, depending on your setup
- **Two MIDI cables** with **5-pin DIN** connectors for **two-way** communication (computer ↔ synth):
  - From the computer **to** the synth (to send patches and the global "Master" settings)
  - From the synth **to** the computer (so that Matrix-Control can recognize the machine, read the current patch, etc.)
- An **audio path**: from the synth output to an audio interface input, a mixing console, or speakers (diagram and settings in [section 4](#4-connecting-the-synth-and-establishing-midi-communication))

## Computer

| System | What you can install |
|--------|----------------------|
| **macOS** (Apple Silicon or Intel) | Standalone application, VST3 plugin, AU plugin |
| **Windows** 10 or 11 | Standalone application, VST3 plugin |
| **Linux** (Ubuntu 24.x / 26.x or similar) | Standalone application, VST3 plugin |

## Software

- Matrix-Control (standalone application and/or plugins provided with the download)
- **Either** the standalone application alone — a DAW is then **not** required
- **Or** a DAW (Ableton Live, Bitwig Studio, Logic Pro, Cubase, Reason, Reaper, GarageBand, etc.) if you want to use the VST3 or AU plugin

The Matrix-Control interface is in **English** only; this manual explains each section as you read.

# 3. Installing Matrix-Control

This section is only about **copying the files** to the right locations on your computer. Do not launch Matrix-Control yet: connect the synth first ([section 4](#4-connecting-the-synth-and-establishing-midi-communication)), and only then open the software ([section 5](#5-launching-matrix-control)).

## Manual installation

Matrix-Control is delivered as a **ZIP archive**, deliberately without a "Next → Next → Finish" style installation wizard. You extract the archive, then copy the application and/or plugins yourself to the usual locations for your system (details below for macOS, Windows, and Linux).

**Why this "by hand" installation?** Matrix-Control is made available to the community free of charge. A paid program from Apple (notarization) or Microsoft (Windows publisher signing) would allow an "official" installer, automatic copying of files to the right places, and a certification recognized by the system. These annual fees are not part of the project: they would add nothing to how the software works. In exchange, the first time you launch it, macOS or Windows may display a security warning ("unidentified developer", "damaged" file, SmartScreen, etc.). This behavior is **expected**: it is normally neither a virus nor a defect in Matrix-Control. The subsections for each system explain how to clear these blocks when the time comes.

## ZIP archive contents

Depending on your system, the ZIP archive contains:

- The **standalone application**
- The **VST3 plugin** (macOS, Windows, Linux)
- On **macOS only**: the **AU plugin** (`.component`)
- A **Documentation/** folder (containing this user manual and, for the Matrix-1000, the [Oberheim Matrix-1000 – Factory Patch Names](Oberheim-Matrix-1000-Factory-Patch-Names.pdf) list; other documents may accompany the ZIP archive)

## Installing on macOS

Here are the locations where the files go (the `~` sign stands for your home folder, e.g. `/Users/YourName`):

| File | Destination |
|------|-------------|
| AU plugin (`Matrix-Control.component`) | `~/Library/Audio/Plug-Ins/Components/` |
| VST3 plugin (`Matrix-Control.vst3`) | `~/Library/Audio/Plug-Ins/VST3/` |
| Application (`Matrix-Control.app`) | `/Applications/` (or next to the ZIP, if you prefer) |

In the Finder, your account's `Library` folder is often hidden: use the **Go** menu → **Go to Folder…**, then paste the path you need.

### Clearing the quarantine flag (often necessary)

After a download (browser, GitHub, etc.), macOS may report that the application or plugin is "damaged". In that case, open the Mac's **Terminal** application (Spotlight → `Terminal`, or Applications → Utilities), type `xattr -cr` followed by a space without pressing Return, then drag and drop from the Finder each of the files you copied (`Matrix-Control.app`, `Matrix-Control.vst3`, `Matrix-Control.component`). Separate them with a space, leave out anything you did not install, then press Return. If the command succeeds, Terminal usually prints nothing more — this is normal. You will not need Terminal again after this.

Example command line (adjust the paths if needed):

```bash
xattr -cr /Applications/Matrix-Control.app \
  ~/Library/Audio/Plug-Ins/VST3/Matrix-Control.vst3 \
  ~/Library/Audio/Plug-Ins/Components/Matrix-Control.component
```

When you open the Matrix-Control application for the first time ([section 5](#5-launching-matrix-control)), if macOS blocks it (unidentified developer, or a message such as "Apple could not verify…"), first try opening it once, then go to **System Settings** → **Privacy & Security**, scroll down to the **Security** section, and click **Open Anyway**. This button remains available for about an hour after the attempt; if it has disappeared, open the application once more, then return to this pane. Confirm with your password or Touch ID. Since **macOS Sequoia**, the former right-click → **Open** workaround is no longer enough.

## Installing on Windows

| File | Destination |
|------|-------------|
| VST3 plugin (`Matrix-Control.vst3`) | `C:\Program Files\Common Files\VST3\` (often restricted to administrators) |
| Application (`Matrix-Control.exe`) | Any location you like |

If Windows refuses to copy the VST3 (access denied / administrator rights), this is not a blocker. Place the file in a folder you control — for example `C:\Users\YourName\Documents\VST3\` — or in a plugin folder your DAW already uses, then **add that folder** in the DAW's plugin preferences before rescanning ([section 5](#rescanning-plugins-in-the-daw)).

When you launch the Matrix-Control application for the first time ([section 5](#5-launching-matrix-control)), **SmartScreen** may display "Windows protected your PC". Click **More info** (a link that is often discreet, at the bottom left), then **Run anyway**. Accept any administrator confirmation prompt.

## Installing on Linux

| File | Destination |
|------|-------------|
| VST3 plugin (`Matrix-Control.vst3`) | `~/.vst3/` (often a hidden folder; create it if it does not exist) |
| Application (`Matrix-Control` binary) | Any location you like |

Use the Ctrl+H keyboard shortcut to show hidden files in the file manager (Nautilus on Ubuntu). Command-line alternative: `mkdir -p ~/.vst3`, then copy the `.vst3` into it.

If Linux refuses to launch the standalone application ("Permission denied"), make the file executable once: in Terminal, type `chmod +x` followed by a space, drag and drop the `Matrix-Control` binary, then press Enter.

The files are in place. Continue with [section 4](#4-connecting-the-synth-and-establishing-midi-communication) to connect the synth, then [section 5](#5-launching-matrix-control) to open Matrix-Control.

# 4. Connecting the synth and establishing MIDI communication

This is the most important hardware step — do it **before** opening Matrix-Control. As long as the synth is not recognized, a large part of the editor remains unavailable (the window is grayed out); and without an audio output connected, you will not hear your changes. You can still fine-tune your MIDI ports during the `GETTING STARTED` assistant ([section 6](#6-first-launch-assistant)).

## Cabling example

Here is a common connection example: the synth exchanges MIDI in **both** directions with an audio/MIDI interface, and sends its audio back to a line input of that interface. The computer (DAW + Matrix-Control) talks over USB to the audio/MIDI interface and to an optional master keyboard or MIDI controller, which is also connected to the computer over USB.

The connectors and boxes (audio/MIDI interface, dedicated MIDI interface, etc.) depend on your setup; the diagram below mainly shows the **direction** of the links to follow.

![Example of MIDI and audio cabling (optional master keyboard).](Screenshots/04-midi-audio-cabling.png){width=100%}

In order, on the hardware side:

1. **MIDI OUT** of the interface / computer → **MIDI IN** of the synth
2. **MIDI OUT** of the synth → **MIDI IN** of the interface / computer (**both** directions are required)
3. **Audio output** of the synth → input of your audio interface, mixing console, or speakers
4. Power on the synth and your audio/MIDI interface
5. Check that the synth's MIDI channel matches the one you will use for playing and editing (on a Matrix-1000, you can also set it from Matrix-Control in `MASTER EDIT` → `MIDI` → `CHANNEL`)

Reserve a **dedicated pair of MIDI ports** for the synth (input + output). This prevents other devices in your home studio from receiving the synth's SysEx messages, and prevents the synth from being disturbed by MIDI traffic from another machine.

## Selecting MIDI ports

You will set these ports in the `GETTING STARTED` assistant ([section 6](#6-first-launch-assistant)), then you can review them in `SETTINGS…` → `MIDI & DEVICE` — details in [section 20](#20-software-preferences).

| Label | Role |
|-------|------|
| `SYNTH FROM` | MIDI port **from** the synth (connected to its MIDI OUT). If nothing is selected: `NO INPUT` |
| `SYNTH TO` | MIDI port **to** the synth (connected to its MIDI IN). If nothing is selected: `NO OUTPUT` |
| `KEYBOARD FROM` | In the **standalone application**: master keyboard port. In the **plugin version**: fixed to `HOST` (notes and CC via the DAW) |

## MIDI activity indicators

In the top bar (`HEADER`), the `MIDI` group contains `FROM SYNTH`, `TO SYNTH`, and `FROM KEYBOARD` **LEDs** that blink when MIDI messages are flowing. The same indicators appear in `SETTINGS…` → `MIDI & DEVICE`: they help you select the right ports. When Matrix-Control queries the synth at regular intervals and it responds, or when you play the MIDI keyboard, the blinking LEDs confirm that the chosen ports match the connected hardware.

As soon as the ports are open, Matrix-Control asks the synth to identify itself: the `DEVICE` badge (at the bottom right of the window) then shows the model — and, where possible, a hint about the EPROM version. The chosen ports are remembered from one session to the next — see [section 21](#21-standalone-application-vs-plugin).

## Multiple instances of Matrix-Control

If you own several machines — for example a **Matrix-1000** and a **Matrix-6R**, or two **Matrix-1000** units — you can open **several instances of Matrix-Control, one per synth**. Each instance must then manage its own `SYNTH FROM` / `SYNTH TO` port pair, connected to **its** machine. Two synths means two distinct sets of MIDI ports.

## Synth not detected

If no synth is recognized, an error message appears at the bottom left of the window and reads:

> *No synth detected - check MIDI cables, Settings > MIDI & DEVICE, and power-cycle your Matrix.*

The Matrix-Control editing sections then remain locked (grayed-out area in the main window). This is intentional: the software does not send any changes until the synth is detected.

## Windows and MIDI ports already in use

On Windows, a MIDI port is normally reserved for one application at a time. If another program already holds it, close that program, or use a virtual MIDI port (for example [loopMIDI](https://www.tobias-erichsen.de/software/loopmidi.html)) to share the stream.

The cabling is ready. You can now open Matrix-Control — [section 5](#5-launching-matrix-control).

# 5. Launching Matrix-Control

Once the files are installed ([section 3](#3-installing-matrix-control)) and the synth is connected ([section 4](#4-connecting-the-synth-and-establishing-midi-communication)), open Matrix-Control — as a **standalone application**, or as a **plugin** in your usual DAW.

## Standalone application

1. Launch the **Matrix-Control** application
2. On first launch, the `GETTING STARTED` assistant opens automatically — details in [section 6](#6-first-launch-assistant)
3. You can then review the settings in `SETTINGS…` — details in [section 20](#20-software-preferences)

On macOS or Windows, a security warning may appear: follow the instructions in [section 3](#installing-on-macos) or [section 3 — Windows](#installing-on-windows).

## DAW and plugin

1. Create a **MIDI / instrument** track
2. Load **Matrix-Control** as a virtual instrument (after [rescanning](#rescanning-plugins-in-the-daw) the plugins, if needed)
3. On first launch, the `GETTING STARTED` assistant opens automatically — details in [section 6](#6-first-launch-assistant)
4. Make sure the track can send and receive MIDI to / from your interface (depending on your DAW)
5. For listening, also provide a separate **audio track** for the synth's audio return — details below

### Playing and editing the synth from a DAW

In the plugin version, Matrix-Control behaves as a **virtual instrument**: you load it on a MIDI / instrument track, you play from the master keyboard while that track is **armed**, and `KEYBOARD FROM` stays on `HOST`. An important point: the plugin **does not output the synth's sound** — the sound arrives on a **separate audio track**, connected to the machine's output through your interface.

Two MIDI streams coexist within Matrix-Control:

- **Playing** — MIDI notes (and other performance messages such as continuous controllers, or "CC") follow the arming of the Matrix-Control track, as with a classic virtual instrument
- **Editing** — the `SYNTH FROM` / `SYNTH TO` link with the synth stays **active at all times**, whether or not the MIDI track is armed. You can therefore edit on screen without worrying about arming, which is very handy day to day

### Example in Ableton Live

1. Create a **MIDI** (or Instrument) track and load the **Matrix-Control** plugin
2. Arm the track (or enable MIDI monitoring) to play the synth's sound
3. Choose your master keyboard as the MIDI input, or leave "All Ins" if it is your only keyboard
4. Create an **audio** track connected to the synth's output through your interface, and set the **Monitor** option to **In**
5. Play while the Matrix-Control track is armed; edit at any time thanks to `SYNTH FROM` / `SYNTH TO`, which are always active

As a precaution — and when playing live in front of an audience, it is essential — pull the Matrix-Control track fader down to **-inf**. The plugin is designed to be completely silent at its output; closing the fader nevertheless provides a double safeguard and avoids any risk of noise or unwanted routing on a large sound system. The sound coming from the synth is handled on the audio track dedicated to monitoring: you keep control of it just like any other track in the project.

![Example in Ableton Live: `Matrix-Control` MIDI track (fader at **-inf**), synth audio track with **Monitor: In**.](Screenshots/05-matrix-control-in-daw.png){width=100%}

### Other DAWs

In Logic Pro, Reason Studios, Bitwig Studio, Cubase, Reaper, etc., the principle is the same: a MIDI / instrument track for Matrix-Control (armed for playing), a separate audio track for the synth's return, and editing always active through `SYNTH FROM` / `SYNTH TO`. Look for the equivalent of **Monitor: In** — permanent listening to the input (also called "input monitoring"). If your DAW does not offer this option, keep the audio track armed. Also keep the Matrix-Control track fader at **-inf**, especially during a live performance.

### Rescanning plugins in the DAW

After copying the files ([section 3](#3-installing-matrix-control)), open your DAW's preferences (Plugins / VST / VST3 / Audio Units) and start a **rescan** (or "Refresh"). Without this step, the files may be correctly placed on disk yet remain invisible in the list of instruments. If you chose a non-standard VST3 folder on Windows, add it in these preferences first.

# 6. First-launch assistant

## Setup help for Matrix-Control

On first launch, Matrix-Control automatically opens the **`GETTING STARTED`** assistant. It is organized in several steps and helps you configure the essentials before editing your synth: window size (`UI SCALE`), graphical appearance (`SKIN`), MIDI ports to / from the synth, an optional master keyboard, and — in the standalone application — the audio listening path. Nothing is final: you can review everything later in the `SETTINGS…` window.

![`GETTING STARTED` window at the introduction step.](Screenshots/06-getting-started-intro.png){width=100%}

## Setup steps

The assistant's welcome screen offers a `CONTINUE` button to start the settings (recommended), and a `CONFIGURE LATER` button if you prefer to set things up later. With `CONTINUE`, the assistant goes through:

| Step | On screen | What you do |
|------|-----------|-------------|
| 1 | `USER INTERFACE` | Choose a window size (`UI SCALE`) and a graphical appearance (`SKIN`) |
| 2 | `SYNTH COMMUNICATION` | Select the MIDI ports for two-way communication with the synth (`SYNTH FROM` / `SYNTH TO`), then indicate the type of EPROM installed in the machine (`EPROM TYPE`) |
| 3 | `MIDI KEYBOARD` | Select a MIDI master keyboard (optional, details below) |
| 4 | `AUDIO` | Listening to the synth (standalone application only — details below) |

The EPROM type determines how smoothly SysEx exchanges run and, on the Matrix-1000, access to certain Master controls. You can review it at any time in `SETTINGS…` → `MIDI & DEVICE` — details in [section 20](#midi--device-tab).

After the introduction step, navigate with `PREVIOUS` and `NEXT`, then `FINISH` at the last step. You can move forward even if the synth is not yet recognized: check the cabling in [section 4](#4-connecting-the-synth-and-establishing-midi-communication) if needed, and set the ports here or in `SETTINGS…`.

## MIDI master keyboard

- **Standalone application:** the `KEYBOARD FROM` list lets you choose the MIDI port that matches your master keyboard. If you own a Matrix-6 and play directly on its keyboard, or if you do not want to use a master keyboard, you can skip this step by clicking `SKIP`
- **Plugin version:** MIDI notes come directly from the DAW, so there is nothing to set here (`KEYBOARD FROM` is fixed to `HOST`). Connection examples are in [section 5](#playing-and-editing-the-synth-from-a-daw)

## Audio monitoring

- **Standalone application:** the `AUDIO` step asks you to choose an interface (`DRIVER TYPE` / device) and the `AUDIO FROM` listening channels to pick up the sound coming from the synth. You can review these settings — and the `INPUT GAIN` in the header — in the `SETTINGS…` → `AUDIO` window ([section 20](#audio-tab)). The `PLAY TEST TONE` button on that tab sends a short test signal to your speakers or headphones: it lets you quickly check that the standalone application's listening chain works, independently of the synth.

  You can **also** listen to the synth through direct monitoring on your audio interface, when it has that feature (often called "Direct Monitoring"). The sound then arrives with zero latency, without going through Matrix-Control. In that case, leave `AUDIO FROM` on `NO INPUT`, otherwise you will hear the same signal twice — once directly without latency, and once through the software with non-zero latency.

- **Plugin version:** the assistant stops after the master keyboard step; there is no `AUDIO` step. The DAW handles the session's audio: listen to the synth on a separate audio track — examples in [section 5](#playing-and-editing-the-synth-from-a-daw)

## Finishing or relaunching the assistant

`CONFIGURE LATER` closes the assistant: you finish the configuration in `SETTINGS…` (MIDI ports, appearance, audio listening in the standalone application — [section 20](#20-software-preferences)). Matrix-Control may bring the assistant back **once** at the next launch; after that, it no longer opens automatically.

To relaunch it, or to prevent it from opening on its own at startup, open `SETTINGS…`, go to the `GETTING STARTED` tab, then use the `SETUP WIZARD` row (`SHOW WHEN INCOMPLETE`, `NEVER SHOW AT LAUNCH`, or `RUN SETUP AGAIN`). Appearance settings can also be found in the `MATRIX-CONTROL` logo menu ([section 19](#19-skin-and-window-size)); the details of the `SETTINGS…` tabs are in [section 20](#20-software-preferences).

Once the configuration is in place, take a moment to [get your bearings in the main window](#7-matrix-control-main-window).

# 7. Matrix-Control main window

## Overview

The software's main window is organized into three horizontal panels. At the top is the `HEADER`, in the center the main `BODY` panel (structured into three large editing columns), and at the bottom the `FOOTER` (messages / help and the `DEVICE` badge). The simplified diagram below gives an overview.

In this manual, **Section** means a large block (`PATCH EDIT`, `MATRIX MODULATION`, etc.), **Module** a functional block (`DCO 1`, `BANK UTILITY`, etc.), and **Display** a graphical area (envelopes, Track Generator, `PATCH NAME`). The rest of the vocabulary is in the [glossary](#glossary).

```
+--------------------------------------------------------------------------------+
| MATRIX-CONTROL logo | UNDO/REDO | MIDI LEDs + PANIC | (standalone: INPUT GAIN) | <- HEADER
+--------------------------------------------------------------------------------+
|                          |                              |                      |
|    PATCH EDIT            |    MATRIX MODULATION         |    MASTER EDIT       |
|    - 10 sound modules:   |    (10 modulation buses)     |    (Matrix-1000      |
|      DCO, VCF, ENV…      |------------------------------|     only;            |
|    - 5 displays:         |    PATCH MANAGER             |     grayed out on    | <- BODY
|      - 3 Envelopes       |    - INTERNAL PATCHES        |     Matrix-6/6R)     |
|      - Track Generator   |    - COMPUTER PATCHES        |                      |
|      - 1 PATCH NAME      |    - BANK UTILITY            |                      |
|                          |    - PATCH MUTATOR           |                      |
+--------------------------------------------------------------------------------+
| User messages/help                          DEVICE badge (model + EPROM / state) | <- FOOTER
+--------------------------------------------------------------------------------+
```

## HEADER panel

- `MATRIX-CONTROL` logo (click → menu: `UI SCALE`, `SKIN`, `SETTINGS…`, `ABOUT…`)
- `EDIT` group with `UNDO` / `REDO` buttons — details in [section 17](#17-undoing-and-redoing-a-change)
- `MIDI` group with `FROM SYNTH` / `TO SYNTH` / `FROM KEYBOARD` LEDs and a `PANIC` button — details in [section 18](#18-silencing-stuck-midi-notes)
- In the standalone application only: `AUDIO` group with an `INPUT GAIN` control and a peak level indicator for monitoring the synth's audio (the listening interface is set in `SETTINGS…` → `AUDIO`)

## BODY panel

The panel is structured into three large editing columns:

| Column | Contents |
|--------|----------|
| **Left — `PATCH EDIT`** | Synthesis modules (DCO, VCF, ENV, etc.) and interactive displays (envelopes, Track Generator, `PATCH NAME`) |
| **Center** | `MATRIX MODULATION` (ten modulation buses) then `PATCH MANAGER` (`INTERNAL PATCHES`, `COMPUTER PATCHES`, `BANK UTILITY`, `PATCH MUTATOR`) |
| **Right — `MASTER EDIT`** | Global "Master" settings of the Matrix-1000 (column grayed out on Matrix-6/6R) |

## FOOTER panel

- **On the left:** user messages and contextual help (the latter appears when you hover over an interface element)
- **On the right:** `DEVICE` badge — on success, the synth's **model** (e.g. "Matrix-1000") and, when the software obtains it, an indication of the **EPROM** version; on Matrix-6 and Matrix-6R, the badge shows `Matrix-6/6R` without a version number ([section 1](#matrix-control-basics)); otherwise a connection state (`NOT CONNECTED`, sometimes `UNKNOWN`)

If an Oberheim "Matrix" family machine is correctly connected but **is not a supported model**, editing remains locked and a message at the bottom of the window explains why. Then change the ports in `SETTINGS…` → `MIDI & DEVICE`, or connect a Matrix-1000 / Matrix-6 / Matrix-6R.

# 8. Allowing writes to the synth

## Patches and Master: what is affected

Before browsing banks, storing a patch (`STORE`), or loading a Master, one important point: **writing to the machine** is only possible if the synth's memory allows it. Otherwise, storing can seem "broken" even though everything else in the editor works.

The following are affected in particular:

- Storing a patch (`STORE`) and pasting / importing into memory
- Certain `PATCH MUTATOR` actions that send a variation to the synth
- Loading a Master file into the machine (Matrix-1000 only)

## Matrix-1000

### Allowing writes in Matrix-Control

In `MASTER EDIT` → `MISC`:

| Setting | Effect |
|---------|--------|
| `MEMORY PROTECT` | Prevents patches from being written. If `STORE` produces no visible storing, check here first |
| `BANK LOCK` | Locks bank changes on the Matrix-1000 side |

To store, work in a User bank, `0` or `1`. Details of the other Master settings are in [section 16](#16-managing-master-parameters).

### Allowing writes from the synth front panel

You can also manage memory protection **on the front panel** of the Matrix-1000: **Select** → **Ext Funct** → button **6**, then `Pon` (Memory Protect ON) or `Pof` (Memory Protect OFF). The details of this procedure are in the Oberheim Matrix-1000 manual.

### Factory banks 2-9

Banks **2-9** (factory patches) are read-only: `INIT`, `PASTE`, and `STORE` stay grayed out in the editor. You can browse and copy them, but you cannot overwrite them from Matrix-Control.

## Matrix-6/6R

Set the **Memory Protect** switch on the back of the machine to **Off** so that you can write patches to memory with `STORE`. The `MASTER EDIT` column is grayed out on these models: this setting is made on the machine only.

# 9. Managing banks and transferring patches

The `BANK UTILITY` module groups two families of actions: **changing banks** (Matrix-1000) and **transferring patches in bulk** — copying and pasting a bank, or importing / exporting to a patch folder on the computer.

On **Matrix-6/6R**, there are no banks. The `0`–`9` buttons, as well as `COPY` and `PASTE`, are therefore grayed out — you can go straight to the **Exporting** and **Importing** subsections. `IMPORT` and `EXPORT` remain useful: they let you exchange the machine's 100 patches with a folder on the computer (the `PATCHES` folder).

**Before writing** to the machine with `PASTE` or `IMPORT`, first back up what you want to keep, because these operations can overwrite the synth's memory. Use `SAVE AS` in `COMPUTER PATCHES` ([section 11](#11-managing-patches-on-the-computer)), or a bank `EXPORT`, to back up your internal patches.

During a session, change banks **from Matrix-Control**, not from the synth's front panel. A bank change or `BANK LOCK` change made by hand on the machine can leave the editor's screen out of step with what is actually selected. `BANK LOCK` is located in `MASTER EDIT` → `MISC`, not in `BANK UTILITY` — see [section 8](#8-allowing-writes-to-the-synth).

## Selecting a bank

On Matrix-1000, the `0`–`9` buttons select the active bank. Matrix-Control then switches to that bank and **rereads** the current patch — with the `Unsaved patch` confirmation ([section 12](#unsaved-patch)) if changes had not yet been saved.

Banks **0** and **1** accept writes. Banks **2**–**9** are read-only for pasting and importing (and for `INIT` / `PASTE` / `STORE` in `INTERNAL PATCHES`). You can still select, copy, or export them, but you cannot overwrite them from the editor.

## Copying and pasting a bank

On Matrix-1000, `COPY` reads the selected bank from the synth and places it in temporary memory. `PASTE` then writes it to another **rewritable** bank (`0` or `1`).

`PASTE` stays grayed out if nothing has been copied, if the destination is a ROM bank, or if the destination is the same as the source. Before writing, a `Paste bank?` confirmation appears; a progress bar then accompanies the transfer.

## Exporting a bank

`EXPORT` saves the 100 patches of a Matrix-1000 bank (or of the whole machine on Matrix-6/6R) to disk. You first choose a **parent folder**; Matrix-Control creates a `BANK N` subfolder in it (or `PATCHES` on Matrix-6/6R). If that subfolder already exists, the `Replace export folder?` box offers `CONTINUE` or `CANCEL`. The files created have names such as `P00. PatchName.syx` … `P99.…`.

A progress bar accompanies the export. If you cancel partway through, the files from that run are not kept.

## Importing a bank

On Matrix-1000, `IMPORT` fills the selected RAM bank (`0` or `1`). On Matrix-6/6R, it writes all **100 slots** of the machine. Choose the folder **that contains** the patch files (for example `BANK 3` or `PATCHES`), not the parent folder above it.

The folder can contain up to **100** valid files, taken in alphabetical order. If there are fewer than 100, only those slots are rewritten; if there are more, the surplus is ignored. To load **a single** file into the editor (without filling a whole bank), use `OPEN` in `COMPUTER PATCHES`.

Before writing, an `Import bank?` confirmation appears, then a progress bar follows the transfer. On ROM banks 2-9, `IMPORT` is grayed out.

# 10. Managing patches in the synth

The `INTERNAL PATCHES` module deals with the synth's **internal memory**. For patch files stored on the computer, see [section 11](#11-managing-patches-on-the-computer). To switch browsing between these two patch sources, see [section 12](#12-switching-between-internal-patches-and-syx-files).

## Browsing patches

When browsing focus is on `INTERNAL PATCHES`, the `<` and `>` buttons step through the patches in the synth's memory. You can also double-click the **patch** number (0–99) to type one in directly.

On Matrix-1000, the **bank** number is displayed here for information. To change banks, use the `0`–`9` buttons of `BANK UTILITY` ([section 9](#9-managing-banks-and-transferring-patches)). On Matrix-6/6R, there are no banks.

## Initializing the current patch

`INIT` resets the patch to its default values (or to the `INIT` template you saved in `SETTINGS…` — [section 20](#patch-tab)).

After an `INIT`, the `PATCH NAME` display shows the temporary label `* INIT *`. Replace it with a real name (double-click in `PATCH NAME`) before storing: neither `STORE` nor `SAVE` / `SAVE AS` will run while this label is still displayed — `SAVE AS` alone is not enough to rename. Details are in the [Patch names section](#patch-names).

## Copying and pasting a patch

`COPY` copies the current patch to the clipboard. `PASTE` pastes the patch held in the clipboard onto the current patch (on-screen edit) — you then need to use `STORE` to commit the result to the synth's memory, if you wish.

## Storing a patch in memory

`STORE` stores the patch in the current slot **of the synth**.

## When storing fails

If you click `STORE` and nothing seems to be stored: on Matrix-1000, first check `MEMORY PROTECT` and `BANK LOCK` in `MASTER EDIT` → `MISC` — see [section 8](#8-allowing-writes-to-the-synth). On Matrix-6/6R, set the **Memory Protect** switch on the back of the machine to Off.

## Banks 2 to 9 (Matrix-1000)

On banks **2-9** (read-only factory memory), the `INIT`, `PASTE`, and `STORE` buttons are grayed out: you can browse and copy these patches, but you cannot overwrite them from the editor.

# 11. Managing patches on the computer

The `COMPUTER PATCHES` module manages patches **as .syx files** on disk — one patch per file. The synth's memory stays on the `INTERNAL PATCHES` side ([section 10](#10-managing-patches-in-the-synth)). `STORE` writes to the machine; here, `SAVE` and `SAVE AS` write to the storage disk.

**Tip.** Before using the functions that write to the machine — `STORE`, the `PATCH MUTATOR`, or a bank `PASTE` / `IMPORT` — first save the patches you want to keep to the computer with `SAVE AS`.

To give focus to this module (title in red, `<` / `>` buttons stepping through the files in the open folder), click the `COMPUTER PATCHES` **title** — see [section 12](#12-switching-between-internal-patches-and-syx-files).

## Browsing a patch folder

`OPEN` chooses the patch folder (`.syx` and `.m1kp` files). When browsing focus is on `COMPUTER PATCHES`, the `<` and `>` buttons step through the patch files in that folder.

For an **entire bank**, use `BANK UTILITY` ([section 9](#9-managing-banks-and-transferring-patches)).

## Saving a patch to a .syx file

| Button | Role |
|--------|------|
| `SAVE AS` | Save under a new `.syx` name |
| `SAVE` | Save as `.syx` (file already associated, or same base name after a `.m1kp`) |

`SAVE` / `SAVE AS` **always** write a `.syx` file — including if you had opened a `.m1kp`: in that case, `SAVE` creates or updates a `.syx` with the same base name (with a confirmation if it already exists), without rewriting the original `.m1kp`. For a `.m1kp`, the name shown in `PATCH NAME` is the file name — see [file formats](#supported-file-formats).

If you later send a `.syx` saved by Matrix-Control to the synth with another SysEx tool, the sound arrives in the synth's **edit buffer**: handy for auditioning again without immediately overwriting a memory slot. On opening, Matrix-Control reads only `.syx` patches and the older `.m1kp` ones (backward compatibility with the *Matrix-1000 Editor*) — including factory patches or patches already shared in either of these two formats.

## Dragging and dropping a patch file

You can **drag and drop** a `.syx` or `.m1kp` onto the main window to load a patch into the editor. While you hover, the `PATCH NAME` display immediately shows whether the drop will be accepted: the module title becomes `LOAD PATCH`, the first line shows a preview of the patch name, and `DROP TO LOAD` blinks below it. For several files or a folder, the display shows `PATCHES...` with the same `DROP TO LOAD`.

For an invalid file (wrong extension, unreadable content, or content not recognized as a compatible patch), the display shows `********` with `BAD FILE` — or `BAD FILES` when several items are invalid. The drop is then refused, and a message at the bottom of the window explains why. `OPEN` / `SAVE` deal with one patch at a time; for an entire bank, stay with `BANK UTILITY`.

## File name differs from internal name

Sometimes the patch name stored **inside** the `.syx` file data and the **file name** on disk do not match. On loading, the `Patch name mismatch` box then asks which one to use: `INTERNAL` keeps the name contained in the file, `FILENAME` takes the file name, and `CANCEL` cancels the load. This does not apply to `.m1kp` files. The default choice is set in `SETTINGS…` — see [section 20](#patch-tab).

# 12. Switching between internal patches and .syx files

In `PATCH MANAGER`, Matrix-Control offers **two sources** for loading and browsing patches:

- **`INTERNAL PATCHES`** — the synth's internal memory ([section 10](#10-managing-patches-in-the-synth))
- **`COMPUTER PATCHES`** — the .syx files on the computer ([section 11](#11-managing-patches-on-the-computer))

## Giving browsing focus

Only one source is active at a time: `INTERNAL PATCHES` or `COMPUTER PATCHES`. The `<` / `>` buttons present in both modules never drive both sources in parallel: only one has **browsing focus**.

Click the `INTERNAL PATCHES` or `COMPUTER PATCHES` **title**, depending on the source you want to browse. The title turns **red**: that module has focus. Matrix-Control **immediately reloads** the current patch from that source — the memory slot shown on the synth side, or the selected file on the computer side.

When you hover, the title also changes color to show that it is clickable. Click the other title to switch: same logic, with the current patch of the new source being reloaded. If changes had not yet been saved, the `Unsaved patch` box may appear before this reload — details below.

## Browsing the active source

The `<` / `>` buttons step through only the source that has focus (title in red).

## Unsaved patch

When you change patch, bank, file, or source (`INTERNAL PATCHES` / `COMPUTER PATCHES`) while changes have not yet been saved, Matrix-Control may first display the `Unsaved patch` box:

- `CANCEL` — leaves you where you are
- `DISCARD` — drops the changes
- `STORE`, `SAVE`, or `SAVE AS` — save depending on the context (synth memory or file on the computer)

This behavior is set in `SETTINGS…` (`UNSAVED STATE` — [section 20](#patch-tab)). Once you choose an option in the box, the editor switches to the new slot and loads that patch; it does not write the patch back to the synth automatically after this read.

# 13. Editing a patch

`PATCH EDIT` is the heart of sound programming: oscillators, filter, amplifiers, envelopes, LFOs, and more. Every movement of a knob, slider, or menu is sent to the synth through MIDI SysEx messages. You hear the result immediately on the synth (and through audio monitoring in the standalone application).

As soon as the synth is detected, the machine's current patch appears here. To load another one from the synth's memory or from a file, use `INTERNAL PATCHES` and `COMPUTER PATCHES` — see [sections 10](#10-managing-patches-in-the-synth), [11](#11-managing-patches-on-the-computer), and [12](#12-switching-between-internal-patches-and-syx-files).

## Synthesis modules

`PATCH EDIT` brings together the classic building blocks of Oberheim synthesis. On-screen labels are in English; the [glossary](#glossary) explains the acronyms.

The **`DCO 1`** and **`DCO 2`** modules are the oscillators: they produce the patch's basic waveforms. `SYNC` exists only on `DCO 1`; `DETUNE` and `NOISE` are specific to `DCO 2`.

**`VCF/VCA`** combines the filter (which sculpts the tone) and the amplifiers (which handle volume). The `DCO 2 | DCO 1 MIX` slider sets the blend between the two oscillators.

**`FM/TRACK`** combines filter frequency modulation and the Track Generator — a five-point curve that reshapes a modulation source (see *Track Generator* in the [glossary](#glossary)). The Track Generator display can be drawn with the mouse.

**`RAMP/PORTAMENTO`** groups the ramps, the pitch glide between notes, and the keyboard mode.

The **`ENV 1`**, **`ENV 2`**, and **`ENV 3`** envelopes are of the DADSR type (Delay, Attack, Decay, Sustain, Release) and shape how the sound evolves over time. Their multi-segment curves can also be drawn with the mouse in the displays.

Finally, **`LFO 1`** and **`LFO 2`** are low-frequency oscillators, or "cyclic modulators": they automatically animate pitch, filter, amplitude, and other destinations depending on what you connect.

## Adjusting a slider

Sliders — in `PATCH EDIT` (DCO, filter, digital envelopes, LFO, etc.), as well as in `MATRIX MODULATION` and `MASTER EDIT` — are set with the mouse or the computer keyboard. First click a slider to give it focus; the keyboard arrow keys then change only the active slider.

| Gesture | Effect |
|---------|--------|
| Click + drag (vertical) | Adjusts the value continuously |
| Arrows ↑ / → or ↓ / ← | Increments or decrements by **one step** |
| Shift + arrows | Increments or decrements by **ten steps** |
| Double-click | Opens direct value entry; **Return** confirms, **Esc** cancels |
| ⌘ + click (macOS) or Ctrl + click (Windows / Linux) | Restores the parameter's **default value** |

To step back after an adjustment, use `UNDO` / `REDO` ([section 17](#17-undoing-and-redoing-a-change)).

## Adjusting a dropdown menu

Dropdown menus (waveforms, modes, destinations, etc.) open with a click: choose the entry from the list. You can also move through the list with the keyboard arrow keys, even when the dropdown menu is closed.

To step back after an adjustment, use `UNDO` / `REDO` ([section 17](#17-undoing-and-redoing-a-change)).

## Initializing, copying, and pasting a module

In several modules, the header offers the `I` / `C` / `P` buttons:

| Button | Action |
|--------|--------|
| `I` | `INIT`: Resets the module to its default values |
| `C` | `COPY`: Copies the module's settings to the clipboard |
| `P` | `PASTE`: Pastes the settings held in the clipboard into the module |

`P` is active only if the clipboard contains settings compatible with the module you want to paste into (for example, an LFO into an LFO); otherwise the button stays grayed out, and clicking it displays a message at the bottom of the window.

Between two modules of the same type (`DCO 1` ↔ `DCO 2`, `ENV 1` ↔ `ENV 2` ↔ `ENV 3`, `LFO 1` ↔ `LFO 2`), pasting takes into account only the shared settings. Parameters that exist on only one of the two modules (e.g. `SYNC` on `DCO 1`, `DETUNE` / `NOISE` on `DCO 2`, or certain local LFO modulations) remain unchanged on the target — with no particular message. Pasting **into the same module** restores all of its parameters.

On the envelopes (`ENV 1`, `ENV 2`, `ENV 3`), holding **Alt** (Option on macOS) while clicking `C` copies only the **DADSR** values (Delay, Attack, Decay, Sustain, Release) — that is, the envelope's shape — to the clipboard. A `P` afterwards then pastes only this shape into the destination envelope, without the module's other settings.

## Patch names

The `PATCH NAME` display shows the current patch's name (8 characters). A **double-click** lets you rename it when the context allows — for example a `COMPUTER PATCHES` file, or a patch in rewritable memory. In Compare mode, on a ROM bank 2-9, or when hardware names from the Matrix-1000 are displayed, double-clicking leaves the name read-only.

### Renaming the current patch

When you rename a patch (double-click in `PATCH NAME`), the new name appears right away, but it is only saved permanently with `STORE` (in the synth's memory) or `SAVE` / `SAVE AS` (to a file on the computer).

### Factory patches

On a Matrix-1000, banks **2 to 9** (factory patches) display the original Oberheim names. The complete list is in the [Oberheim Matrix-1000 – Factory Patch Names](Oberheim-Matrix-1000-Factory-Patch-Names.pdf) document, supplied with this manual. Banks **0** and **1** (user) have no names stored in the machine: the editor may display a generic label such as `BNK0:77` depending on the name display setting.

### .syx patches

This 8-character label and the `.syx` patch **file name** on disk are two different things. Double-clicking in `PATCH NAME` does not rename the file; conversely, changing only the file name in the Finder does not update the display. However, when you use `SAVE AS`, Matrix-Control writes into the `.syx` a patch name modeled on the chosen file name (within the 8-character limit) — see [section 11](#11-managing-patches-on-the-computer).

### Initialized patch

After an `INIT`, the display shows the temporary label `* INIT *`. This is not a real patch name: while it is displayed, `STORE` as well as `SAVE` / `SAVE AS` first ask you to replace it in `PATCH NAME` (double-click). `SAVE AS` does not let you bypass this step by only choosing a file name — the message at the bottom of the window reminds you. Once a valid name is entered, you can save to the synth or to disk. For a `.m1kp` file, the displayed name comes from the file name — see [section 11](#11-managing-patches-on-the-computer) and [file formats](#supported-file-formats).

# 14. Editing the modulation matrix

The `MATRIX MODULATION` section is the synth's **nerve center**: this is where patches come to life by connecting sources to destinations — hence the "Matrix-XXX" name of this family of Oberheim synths.

## Modulation buses

The `MATRIX MODULATION` section offers **ten modulation buses** (`0` to `9`). Each bus includes:

- `SOURCE` — what produces the modulation (envelope, LFO, keyboard, velocity, pressure, etc., or `NONE`)
- `AMOUNT` — the intensity of the modulation
- `DESTINATION` — the modulated parameter (pitch, filter, volume, etc., or `NONE`)

## Initializing, copying, and pasting

You can:

- Reset **one** bus with its `I` button, or the **whole** matrix with the `I` in the section header
- Copy / paste the **whole** matrix (`C` / `P` in the section header): `C` places the ten buses in the clipboard; `P` applies them to the **current** patch. To reuse another patch's modulation matrix, first load that patch, copy its modulation matrix, load a new patch, then paste the modulation matrix — there is no bus-by-bus copy / paste

## Reordering buses

To **reorder** buses, drag the `#` number vertically: the starting bus turns blue and the destination bus turns red. The numbers `0`–`9` stay in place; it is the contents of the buses that are swapped.

# 15. Creating patch variations

The `PATCH MUTATOR` creates controlled random variations of the current patch — useful for exploring tones without setting everything by hand. The idea is inspired by the **Mutator** module in the Native Instruments Absynth plugin: start from a sound, mutate it, try again, compare, and repeat.

`MUTATE` sends the variation to the synth. From the very first `MUTATE`, the session history (`HISTORY` dropdown menu) **first** keeps the starting patch under the label `INITIAL`: you can recall it at any time during the session, alongside the `M00`, `M01`, etc. variations and the `M00-R01`, `M00-R02`, etc. retries that are also present in the session history.

## Module switches

The `PATCH MUTATOR` switches choose **which modules** take part in the mutation. Only the enabled modules are affected; the others remain unchanged.

| Switch | Module included |
|--------|-----------------|
| `D1` | `DCO 1` |
| `D2` | `DCO 2` |
| `F/A` | `VCF/VCA` |
| `F/T` | `FM/TRACK` |
| `R/P` | `RAMP/PORTAMENTO` |
| `E1` | `ENV 1` |
| `E2` | `ENV 2` |
| `E3` | `ENV 3` |
| `L1` | `LFO 1` |
| `L2` | `LFO 2` |
| `MM` | `MATRIX MODULATION` |

At least **one** switch must be enabled to start a variation; otherwise the `MUTATE` button is grayed out.

## Patch Mutator settings

| Control | Role |
|---------|------|
| `AMOUNT` | Intensity of the variation (1–100%) |
| `RANDOM` | Degree of randomness (1–100%) |
| `MODE` | Mutation style (`KINDRED`, `DRIFT`, `WARP`, `WILD`) — from the most subtle to the boldest |
| `PITCH` | Pitch handling (`KEEP`, `CONSONANT`, `DISSONANT`, `FREE`); under `CONSONANT` / `DISSONANT`, an octave window may be added |
| `D1` … `MM` switches | Modules included in the mutation — see [Module switches](#module-switches) |

In `HISTORY`, the starting patch appears as `INITIAL`; each variation then carries a label such as `M00` or `M00-R01` (`M` = `MUTATE`, `R` = `RETRY`).

## Patch Mutator actions

| Button | Role |
|--------|------|
| `MUTATE` | New variation, sent to the synth |
| `RETRY` | Another draw from the same base |
| `HISTORY` + `<` / `>` | Steps through the session history |
| `C` (Compare) | Alternates between the variation and the starting patch |
| `D` | Deletes the current history entry |
| `F` | Clears the session history shown (variations and retries disappear from `HISTORY`) |
| `E` | Exports the session as `.syx` files |

## Compare mode and edit lock

As long as Compare is active (`C`), the rest of the editing is **locked**: click `C` again to resume.

## Exporting the mutation history

The `E` button saves the **whole session** of the `PATCH MUTATOR` to disk: the starting patch and every variation still in the history, each in a separate `.syx` file. This is how you keep these experiments after closing the application — the in-memory history disappears on exit.

You choose a **parent folder**. Matrix-Control creates a **session subfolder** in it, whose name is fixed from the first `MUTATE`: the patch name, then `@`, then the origin (a machine slot such as `B0:P42`, or `SyxFile` if the starting point was a file). Example: `WARM PAD @ B0:P07`.

In that folder, the files reuse the history labels:

| File | Contents |
|------|----------|
| `INITIAL.syx` | Starting patch (before the mutations) |
| `M00.syx`, `M01.syx`, … | Result of a `MUTATE` |
| `M00-R01.syx`, … | Result of a `RETRY` attached to that `MUTATE` |

You can then reopen them one by one via `COMPUTER PATCHES` → `OPEN` (or by drag and drop).

If a session folder with the same name already exists, the `Export folder exists` box offers `OVERWRITE`, `KEEP BOTH` (creates a neighboring folder such as `…-2`, `…-3`, …), or `CANCEL`.

Another box may also appear when the history is full, or when you change patch without having exported.

# 16. Managing Master parameters

`MASTER EDIT` groups the Matrix-1000's **global settings**: they concern the whole machine and apply to **all** patches. The column is active only when a Matrix-1000 is detected; on Matrix-6/6R, it is grayed out.

## MIDI, VIBRATO, and MISC modules

The section is organized into three modules: `MIDI`, `VIBRATO`, and `MISC`. Each has an `I` button to reset it; a `RESET MASTER MODULE?` confirmation precedes the operation. Here you will find the MIDI channel, vibrato, tuning, transposition, and memory protection, among others.

Sliders and menus work as in `PATCH EDIT` — arrows, Shift + arrows, double-click, ⌘ / Ctrl + click: see [section 13](#adjusting-a-slider).

Editing the Master works a little differently, however: **every** slider or dropdown menu change sends the **complete Master** back to the synth, rather than a single parameter. This is a limitation imposed by the Matrix-1000.

## Memory protection reminder

The `MEMORY PROTECT` and `BANK LOCK` switches are in `MISC`. Their effect on `STORE` and on bank changes — including the Matrix-6/6R case (rear switch) and the Matrix-1000 front-panel equivalent — is described in [section 8](#8-allowing-writes-to-the-synth).

## Loading a Master

There are two ways to **load** a Master file (`.syx` or `.m1km`): from `SETTINGS…`, or by dragging it onto the window. Saving to disk is a separate action — see [Saving or resetting a Master](#saving-or-resetting-a-master).

### Via the SETTINGS… window

In the **`MASTER`** tab of `SETTINGS…`, the **`UTILITY`** row offers the `LOAD` button: it opens a Master file and applies it to the machine. A reminder of the utilities is in [section 20](#master-tab).

### By drag and drop

You can also **drag and drop** a Master file (`.syx` or `.m1km`) onto the window: Matrix-Control recognizes it as a Master and offers to **load** it — same result as with `LOAD`, not a save. While you hover, the `PATCH NAME` display confirms the drop: the module title becomes `LOAD MASTER`, the first line shows `MASTER`, and `DROP TO LOAD` blinks below it. For an invalid file, the display shows `********` with `BAD FILE`: the drop is refused, and a message at the bottom of the window explains why. For a `.m1km` that also contains Groups / cascade data, the same choice box applies as with `LOAD` (see [Groups](#groups-matrix-1000)).

## Saving or resetting a Master

Still in `SETTINGS…` → **`MASTER`** tab → **`UTILITY`** row:

| Button | Action |
|--------|--------|
| `SAVE AS` | Saves the current Master to a file |
| `INIT` | Resets **all** Master modules from the template (confirmation `RESET ALL MASTER MODULES?`) |

Dragging and dropping does not save: only `SAVE AS` writes a Master file to disk.

## Groups (Matrix-1000)

**Groups** are a feature specific to the Matrix-1000 (several linked machines / units). Matrix-Control **does not yet edit** these matrices on screen: you continue to manage them on the machine, or through a `.m1km` Master file that already contains them — see [file formats](#supported-file-formats).

When you load a `.m1km` (via `SETTINGS…` → `LOAD`, or by drag and drop), a box may offer three choices. **`MASTER SETTINGS ONLY`** reloads the Master settings displayed here and **resets** the Groups / cascade data on the side of the applied file. **`FULL MASTER`** also keeps the Groups / cascade data present in the file. **`CANCEL`** leaves the current Master unchanged.

## When the synth stops responding

After certain Master operations (Groups or others), the Matrix-1000 may seem "frozen" with respect to the editor. Start by saving the Master if needed (`SAVE AS` in `SETTINGS…`), then use the Master `INIT` — from `SETTINGS…`, or with the `I` button on the modules concerned. Be aware that you will lose any unsaved Master settings. If control does not come back, switch off the synth, hold **ENTER** down while powering on (Oberheim procedure; a few seconds), then reopen the MIDI ports.

# 17. Undoing and redoing a change

In the `HEADER`, the `UNDO` / `REDO` buttons of the `EDIT` group, and the associated keyboard shortcuts, let you step back through a **setting change** — in `PATCH EDIT`, `MATRIX MODULATION`, or `MASTER EDIT`. This is not a general history of everything Matrix-Control does: loading a patch, a `STORE`, or a bank import cannot be undone this way.

| Action | macOS shortcut | Windows / Linux shortcut |
|--------|----------------|--------------------------|
| Undo the last change | ⌘Z | Ctrl+Z |
| Redo the undone change | ⌘⇧Z | Ctrl+Shift+Z |

These shortcuts replace neither the `PATCH MUTATOR` history nor the `C` (Compare) button — see [section 15](#15-creating-patch-variations).

In practice, one undo **step** corresponds to **one editing gesture**, not to each intermediate value. For example, dragging a slider from start to finish, drawing an envelope segment or a Track Generator segment, clicking `I` / `P` on a module, or reordering a Matrix Modulation bus — all of these count as **one** step. A ⌘Z / Ctrl+Z therefore returns the setting to its state from **before** that gesture, rather than stepping through each notch of the movement.

This is deliberate. Undoing every micro-change would send an avalanche of SysEx messages to the synth: the Matrix synths cope poorly with such a dense flow (latency, stuttering, even lockups). Grouping by gesture limits this traffic and makes undoing feel more natural — going back on "the change I just made," rather than undoing a slider notch by notch.

However, if you load another patch, import a bank, paste a complete patch, or run `MUTATE` / `RETRY`, the undo history starts over from zero: you can no longer go back to the settings from before that action.

`STORE`, `SAVE` / `SAVE AS`, bank import / export, and simply changing patch with `<` / `>` cannot be undone with ⌘Z / Ctrl+Z either. To keep important work, save it (`STORE` or `SAVE` / `SAVE AS`), or use Compare in the `PATCH MUTATOR`.

# 18. Silencing stuck MIDI notes

The `PANIC` button in the `MIDI` group of the `HEADER` silences notes that sometimes remain stuck on Matrix-1000/6/6R synths. It also returns MIDI controllers to a neutral state (Note Off for held notes, *All Notes Off*, *Reset Controllers*).

Use it if a note stays stuck, or if the bottom of the window reports MIDI saturation and invites you to click `PANIC` — the button may then turn red to draw your attention. After a large SysEx exchange, if the synth seems frozen, `PANIC` can also help; otherwise switch the machine off and on again — see also the [troubleshooting guide](#22-troubleshooting-guide) and [When the synth stops responding](#when-the-synth-stops-responding).

The button stays grayed out as long as no `SYNTH TO` port is chosen: without a MIDI output to the synth, the command would have nowhere to go.

# 19. Skin and window size

## MATRIX-CONTROL logo menu

Clicking the `MATRIX-CONTROL` logo (at the top left of the main window) opens:

| Entry | Contents |
|-------|----------|
| `UI SCALE` | Interface size (50%, 75%, 100%, 125%, 150%, 175%, 200%) |
| `SKIN` | `BLACK` (dark), `CREAM` (light), and `TONES` (tinted) families |
| `SETTINGS…` | Preferences — details in [section 20](#20-software-preferences) |
| `ABOUT…` | Software version, credits, links |

On the logo, a double-click returns `UI SCALE` to 100%. A Shift + click opens `SETTINGS…`. The **Esc** key closes `SETTINGS…`, `ABOUT…`, and certain dialogs (including `GETTING STARTED`).

## Keyboard shortcuts

| Action | macOS | Windows / Linux |
|--------|-------|-----------------|
| Open / bring forward `SETTINGS` | ⌘ , | Ctrl+, |
| `UI SCALE` larger / smaller / 100% | ⌘+ / ⌘- / ⌘0 | Ctrl+Plus / Ctrl+- / Ctrl+0 |
| Base skins `BLACK/…` and `CREAM/…` | ⌘1 … ⌘6 | Ctrl+1 … Ctrl+6 |
| Cycle through the family / all skins | ⌘ + arrows / ⌘⇧ + arrows | Ctrl+arrows / Ctrl+Shift+arrows |

Shortcuts 1–6 follow the order of the `SKIN` list (logo menu and `SETTINGS…` → `USER INTERFACE`). The `TONES` family (fifteen variants) is chosen from the submenu, or through the arrow cycles.

![Matrix-Control main window with the `Kigee` Skin (`TONES` family).](Screenshots/19-skin-kigee.png){width=100%}

# 20. Software preferences

Preferences are grouped into tabs. Open `SETTINGS…` from the `MATRIX-CONTROL` logo menu, with a Shift + click on the logo, or with the keyboard shortcut ⌘, (macOS) / Ctrl+, (Windows / Linux) — see [section 19](#19-skin-and-window-size).

## GETTING STARTED tab

The `SETUP WIZARD` row controls the first-launch assistant (`SHOW WHEN INCOMPLETE`, `NEVER SHOW AT LAUNCH`, or `RUN SETUP AGAIN`) — detailed walkthrough in [section 6](#6-first-launch-assistant).

## USER INTERFACE tab

This tab groups the window size (`UI SCALE`), the appearance (`SKIN`), and two options that control the help shown at the bottom of the window.

**`INFO MESSAGE`** concerns the `FOOTER` information messages (for example a confirmation after a `STORE` or an export). With `KEEP`, the last message stays displayed until a new one replaces it. With `AUTO CLEAR`, the message disappears on its own after a short delay.

**`CONTEXTUAL HELP`** concerns the help text that appears when you hover over an interface element. `SHOW` enables this help; `HIDE` hides it if you prefer a calmer bottom of the window.

## MIDI & DEVICE tab

Choose the `SYNTH FROM` / `SYNTH TO` ports here and, in the standalone application, the master keyboard (`KEYBOARD FROM`). How they are remembered from one session to the next is described in [section 21](#21-standalone-application-vs-plugin).

The **`DEVICE`** badge (also present at the bottom right of the main window) shows what Matrix-Control has **detected** after querying the synth over MIDI — the model, and sometimes a hint about the EPROM.

The **`EPROM TYPE`** list tells Matrix-Control which memory / firmware your synth is fitted with — factory EPROM (`FACTORY`) or an alternative (`GLIGLI`, `TAUNTEK`, `UNTERGEEK`, etc.). As soon as the synth responds to the MIDI query, the software tries to **infer** this EPROM type from the firmware version returned, and pre-fills the list accordingly. If you open the list, an asterisk ` *` marks this suggestion. When the version is not recognized, or absent (as is often the case on Matrix-6/6R), the value may remain `UNKNOWN`: specify the type yourself in that case. If you chose `SPECIFY LATER` in a `DEVICE SETUP` box, or if the type has not been settled yet, come back here to set it.

This setting has two concrete effects. First, it adapts the pace of SysEx exchanges: with an alternative EPROM, editing is smoother than with a factory EPROM. Second, it determines what is available in the main window: the **`UNISON DETUNE`** slider (`MASTER EDIT` → `MISC`) is active only if you chose `GLIGLI`, `TAUNTEK`, or `UNTERGEEK`. With `FACTORY` or `UNKNOWN`, this control stays grayed out.

The **`PRESENCE CHECK`** list sets how often Matrix-Control rechecks that the synth is still responding. `ONCE ON CONNECT` queries the machine once at connection, then stops. The other options (`EVERY 5 SECONDS`, `EVERY 15 SECONDS`, `EVERY 30 SECONDS`) repeat this check at regular intervals. On a **Matrix-6** or **Matrix-6R**, each check may cause a complete Master to be sent back: if editing becomes less smooth, switch to `ONCE ON CONNECT`.

The **`HARDWARE LATENCY`** slider appears only in the **plugin version**. It does not change the synth's sound: it **tells the DAW** a delay in milliseconds (0 to 200 ms) to compensate for the real round trip of the exchanges — MIDI messages to the synth, then the synth's audio coming back into the DAW through your interface — so as to align that audio track with the rest of the project. Set this slider only if you hear an offset between the MIDI and the audio return. In practice: one instrument track carries the Matrix-Control plugin; one audio track receives the synth's output; with the DAW's latency compensation enabled, play or record a sharp note, then adjust `HARDWARE LATENCY` until the audio lands on the MIDI grid. In the standalone application, this slider is hidden: this is normal.

## AUDIO tab

This tab appears only in the **standalone application**. It lets you choose the audio interface and the driver type (`DRIVER TYPE`), the inputs / outputs, the listening channels for the audio return (`AUDIO FROM`), the sample rate, and the buffer size. Depending on your machine, CoreAudio (macOS) or JACK (Linux) may appear in the driver list. Under Windows, the standalone application currently uses the system audio driver (often called WASAPI): the ASIO type, common in music production for lower latency, will be offered in a later version once the developer has received written agreement from Steinberg for the ASIO licence. In the meantime, synth monitoring already works through the system driver. To be notified as soon as a version with ASIO is available, you can watch the project's publications on GitHub: [Releases page](https://github.com/tensquaresoftware/matrix-control/releases) (on the repository page: Watch → Custom → check Releases). These settings are remembered at the next launch — see [In the standalone application](#in-the-standalone-application).

The **`PLAY TEST TONE`** button sends a short test signal to the chosen audio output. Use it to check that the standalone application plays properly to your speakers or headphones, before looking for a problem on the synth or MIDI cabling side.

For `AUDIO FROM`, adapt the mono / stereo choice to the connected synth:

- **Matrix-1000** — the machine has only one audio output. Choose a **mono input**: if you select a stereo pair while only one cable reaches the interface, the sound is no longer centered in the speakers or headphones (one side stays empty)
- **Matrix-6 / Matrix-6R** — the machine offers **LEFT / MONO** and **RIGHT** outputs. If **both** are connected to the audio interface, a **stereo input** is recommended: in **SPLIT** mode, with the `STEREO` Master parameter enabled, the lower patch comes out on the left and the upper patch on the right. Listening in **mono** (cable on LEFT / MONO only, or a single input in `AUDIO FROM`) remains possible depending on your use

## PATCH tab

The **`MATRIX-1000 PATCHES`** list chooses how to display the name of a patch loaded from the synth's memory. It concerns the **Matrix-1000** only; on a Matrix-6/6R, this setting does not apply.

| Option | Effect |
|--------|--------|
| `DISPLAY MUSICAL NAMES` | (default) Favors a musical / factory name when one is available — useful on ROM banks 2-9 |
| `DISPLAY HARDWARE NAMES` | Shows in `PATCH NAME` the name returned by the synth — often a slot label such as `BNK0:05` when the memory does not contain a real name |

The **`COMPUTER PATCHES`** list concerns files on disk, when the name stored in the file (first 8 bytes of data) and the .syx file name do not match:

| Option | Effect |
|--------|--------|
| `DISPLAY SYSEX NAMES` | (default) Keeps the patch's internal name (the one decoded from the file) |
| `DISPLAY FILE NAMES` | Shows a name modeled on the file name |
| `ASK ONCE PER LOAD` | Asks, on each relevant load, which of the two names to use |

The link between patch name and file name is detailed in the [Patch names section](#patch-names).

**`UNSAVED STATE`** controls the `Unsaved patch` dialog box that may appear when you leave the current patch while changes have not yet been saved — see also [section 12](#unsaved-patch).

| Option | Effect |
|--------|--------|
| `ALWAYS WARN` | (default) Displays the dialog box before switching |
| `NEVER WARN` | Switches without asking; unsaved changes are lost |

The **`INIT TEMPLATE`** row offers `SAVE AS INIT` and `DELETE`. `SAVE AS INIT` saves the current patch as the system template: an `INIT` in `INTERNAL PATCHES` then starts from this template rather than from the factory values. After an `INIT`, the display shows the temporary label `* INIT *` — see [Initialized patch](#initialized-patch). `DELETE` removes the custom template (the button is active only if a template exists). These files live in a system folder managed by the application: use the `SETTINGS…` buttons rather than editing the files by hand.

## MASTER tab

The **`UTILITY`** row offers `LOAD`, `SAVE AS`, and `INIT` — loading, drag and drop, saving, and Groups are described in [section 16](#loading-a-master).

The **`INIT TEMPLATE`** row offers `SAVE AS INIT` and `DELETE` for the Master, on the same principle as in the `PATCH` tab: the template is then used by `UTILITY` → `INIT`.

## PATCH MUTATOR tab

**`DELETE WARNING`** controls the warning before deleting an entry from the mutation history with the `D` button. `ALWAYS WARN` displays the confirmation on every deletion; `NEVER WARN` turns it off. In the confirmation box itself, the `Don't ask again` checkbox also switches this setting to `NEVER WARN`.

The **`MUTATION HISTORY`** row offers the `DEFRAG` button. When you have deleted variations, "gaps" remain in the numbering (`M00`, `M02`, etc.), and the history can end up full even though useful room remains. `DEFRAG` **compacts** the list: the entries still present are renumbered in sequence, slots are freed for new `MUTATE` / `RETRY` actions, and the current selection is kept. A `Defrag mutation history?` confirmation precedes the operation.

## SUPPORT tab

Gives access to the diagnostic logs (`DIAGNOSTIC LOGGING`, `OPEN LOG FOLDER`).

# 21. Standalone application vs plugin

Matrix-Control can be used in two ways: as a **standalone application**, or as a **plugin** in a DAW. Editing the synth stays the same; what changes is mainly where MIDI notes and CC come from, how you listen to the synth's audio return, and which settings appear on screen. To load the plugin, play from the DAW, and listen to the audio return (Ableton Live example), see [section 5](#daw-and-plugin).

## Differences in use

| Function | Standalone application | Plugin version in the DAW |
|----------|------------------------|---------------------------|
| `GETTING STARTED` assistant | Includes the Audio step | No Audio step |
| `KEYBOARD FROM` | Choice of a MIDI port (or `SKIP`) | Fixed to `HOST` ([examples](#playing-and-editing-the-synth-from-a-daw)) |
| Notes played | `KEYBOARD FROM` port | DAW / keyboard to the armed track |
| MIDI ↔ synth editing | Always via `SYNTH FROM` / `SYNTH TO` | Same, but independent of the arming of the DAW's MIDI track |
| Listening to the synth | `SETTINGS…` → `AUDIO` + monitoring in the app | Separate audio track (e.g. Monitor: In option in Ableton Live) |
| `INPUT GAIN` / header monitoring | Visible | Hidden |
| `HARDWARE LATENCY` | Hidden | Visible (`SETTINGS…` → `MIDI & DEVICE`) |

Matrix-Control remembers mainly **how** you work — MIDI ports, preferences, appearance — and not the patch displayed on screen. In the standalone application, these settings come back at the next launch; in the plugin, they are saved **in the DAW project**.

## How settings are remembered

### In the standalone application

At the next startup, Matrix-Control restores the MIDI ports (same reopening and `DEVICE` identification logic), the appearance and window size, and the other `SETTINGS…` preferences.

It also remembers the **audio settings**: driver type, audio interface, listening channels (`AUDIO FROM`), sample rate, buffer size, and `INPUT GAIN`. If the remembered interface is absent (switched off or unplugged), no input / output is opened in its place; as soon as you reselect it in `SETTINGS…` → `AUDIO`, the associated settings are restored.

### In the plugin

When you save your DAW project (Ableton Live, Logic Pro, Bitwig Studio, Cubase, Reaper, etc.), Matrix-Control attaches its session settings to it. When you reopen that project, you get back in particular:

- The `SYNTH FROM` / `SYNTH TO` ports — Matrix-Control tries to reopen them, then asks the synth to identify itself (`DEVICE` at the bottom right)
- The appearance (Skin, interface scale) and window size
- The `SETTINGS…` preferences that matter in the plugin — including `HARDWARE LATENCY` and the `UNSAVED STATE` policy
- The `PATCH MUTATOR` **recipe** (amount, randomness, mode, pitch, checked modules)

Each plugin instance in a project has its own state: two Matrix-Control tracks can therefore keep different ports or a different Mutator recipe.

Session audio, for its part, remains the DAW's responsibility: there is no `AUDIO` tab and no audio memory on the Matrix-Control side.

## What is not restored

Neither the DAW project nor the next launch of the standalone application restores the **patch as you had it in front of you**. As soon as the MIDI ports are open again, the editor **resynchronizes with the synth's current patch**. The `PATCH MUTATOR` history and the Compare state also start over from zero when you close.

This is deliberate. Between two sessions, the machine's state may have changed — for example if you played or edited the synth without Matrix-Control, changed patch on the front panel, or simply powered the machine back on at another slot. Automatically restoring the editor's old screen could display a patch that is no longer the synth's. Resynchronizing avoids this mismatch.

To keep your patch work, use `STORE` (synth memory) or `SAVE` / `SAVE AS` (file on the computer) — see [sections 10](#10-managing-patches-in-the-synth) and [11](#11-managing-patches-on-the-computer).

# 22. Troubleshooting guide

| Symptom | What to do |
|---------|------------|
| `NOT CONNECTED` / editor locked | Check the direction of the MIDI cables, the `SYNTH FROM` / `SYNTH TO` ports in `SETTINGS…` → `MIDI & DEVICE`, and that the synth is powered on. If nothing changes, switch it off and on again. On Windows, make sure no other application is holding the chosen MIDI ports. |
| `DEVICE` badge on `UNKNOWN`, or "Matrix device is not supported" message | If the badge shows `UNKNOWN`, the machine is responding poorly or incompletely: recheck the MIDI ports and power the synth back on. If the message says the synth is not supported, editing remains locked — connect a Matrix-1000, Matrix-6, or Matrix-6R, or change the MIDI ports. |
| Stuck note / message inviting you to click `PANIC` (button possibly red) | Click `PANIC` in the `MIDI` group and check that the `SYNTH TO` port is correct. If the synth stays frozen after a large SysEx transfer, switch it off and on again, then click `PANIC` again if needed. See [section 18](#18-silencing-stuck-midi-notes). |
| In the standalone application: message about `SYNTH FROM` and `KEYBOARD FROM` | Choose **two distinct MIDI input ports**. The same device cannot be used for both the synth and the master keyboard. |
| The synth no longer responds after a Master load or a large SysEx exchange | First save the Master if you want to keep it (`SETTINGS…`), then run a Master `INIT`. If control does not come back, use the reset recommended by Oberheim: hold **ENTER** while powering on — details in [When the synth stops responding](#when-the-synth-stops-responding). `PANIC` can also help. |
| Controls move but the patch does not change | Check the `SYNTH TO` port, the MIDI channel in `MASTER EDIT` (Matrix-1000), as well as `MEMORY PROTECT` and `BANK LOCK`. See [section 8](#8-allowing-writes-to-the-synth). |
| Changing patch: the screen does not update | Check the `SYNTH FROM` MIDI port in `SETTINGS…` → `MIDI & DEVICE`. The synth must be able to respond for the editor to update. |
| `STORE` or `PASTE` grayed out | On a Matrix-1000, you are probably on a bank 2-9 (read-only factory memory). Switch to bank 0 or 1 (rewritable memory). |
| `MASTER EDIT` grayed out; banks / `COPY` / `PASTE` of `BANK UTILITY` grayed out | You are working on a Matrix-6/6R. The `IMPORT` and `EXPORT` buttons remain usable as long as a synth is detected. |
| All of `BANK UTILITY` unusable, including `IMPORT` / `EXPORT` | No synth is detected, or a bank transfer is already in progress. |
| Compare prevents any editing | Click `C` again in the `PATCH MUTATOR` to leave Compare mode. |
| Plugin not visible in the DAW | Rescan the plugins, then check the format (AU or VST3) and the folder you copied to. See [section 3](#3-installing-matrix-control) and [rescan](#rescanning-plugins-in-the-daw). |
| macOS: app or plugin "damaged" / unidentified developer | First clear the quarantine with `xattr -cr`. Otherwise open **System Settings** → **Privacy & Security** and click **Open Anyway**. See [section 3](#installing-on-macos). |
| Windows: SmartScreen ("Windows protected your PC") | Click **More info**, then **Run anyway**. See [section 3](#installing-on-windows). |
| No MIDI notes in the plugin version | Arm the Matrix-Control track and route the master keyboard to it ([examples](#example-in-ableton-live)). `KEYBOARD FROM` stays on `HOST`. |
| `GETTING STARTED` assistant no longer opens | In `SETTINGS…` → `GETTING STARTED` → `SETUP WIZARD`, choose `SHOW WHEN INCOMPLETE` or click `RUN SETUP AGAIN`. |
| No sound in the standalone application | Check `SETTINGS…` → `AUDIO`: driver type (`DRIVER TYPE`), interface, input, and `AUDIO FROM` listening channels. Use `PLAY TEST TONE` to test the application's listening chain. Also check the cabling to the audio interface. |
| Blurry VST3 interface in Ableton Live (Windows) | Turn off the **Auto-Scale Plugin Window** option (right-click the device bar **at the bottom**, in Device view), then reload the device. Matrix-Control's `UI SCALE` setting is independent of this Ableton Live setting. On the same machine, the standalone application stays sharp. |
| Two instances conflict (unstable or inconsistent detection / editing) | Do not share the same MIDI ports: assign a distinct `SYNTH FROM` / `SYNTH TO` pair to each instance (and to each machine if you have several). See [section 4](#4-connecting-the-synth-and-establishing-midi-communication). |
| Audio late in the DAW | In the plugin version, adjust `HARDWARE LATENCY` in `SETTINGS…` → `MIDI & DEVICE`. Also check the buffer size of the DAW and the audio interface. |

# Glossary

| Term | Definition |
|------|------------|
| **ASIO** | On Windows, a common audio driver type in music production (low latency). Not yet offered in `SETTINGS…` → `AUDIO` → `DRIVER TYPE` in the standalone application: it will arrive in a later version, after written agreement from Steinberg for the licence. Until then, use the system driver (WASAPI). To be notified: [GitHub Releases](https://github.com/tensquaresoftware/matrix-control/releases). |
| **AU** | Plugin format on macOS (*Audio Unit*). |
| **`AUDIO FROM`** | Listening channels for the synth's audio return in `SETTINGS…` → `AUDIO` (standalone application) and in the Audio step of the assistant. |
| **Bank** | On the Matrix-1000: a group of 100 patches. There are 10 banks (0–9). The Matrix-6 and Matrix-6R do not have banks. |
| **BANK LOCK** | In `MASTER EDIT` → `MISC`: locks bank changes on the Matrix-1000 side. |
| **Browsing focus** | In `PATCH MANAGER`: which of the two sources (`INTERNAL PATCHES` or `COMPUTER PATCHES`) drives the `<` / `>` buttons — only one at a time; module title in red. See [section 12](#12-switching-between-internal-patches-and-syx-files). |
| **Clipboard** | Temporary Copy / Paste memory *internal* to Matrix-Control (modules or patches). |
| **CoreAudio** | On macOS, the system audio driver type. May appear in `SETTINGS…` → `AUDIO` → `DRIVER TYPE` in the standalone application. |
| **DAW** | Digital Audio Workstation: an audio & MIDI sequencer / software studio (Live, Logic, Reason, Reaper, etc.). |
| **DCO** | Oscillator: the source that produces the patch's basic waveform. |
| **`DCO 2 \| DCO 1 MIX`** | Slider of the `VCF/VCA` module that sets the blend between the two oscillators (on-screen label). |
| **`DEVICE`** | Badge at the bottom right: model of the detected synth and, if available, an EPROM hint; on a Matrix-6 or Matrix-6R: `Matrix-6/6R` without a version number ([section 1](#matrix-control-basics)); otherwise the connection state (`NOT CONNECTED`, sometimes `UNKNOWN`). See [section 7](#footer-panel). |
| **Display** | Graphical region or display panel: multi-segment DADSR envelopes and the Track Generator (curves editable with the mouse); `PATCH NAME` (renamable by double-click when editing is allowed — see [section 13](#patch-names)). |
| **`DRIVER TYPE`** | In `SETTINGS…` → `AUDIO` (standalone application): list of the driver type / audio interface (CoreAudio on macOS, system driver / WASAPI on Windows, JACK on Linux, etc.). ASIO on Windows: see the *ASIO* entry in this glossary. |
| **ENV** | Envelope — Oberheim DADSR envelope (Delay, Attack, Decay, Sustain, Release) that shapes how the patch evolves over time. |
| **FM** | Frequency modulation of the filter by the oscillator, for richer or more metallic tones. |
| **`GETTING STARTED`** | First-launch assistant: Skin and window size, MIDI ports to / from the synth, optional master keyboard, and audio listening in the standalone application. Opens on first launch; relaunch it from `SETTINGS…` → `GETTING STARTED` → `SETUP WIZARD`. See [section 6](#6-first-launch-assistant). |
| **Group** (UI) | Subpart of an interface module (`BROWSER`, `MEMORY`, `STORAGE`, etc.). |
| **Groups** (Master) | Matrix-1000 feature linking several units / patches. Not yet editable in Matrix-Control; supported when importing a `.m1km` (`MASTER SETTINGS ONLY` / `FULL MASTER`) — see [section 16](#groups-matrix-1000). |
| **JACK** | On Linux, a common audio server / driver in music production. May appear in `SETTINGS…` → `AUDIO` → `DRIVER TYPE` in the standalone application, depending on your installation. |
| **LFO** | Low-frequency oscillator: used as a cyclic modulator, it makes a parameter vibrate, tremble, or sweep. |
| **`.m1km`** | Old Master file inherited from the *Matrix-1000 Editor*, supported for backward compatibility; may include Groups / cascade data. Loaded via `SETTINGS…` → Master utilities → `LOAD`, or by drag and drop — see [file formats](#supported-file-formats) and [section 16](#loading-a-master). |
| **`.m1kp`** | Old patch file inherited from the *Matrix-1000 Editor*, supported for backward compatibility. Loaded via `COMPUTER PATCHES` / drag and drop; saving produces a `.syx` — see [file formats](#supported-file-formats). |
| **MASTER** | The machine's global settings (MIDI channel, vibrato, tuning, etc.), distinct from a patch. |
| **MEMORY PROTECT** | In `MASTER EDIT` → `MISC` (Matrix-1000): prevents patches from being written to the synth's memory. On a Matrix-6/6R, the equivalent is set on the back of the machine. On a Matrix-1000, a front-panel equivalent also exists (*Ext Funct* / `Pon`–`Pof`). See [section 8](#8-allowing-writes-to-the-synth). |
| **MIDI** | Protocol that lets instruments and the computer communicate (notes, commands, detailed messages, etc.). |
| **Modulation** | Automatically making a parameter (filter, volume, pitch, etc.) evolve from a source. |
| **Modulation bus** | One of the ten lanes of the `MATRIX MODULATION` section (source, amount, destination). |
| **Modulation matrix** | The synth's nerve center: a table of "virtual cables" connecting sources and destinations. |
| **Module** | Functional block of the interface (`DCO 1`, `BANK UTILITY`, `PATCH MUTATOR`, etc.). |
| **Panel** | Large region of the main window: `HEADER` (top bar), `BODY` (three central columns), `FOOTER` (bottom bar). |
| **`PANIC`** | Button of the `MIDI` group: silences stuck notes and returns MIDI controllers to a neutral state. May turn red if MIDI traffic to the synth saturates. See [section 18](#18-silencing-stuck-midi-notes). |
| **Patch** | The set of settings that define a stored tone (Oberheim vocabulary). |
| **`PATCH MUTATOR`** | Matrix-Control feature for creating controlled random variations of a patch. |
| **`PATCH NAME`** | Patch name display (8 characters). Renamable by double-click when the context allows (see [section 13](#patch-names)). |
| **`PLAY TEST TONE`** | Button in `SETTINGS…` → `AUDIO` (standalone application): sends a short test signal to check the listening chain. See [section 20](#audio-tab). |
| **Plugin** / **plugin version** | Matrix-Control opened *inside* a DAW (as opposed to the standalone application). |
| **Portamento** | Pitch glide between two notes. |
| **`PRESENCE CHECK`** | In `SETTINGS…` → `MIDI & DEVICE`: how often the synth's presence is rechecked. On Matrix-6/6R, `ONCE ON CONNECT` avoids overly frequent Master exchanges. See [section 20](#midi--device-tab). |
| **RAM** | Read/write memory (*Random Access Memory*) in which you can store your own data and read it back. |
| **Ramp** | A gradual rise that can be used as a modulation source. |
| **ROM** | Read-only memory (*Read-Only Memory*), in which you cannot store your own data. On a Matrix-1000, banks 2-9: no `STORE` / `PASTE` / `INIT` from the editor. |
| **Section** | Large grouping in the interface (`PATCH EDIT`, `MATRIX MODULATION`, `PATCH MANAGER`, `MASTER EDIT`). |
| **`SKIN`** | Visual appearance of the Matrix-Control interface (six base variants `BLACK/…` and `CREAM/…`, plus the `TONES/…` family — logo menu and `SETTINGS…` → `USER INTERFACE`). |
| **Standalone** | See *Standalone application*. |
| **Standalone application** | Matrix-Control used without a DAW (*Standalone*). |
| **STORE** | Save the current patch to the synth's memory. |
| **SYNTH FROM / SYNTH TO** | MIDI ports to / from the synth, in `SETTINGS…` → `MIDI & DEVICE`. In the `HEADER`, `FROM SYNTH` / `TO SYNTH` denote the MIDI activity **indicators**. |
| **SysEx** | Detailed MIDI messages specific to a brand / model (*System Exclusive*), used to edit the synth in depth. |
| **`.syx`** | Matrix-Control's native SysEx format for a Patch or a Master — see [file formats](#supported-file-formats). |
| **Track Generator** | Reshapes a modulation source (`INPUT`) through a five-point transfer curve (`POINT` 1–5) to produce a new value (`OUTPUT`). You then assign `TRACK` as a source in `MATRIX MODULATION`, like any other source. Display editable with the mouse. |
| **VCA** | The patch's volume stage (voltage-controlled amplifier). |
| **VCF** | Filter that sculpts the tone in the frequency domain (low / high, resonance). |
| **VST3** | Widely used plugin format (Windows, macOS, Linux, etc.). |

*Have you spotted an inconsistency between what you see on screen and this user manual? Write to me at [tensquaresoftware@gmail.com](mailto:tensquaresoftware@gmail.com?subject=Matrix-Control%20%E2%80%94%20About%20the%20user%20manual) — your feedback helps correct the document and, if needed, the software. Thank you for your contribution! 😊*

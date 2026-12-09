# Matrix-Control {{VERSION}}

Public beta — not the final Christmas 2026 release. Each platform zip includes a short bilingual `README.txt` (what this beta is / is not).

Every platform zip also includes the user manuals (English and French PDFs), the beta test guides (English and French), the Oberheim Matrix-1000 factory patch names PDF, and a `Test-Data/` folder with sample patches and Masters for beta testing.

Download the zip for your platform below. Verify checksums with `SHA256SUMS.txt`.

**Windows standalone:** ASIO is not included in this beta (Steinberg written licence pending). Use the system driver (WASAPI). Watch [Releases](https://github.com/tensquaresoftware/matrix-control/releases) for a later beta with ASIO.

## What's New

{{CHANGELOG_SECTION}}

## Install

### macOS

1. Unzip the archive.
2. Copy `Matrix-Control.component` to `~/Library/Audio/Plug-Ins/Components/`
3. Copy `Matrix-Control.vst3` to `~/Library/Audio/Plug-Ins/VST3/`
4. Optionally copy `Matrix-Control.app` to `/Applications/`
5. Clear the download quarantine flag (required after a browser/GitHub download):
   `xattr -cr /path/to/Matrix-Control.app /path/to/Matrix-Control.vst3 /path/to/Matrix-Control.component`
6. First open may still warn that the developer is unidentified (builds are not notarized). Use right-click → Open, or allow in System Settings.

### Windows

1. Unzip the archive.
2. Copy `Matrix-Control.vst3` to `C:\Program Files\Common Files\VST3\`
3. Run `Matrix-Control.exe` for standalone use.

### Linux

1. Unzip the archive.
2. Copy `Matrix-Control.vst3` to `~/.vst3/`
3. Run the `Matrix-Control` standalone binary.

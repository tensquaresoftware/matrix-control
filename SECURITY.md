# Security Policy

## Supported versions

Matrix-Control is in public beta. Security fixes, when needed, land in the latest beta release only.

## Reporting a vulnerability

If you believe you have found a security vulnerability (for example, a crafted patch or SysEx file that crashes the plugin or runs unexpected code), please report it privately:

- Email: [tensquaresoftware@gmail.com](mailto:tensquaresoftware@gmail.com)
- Subject: `Matrix-Control security`
- Include the version, your OS and DAW, and the steps or a sample file to reproduce.

Please **do not open a public GitHub issue** for an exploitable problem until it has been acknowledged. This is a one-person project, so replies are best-effort; there is no bug bounty and no guaranteed response time.

## What is not a security issue

These are ordinary bugs or expected beta behaviour. Please report them through [GitHub Issues](https://github.com/tensquaresoftware/matrix-control/issues) or follow the support guides in `Documentation/Users/Support/` (for example `Matrix-Control-How-to-report-a-bug.txt`):

- Gatekeeper or "unidentified developer" warnings (macOS builds are not notarized).
- Missing ASIO support in the Windows Standalone beta.
- MIDI port, hardware, or DAW quirks that are not exploitable.
- Crashes with no security impact (still worth reporting as a normal bug).

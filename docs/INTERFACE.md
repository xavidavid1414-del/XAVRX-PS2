# XAVRX-PS2 interface

The current frontend prototype uses the Nintendo 3DS dual-screen display through
libctru.

## Sections

- **Home** — project status and frontend/core separation.
- **Game Library** — planned game-image listing; no game loader is implemented.
- **System** — BIOS configuration status. The user must supply a BIOS dump from
  their own console; BIOS files are not distributed.
- **Settings** — display, audio, controls and performance placeholders.
- **About** — project target, license and prototype status.

## Controls

- Bottom screen: tap one of the five navigation sections.
- D-pad Left/Right: switch sections.
- B: return to Home.
- START: exit.

## Honest status

This is a UI shell, not a working PlayStation 2 emulator. No PS2 CPU, VU, GS,
IOP, CD/DVD, BIOS execution, or game compatibility is implemented. The New
Nintendo 2DS XL is also far below the practical hardware requirements for
general PS2 emulation; this repository must not promise that all PS2 games
will run.

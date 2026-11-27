# XAVRX-PS2

**Experimental PlayStation 2 frontend prototype for the New Nintendo 2DS XL.**

> Status: interface shell only. This project does not currently boot or emulate PS2 games.

## Interface

The initial dual-screen interface includes Home, Game Library, System, Settings and About sections. Navigation uses the touchscreen and D-pad.

## Build

Requires devkitPro, devkitARM and libctru:

```sh
make
```

The build produces `build/xavrx-ps2.3dsx`. GitHub Actions builds and uploads this artifact on pushes to `main`.

## Reality check

A New Nintendo 2DS XL does not have the CPU/GPU resources required for practical general-purpose PlayStation 2 emulation. This repository is an experimental learning project; full game compatibility is not a realistic promise. The frontend is being built separately from any future emulation research.

## BIOS and games

No BIOS files or commercial game images are included. Users must only use files they are legally entitled to use.

## License

GNU General Public License v3.0. See [LICENSE](LICENSE).

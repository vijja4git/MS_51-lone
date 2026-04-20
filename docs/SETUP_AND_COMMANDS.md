# SETUP AND COMMANDS

This document describes a fresh-clone workflow for this MS51 + SDCC repository.

## 1) Clone

```sh
git clone <your-repo-url>
cd <repo-dir>
```

## 2) Install required tools

### Ubuntu / Debian

```sh
sudo apt-get update
sudo apt-get install -y sdcc build-essential
```

Notes:
- `sdcc` provides the MS51 firmware compiler.
- `build-essential` provides `cc` for host-side unit tests.
- `packihx` is expected to be installed with SDCC.

## 3) Build firmware

```sh
make
```

Expected artifacts:
- `build/namur_ms51.ihx`
- `build/namur_ms51.hex`

## 4) Run host tests

```sh
make test
```

Expected output includes:
- `All NAMUR logic tests passed.`

## 5) Clean build outputs

```sh
make clean
```

## Troubleshooting

### `sdcc: command not found`
Install SDCC and re-run `make`.

### `packihx: command not found`
Reinstall SDCC or ensure package components are complete.

### Host test compile failures with `cc`
Install `build-essential` (or equivalent C compiler package).

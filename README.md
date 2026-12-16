# Speedify v1.0.0

Speedify is a Geode mod project for Geometry Dash 2.2091. It adds **two** custom speed portals:

- **5x Speed Portal**
- **6x Speed Portal**

The game's original **1x, 2x, 3x and 4x** portals remain in place. Speedify adds two extra buttons to the existing speed-portal category in the editor; it does not replace the native portals.

## How the added speed works

When a Speedify portal is activated, the mod changes the effective player movement multiplier during `PlayerObject::update`. The target is calculated relative to the game's native 1x player-speed baseline, rather than multiplying `PlayLayer::update`'s frame delta. This is intended to increase the player's actual horizontal movement through the normal player physics/collision update, not merely animate the portal faster or speed up the entire scene clock.

A native 1x-4x speed portal clears Speedify's extra multiplier and then continues using the game's built-in speed handling. Level initialization and reset also clear the added speed.

**Known limitations of v1.0.0:** music is not pitch/time-stretched; platformer-mode movement is not specifically tuned; multiplayer/network behavior is not tested. The project has not yet been built or play-tested against an installed Geometry Dash 2.2091 game in this environment.

## Compatibility target

- Geometry Dash: **2.2091**
- Geode SDK: **v6.1.0**
- Mod ID: `tobyadd.speedify`

## Platform build matrix

The included GitHub Actions workflow builds every target currently documented by Geode's official build action:

1. iOS
2. Android 32-bit
3. Android 64-bit
4. Windows 64-bit
5. macOS

It then adds a **Linux/Wine compatibility folder** containing a copy of the Windows 64-bit `.geode` file for Geometry Dash running through Wine/Proton. That folder is a compatibility copy, not a native Linux build.

The official Geode build action currently documents only `Win64`, `MacOS`, `iOS`, `Android32` and `Android64`; it does not document a Win32 target or a native Linux target. Therefore this project cannot honestly provide native Windows 32-bit and Linux builds through that workflow. The six packaged folders are five native Geode outputs (including both Android ABIs) plus one Wine compatibility copy.

## Generate the platform packages

1. Create a GitHub repository and upload the contents of this folder.
2. Open **Actions** → **Build Speedify v1.0.0**.
3. Select **Run workflow**, or push the project to `main` / `master`.
4. After the workflow completes, download the artifact named `Speedify-v1.0.0-6-targets`.

The source ZIP does **not** contain compiled `.geode` files. GitHub Actions must build them first.

## Custom-object requirement

The 5x and 6x portals use custom object IDs. A level containing these portals requires Speedify to be installed for those objects to load and behave correctly. Players without the mod may not see or process the custom portals correctly.

## Verification status

The archive contains source code and a CI workflow, not verified release binaries. A successful CI run and an in-game test of both portals are still required before distributing v1.0.0 as a working release.


## Fixes in the supplied source revision

- Added the Geode SDK with `add_subdirectory($ENV{GEODE_SDK} ...)` before
  calling `setup_geode_mod`. This directly fixes the reported CMake configure
  error: `Unknown CMake command "setup_geode_mod"`.
- Set the project C++ standard to C++23, matching the current Geode example
  project configuration.
- Moved the 6x portal sprite into `resources/`, matching the resource glob in
  `mod.json` (the original archive had a misspelled `resouces/` folder).

These are source/configuration fixes. A successful compile and in-game portal
registration still need to be verified by running the GitHub Actions workflow.

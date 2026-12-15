# Digital Filter Visualiser 

[![Version](https://img.shields.io/badge/version-0.1.0-blue)](https://github.com/Audio-Builders-Foundry/digital_filter_visualiser)
[![License?](https://img.shields.io/badge/license-AGPLv3-green)](LICENSE)
[![Year](https://img.shields.io/badge/year-2026-brightgreen)](https://github.com/Audio-Builders-Foundry/digital_filter_visualiser)
![Linux](https://github.com/Audio-Project-Workgroup/digital_filter_visualiser/workflows/Linux/badge.svg)
![Windows](https://github.com/Audio-Project-Workgroup/digital_filter_visualiser/workflows/Windows/badge.svg)
![MacOS](https://github.com/Audio-Project-Workgroup/digital_filter_visualiser/workflows/macOS/badge.svg)

<img src="data\UI.png" alt="Digital Filter Visualiser UI" width="634" />

## Description

Digital filters are a foundational concept in digital audio, but designing them presents certain challenges: from finding the right coefficients to checking for stability.

We present **Digital Filter Visualiser**: a tool that allows you to see the mathematical structure of linear time-invariant filters, calculate filter coefficients from your poles and zeros and vice versa, automatically ensure the stability, and instantly hear the result.

## Contents

- [Features](#features)
- [Building from source](#building-from-source)
- [Usage](#usage)
    - [Menu Controls](#menu-controls)
    - [Coefficients Table Editor](#coefficients-table-editor)
    - [Complex Plane Editor](#complex-plane-editor)
    - [Frequency Response Viewer](#frequency-response-viewer)
<!-- - [FAQ](#faq) -->
- [Future Work](#future-work)
- [Become Contributor](#become-contributor)
- [Acknowledgments](#acknowledgments)

## Features

**Digital Filter Visualiser** features 5 autosynchronized representations of a filter, including interactive visual interfaces, to provide utility in both learning and creating. These include:
- a graphical editor for zeros and poles position in a complex plane
- a coefficients table editor
- a formula representation of the polynomial 
- phase response viewer
- magnitude response viewer

A method to convert coefficients to roots is provided using the Francis implicit double shift QR algorithm. 

## Building from Source

Build supports both Standalone and VST3 binaries. To build **Digital Filter Visualiser** **CMake** is required.

To download the source code:

```
$ git clone --recurse-submodules https://github.com/Audio-Project-Workgroup/digital_filter_visualiser.git && cd digital_filter_visualiser
```

To build on Windows platform, simply run:

```
build
```

To build on MacOS & Linux, run:
```
./build.sh
```

## Usage

**Digital Filter Visualiser** can be used either as a standalone application or as a VST3 plugin from within your DAW.

Before using the application, have in mind the following. Drawing from theory, for an IIR filter to be stable, all poles must lie strictly inside the unit circle in the complex plane. The **Digital Filter Visualiser** automatically enforces this constraint after every change, preventing poles from being placed on or outside the unit circle.

The following sections describe the available controls and their functionality.

#### Menu Controls

Controls | Description
:-- | --:
Undo | Revert the last change
Redo | Restore the last undone change
Add root | Add a new pole or zero to the filter (see note below)
Export | Export the current **Filter Coefficients** or **Processor Chain Parameters**
Load | Load an audio file
Playback | Start audio playback
Stop | Stop audio playback
Loop | Repeat playback when it finishes
Level slider | Adjust the audio playback level

> Note: Adding a new root adds a new zero at (1,0), corresponding to 0 degrees on the polar axis. If the number of poles becomes smaller than the number of zeros, a new pole is also added at the centre of the unit circle, that is at (0,0). In general, the number of zeros can never exceed the number of poles.

#### Complex Plane Editor

- Adding roots:

Use **Right-click** for adding a pole, and **Ctrl+Right-click** for adding a zero.

You can also press the **ADD ZERO** button to add a zero at (1; 0).

- Moving roots:

The **Complex Plane Editor** allows users to move poles and zeros by dragging them.  Poles and zeros can also be merged by dropping them onto one another. Zeros can be dragged outside the unit circle, but poles cannot. 

There are three lock modes for moving the roots. Each of them corresponds to a dedicated button.
The **NONE** mode is enabled by default and allows you to move a root freely in any direction.
Use **MAGN.** mode to lock the root's magnitude.
Use **ANGLE** mode to lock the root's argument.

Roots that have a non-zero imaginary part are always created and moved together with their complex-conjugate pairs.

If a root approaches the real axis, the axis changes color. If the mouse button is released at this point, the root will "fall" onto the axis together with its complex-conjugate pair, and its imaginary part will be set to zero. However, the order of the root will not be added to the order of its complex-conjugate pair. Conversely, when a root is moved so that its imaginary part becomes non-zero, its complex-conjugate pair is created with the same order. Therefore, in both cases, the total order of the poles changes. 

- Modifying root order:

Each root has individual `+`, `-`, and `X` buttons. Plus (`+`) increases the root order by one, and minus (`-`) decreases the root order by one. If the order of the root is one, further reducing the order of the root completely erases the root. So does the `X` button for roots of any arbitrary order. However, the total order of zeros can never exceed the total order of poles. In order to preserve this, it is impossible to reduce the total order of poles to a value less than the total order of zeros. Besides that, additional poles at zero are automatically added if the total order of zeros increases to a value exceeding the total order of poles.

- Moving a plot:

Click and drag a plot for moving, use mouse wheel for changing its scale.

#### Coefficients Table Editor 

The **Coefficients Table Editor** allows users to have an overview and edit filter coefficients by double-clicking the corresponding cells. Pressing the **Recalculate** button updates the filter state. If the changes result in an unstable filter, the changes are aborted and automatically reverted back to the previous state.

#### Frequency Response Viewer

Controls | Description
:-- | --:
Magnitude | Display the filter's magnitude response
Phase | Display the filter's phase response
Both | Display both magnitude and phase responses
Linear | Use a linear frequency scale
Log | Use a logarithmic frequency scale
Zoom In | Magnify the response plot
Zoom Out | Reduce the magnification of the response plot

## Future Work

**Digital Filter Visualiser** is a tool with room for future development. The followinng are some potential areas for future work:

- [x] Implement message display (i.e. informing user when changes resulted in unstable filter)
- [ ] [Accessibility support](https://github.com/Audio-Builders-Foundry/digital_filter_visualiser/discussions/2s)

## Become Contributor

Contributions to the project are welcome. Feel free to open an issue, submit a pull request, suggest features, to help improve the project and get involved. 

## Acknowledgments

Born from connections made at [ADC 24](https://audio.dev/archive/adc24-bristol/) and continued at [ADC 25](https://audio.dev/archive/adc25-bristol/), this project exists thanks to the [Audio-Builders-Foundry's](https://github.com/Audio-Builders-Foundry) initiative to unite developers with shared interests under the scope of music and IT. Special appreciation to all the people who contributed their time to it.

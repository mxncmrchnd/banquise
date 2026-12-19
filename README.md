# Banquise

![logo](./assets/logo.png)

Banquise is a multiband, bidirectional compressor, built with JUCE.

![Version](https://img.shields.io/badge/version-0.0.2-99ccff?style=flat-square&labelColor=13171c)
![License](https://img.shields.io/badge/license-GPL%20v3-99ccff?style=flat-square&labelColor=13171c)
![Language](https://img.shields.io/badge/language-C%2B%2B17-99ccff?style=flat-square&labelColor=13171c)
![Formats](https://img.shields.io/badge/formats-VST3%20%7C%20AU%20%7C%20Standalone-99ccff?style=flat-square&labelColor=13171c)
![Platforms](https://img.shields.io/badge/platforms-Windows%20%7C%20macOS%20%7C%20Linux-99ccff?style=flat-square&labelColor=13171c)
![Downloads](https://img.shields.io/github/downloads/mxncmrchnd/banquise/total?style=flat-square&color=99ccff&labelColor=13171c)
![Repo Size](https://img.shields.io/github/repo-size/mxncmrchnd/banquise?style=flat-square&color=99ccff&labelColor=13171c)

## Summary

- [Installation](#installation)
    - [Direct download](#direct-download)
    - [Build from source](#build-from-source)
- [Features](#features)
- [Dependencies](#dependencies)
- [License](#license)
- [Contact](#contact)

## Installation

### Direct download

Download the files from the [latest release](https://github.com/mxncmrchnd/banquise/releases/latest):

| File | Contents |
|---|---|
| `Banquise-<version>-VST3.zip` | The VST3 plugin, one bundle for Windows, macOS and Linux |
| `Banquise-<version>-macOS-AU.zip` | The Audio Unit, for Logic Pro and GarageBand |
| `Banquise-<version>-Standalone-<platform>.zip` | The standalone app, for Windows, macOS or Linux |

Unzip, then move the plugin to your plugin folder, and rescan plugins in your DAW:

| Platform | VST3 (`Banquise.vst3`) | AU (`Banquise.component`) |
|---|---|---|
| Windows | `C:\Program Files\Common Files\VST3` | |
| macOS | `/Library/Audio/Plug-Ins/VST3` | `/Library/Audio/Plug-Ins/Components` |
| Linux | `~/.vst3` | |

On macOS, the builds are not notarized, so Gatekeeper may refuse to open them. Remove the quarantine flag once, in a terminal:

```bash
xattr -dr com.apple.quarantine /Library/Audio/Plug-Ins/VST3/Banquise.vst3
```

(Same for `Banquise.component` or `Banquise.app`.)

### Build from source

First check the [dependencies](#dependencies), then:

```bash
git clone https://github.com/mxncmrchnd/banquise.git
cd banquise
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

JUCE is downloaded automatically. To use a local copy instead, add `-DJUCE_DIR=path/to/JUCE` to the first `cmake` command.

The built plugin and app are in `build/Banquise_artefacts/Release`.

## Features

## Dependencies

- [JUCE 8](https://juce.com/) (downloaded by CMake)
- CMake 3.22+
- A C++17 compiler:
    - Windows: [Visual Studio](https://visualstudio.microsoft.com/) or the [Build Tools](https://visualstudio.microsoft.com/visual-cpp-build-tools), with "Desktop development with C++"
    - macOS: Xcode
    - Linux: GCC or Clang, plus the JUCE development packages:
      ```bash
      sudo apt install libasound2-dev libjack-jackd2-dev libfreetype6-dev libfontconfig1-dev \
        libx11-dev libxcomposite-dev libxcursor-dev libxext-dev libxinerama-dev \
        libxrandr-dev libxrender-dev libgl1-mesa-dev
      ```

## License

Banquise is licensed under the [GPL v3](./LICENSE) license, in compliance with the JUCE open source license.

This project uses the [Manrope](https://github.com/sharanda/manrope) and [Kode Mono](https://kodemono.com/) typefaces. Manrope and Kode Mono are open-source fonts licensed under the [SIL Open Font License 1.1](https://openfontlicense.org/).

## Contact

If you have any question about the project, you can : 
- [open an issue](https://github.com/mxncmrchnd/banquise/issues)
- contact me on [LinkedIn](https://www.linkedin.com/in/m-marchand/) or through [my website](https://mxncmrchnd.github.io/)

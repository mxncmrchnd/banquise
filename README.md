# Banquise

![logo](./assets/logo.png)

Banquise is a multiband, bidirectional compressor, built with JUCE.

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

- Download the latest release
- Copy the ``Banquise.vst3`` folder to your location of choice

### Build from source

If you wish to build from source, first check [dependencies](#dependencies).

To build from source, clone the repository and build from that folder.
````bash
git clone https://github.com/mxncmrchnd/banquise.git
cd ./banquise
cmake -B build
cmake --build build --config Release
````

The built plugin will be located at ``build/Banquise_artefacts/Release/Banquise.vst3``. From there, follow the instructions from [Direct download](#direct-download).

## Features

## Dependencies

- [JUCE 8](https://juce.com/)
- CMake 3.22+

## License

Banquise is licensed under the [GPL v3](./LICENSE) license, in compliance with the JUCE open source license.

This project uses the [Manrope](https://github.com/sharanda/manrope) and [Kode Mono](https://kodemono.com/) typefaces. Manrope and Kode Mono are open-source fonts licensed under the [SIL Open Font License 1.1](https://openfontlicense.org/).

## Contact

If you have any question about the project, you can : 
- [open an issue](https://github.com/mxncmrchnd/banquise/issues)
- contact me on [LinkedIn](https://www.linkedin.com/in/m-marchand/) or through [my website](https://mxncmrchnd.github.io/)

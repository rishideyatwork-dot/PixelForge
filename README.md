# PixelForge
![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)

PixelForge is a small, menu-driven image processing program written in C. It loads grayscale images, applies basic pixel operations, and saves the result as a Portable Graymap (PGM) file. The project is intended as a beginner-friendly example of C structs, dynamic memory, file I/O, and modular code.

## Features

- Load ASCII PGM (`P2`) images, including files with PGM comments.
- Invert pixel values.
- Adjust brightness with values from `-255` to `255`.
- Convert the image to black and white with a threshold from `0` to `255`.
- Adjust contrast with a finite floating-point factor.
- Flip the image horizontally or vertically.
- Save the current image as an ASCII PGM (`P2`) file.
- Restore the image to its original loaded state.
- Display image dimensions and pixel count.
- Open a BMP preview in the Windows default image viewer.

## Requirements

- Windows
- GCC (for example, MinGW-w64)
- GNU Make

The preview feature uses the Windows `start` command. The Makefile uses `mkdir` and `rm`, so run it in an environment that provides GNU Make and a compatible shell, such as an MSYS2/MinGW terminal.

## Build

From the PixelForge project directory, run:

```sh
make
```

The executable is created at `build/pixelforge.exe`.

To remove the compiled executable:

```sh
make clean
```

## Run

Start the application with:

```sh
make run
```

When prompted for an input image, enter a path to a P2 PGM file, for example:

```text
samples/test.pgm
```

Use the numbered menu to apply operations. Choose **View Current Image** to open the current in-memory result. Choose **Save Image** to write the processed pixels to a PGM file, for example `samples/edited.pgm`.

The console prompts read filenames as a single word, so enter paths without spaces. Preview output is written to `preview.bmp` in the current working directory and is regenerated when another preview is opened.

## Project layout

```text
PixelForge/
|-- Makefile
|-- README.md
|-- samples/
|   `-- test.pgm
`-- src/
    |-- main.c
    `-- core/
        |-- image.c / image.h
        |-- io.c / io.h
        `-- processing.c / processing.h
```

`image` contains the grayscale image representation and pixel access helpers. `io` handles PGM loading and saving, as well as Windows BMP preview generation. `processing` contains the image operations, and `main.c` provides the interactive menu.

## Supported image format

Input and saved images use the ASCII PGM `P2` format. Pixel values are normalized to the internal 8-bit grayscale range (`0` to `255`) while loading. Other formats, including binary PGM (`P5`) and color images, are not supported.

## Security

See [SECURITY.md](SECURITY.md) for vulnerability reporting guidance.

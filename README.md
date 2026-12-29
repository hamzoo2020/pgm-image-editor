# PGM Image Editor

A command-line application written in C++ for editing grayscale PGM images. The project was developed as part of the Object-Oriented Programming 2 (OOP2) course.

The goal is to apply a sequence of image transformations while supporting undo, redo, and a limited transformation history.

## Features

- Load and save grayscale PGM images.
- Invert pixel values.
- Rotate images 90 degrees clockwise or counterclockwise.
- Increase or decrease image brightness.
- Undo and redo transformations.
- Display the transformation history.
- Automatically remove the oldest transformation when the history is full.

Executing a new transformation after an undo permanently removes all undone transformations from the history.

## Technologies

- C++ (C++14 or later)
- C++ Standard Library (STL)
- Object-oriented programming and polymorphism
- Templates and a custom circular buffer
- Custom iterator and range-based for loops
- Smart pointers (`std::unique_ptr`)
- Microsoft Visual Studio

## Supported PGM Format

The application supports only binary PGM (`P5`) grayscale images with:

- No comments in the file header.
- Width and height up to 512 pixels each.
- A maximum pixel value of 255 (8-bit grayscale).
- A header consisting of three lines, using LF line endings and a single space between width and height.

Example header for a 256 × 128 image:

```text
P5
256 128
255
```

The header must be followed immediately by the binary pixel data, with exactly one byte per pixel and no additional bytes. ASCII PGM (`P2`) images are not supported.

## How to Run

Build the project in Visual Studio, then run the executable with four command-line arguments:

```text
main.exe <input_image> <commands_file> <output_image> <history_capacity>
```

Example from PowerShell:

```powershell
.\x64\Debug\main.exe input.pgm commands.txt output.pgm 5
```

Adjust the executable path if necessary. The history capacity must be an integer between 1 and 50.

Alternatively, in Visual Studio, open the project properties, navigate to **Configuration Properties > Debugging**, and enter the following under **Command Arguments**:

```text
input.pgm commands.txt output.pgm 5
```

## Available Commands

Commands are case-sensitive and must be written on separate lines in a text file.

| Command | Description |
| --- | --- |
| `INVERT` | Inverts grayscale pixel values. |
| `ROTATE_CW` | Rotates the image 90 degrees clockwise. |
| `ROTATE_CCW` | Rotates the image 90 degrees counterclockwise. |
| `BRIGHTNESS d` | Adjusts brightness by an integer from -255 to 255. Pixel values are limited to the range 0–255. Use one space before the argument. |
| `UNDO` | Undoes the most recent applied transformation, if available. |
| `REDO` | Reapplies the next undone transformation in execution order, if available. |
| `HISTORY` | Displays the stored transformations from oldest to newest, marking undone transformations. |

Example `commands.txt`:

```text
ROTATE_CW
INVERT
UNDO
BRIGHTNESS -15
HISTORY
```

After processing all commands, the application saves the resulting image to the specified output file.

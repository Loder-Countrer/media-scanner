# Media Scanner

Media Scanner is a C++ application for Linux that periodically scans the user's home directory, finds multimedia files and writes the result to a JSON file.

The output file is created in the home directory:

```text
~/.media_files
```

## Features

- recursive scan of the home directory;
- detection of audio, video and image files;
- JSON output;
- periodic scanning every 30 seconds;
- handling of inaccessible files and directories.

## Supported extensions

### Audio

```text
.mp3 .wav .flac .ogg .aac .m4a
```

### Video

```text
.mp4 .mkv .avi .mpg .mpeg .mov .webm
```

### Images

```text
.jpg .jpeg .png .bmp .gif .webp
```

## Requirements

- Linux
- CMake
- C++17 compiler, for example g++

## Build

```bash
mkdir build
cd build
cmake ..
make
```

## Run

From the `build` directory:

```bash
./media_scanner
```

To stop the program:

```text
Ctrl + C
```

## Output example

```json
{
  "audio": ["Music/song.mp3"],
  "video": ["Videos/movie.mp4"],
  "images": ["Pictures/photo.jpg"]
}
```

## Notes

The program scans the home directory recursively and stores relative file paths in `.media_files`.

# ScanMedia

Small program that scans target directory (`$HOME` by default) and stores paths to
discovered media files into .media_files file (in JSON format)

# Building

Go into project root and run:

```sh
mkdir build && cd build
cmake ..
cmake --build .
```

# Running

`scanmedia [options]`

## Options

`--path <directory>` - path to directory for scanning

`--interval <seconds>` - interval between scans

## Example:

```sh
# Scan ~/MyMedia for media files every hour
scanmedia --path ~/MyMedia --interval 3600
```

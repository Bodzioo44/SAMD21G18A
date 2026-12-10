## Build

```powershell
cmake -S . -B build -G Ninja "-DCMAKE_TOOLCHAIN_FILE:FILEPATH=.\cmake\arm-none-eabi.cmake"
```

```powershell
cmake --build build
```

## Upload

Keep the upload offset at `0x2000` so the bootloader is not overwritten:

```powershell
bossac --port=COM8 --offset=0x2000 --erase --write --verify --reset .\build\firmware.bin
```
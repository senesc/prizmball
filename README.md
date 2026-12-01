# PrizmBall
An 8-Ball implementation for the Casio FX-CG50 using [libfxcg](https://github.com/Jonimoose/libfxcg)

![prizmball demo](screenshots/prizmball.gif)

## Build & install
Requirements for build are
- `sh3eb-elf-gcc` ([AUR](https://aur.archlinux.org/packages/sh3eb-elf-gcc))
- `sh3eb-elf-binutils` ([AUR](https://aur.archlinux.org/packages/sh3eb-elf-binutils))
- [mkg3a](https://github.com/tari/mkg3a) ([AUR](https://aur.archlinux.org/packages/mkg3a))
- [libfxcg](https://github.com/Jonimoose/libfxcg)
and it's necessary to set them up as per the [PrizmSDK Setup Guide](https://prizm.cemetech.net/Tutorials/PrizmSDK_Setup_Guide/)
To compile it suffices to run `make` and copy the output `prizmball.g3a` to the main storage of the calculator.
A prebuilt `prizmball.g3a` is also available.


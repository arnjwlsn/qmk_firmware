# arnjwlsn's Corne layout

## Compiling

```sh
./util/docker_build.sh clean
./util/docker_build.sh crkbd:arnjwlsn
```

## Flashing

```sh
./util/docker_build.sh crkbd:arnjwlsn:flash
```

### Enable Bootloader Mode
Boot loading mode must be enabled when flashing the keyboard. Press the button
next to the right screen to enable this. 

In the past, the computer was unable to recognize and communicate with the 
keyboard's bootloader. 

Run `./util/install_udev.sh` from the repo root to install the udev rules.

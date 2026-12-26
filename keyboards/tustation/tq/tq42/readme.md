# TuStation TQ42

A 42-key staggered mechanical keyboard with dual spacebars and an STM32F103RCT6 microcontroller.

* Keyboard Maintainer: [TuStation Team](https://github.com/tustation)
* Hardware Supported: TQ42 PCB, STM32F103RCT6
* Hardware Availability: [TuStation Wiki](http://wiki.tustation.cn:100/)

## Features

- 42 keys across four staggered rows, with 2.25u and 2.75u spacebars
- 4×12 matrix
- STM32F103RCT6 MCU, stm32duino bootloader
- Single-color backlight with four synchronized indicator LEDs
- Independent Caps Lock indicator by default
- Vial-compatible via vial keymap
- QMK extrakey, mousekey, NKRO supported

The left spacebar sends Space. Hold the right spacebar for the number and backlight layer. Hold the rightmost key on the third row for the F-key and navigation layer.

While holding the right spacebar, press Z to dim the backlight, X to toggle breathing, C to toggle the backlight, V to cycle brightness levels, or B to brighten it.

## Bootloader

Enter the bootloader in any of the following ways:

* **Bootmagic reset**: Hold down the top-left key while plugging in the USB
* **Physical reset button**: Short press the RST button on the PCB

## Making firmware

    make tustation/tq/tq42:default
    make tustation/tq/tq42:vial

By default, `TUSTATION_USE_CAPS_LOCK_LED=1` uses TIM3 CH2 on PB5 for the independent Caps Lock indicator. Set it to `0` to use the same PWM channel as a sixth backlight channel.

    make tustation/tq/tq42:vial EXTRAFLAGS=-DTUSTATION_USE_CAPS_LOCK_LED=0

## Flashing

    make tustation/tq/tq42:default:flash
    make tustation/tq/tq42:vial:flash

## QMK Build Environment

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

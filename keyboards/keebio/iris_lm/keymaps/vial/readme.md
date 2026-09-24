# Iris LM-K Rev. 1 Vial keymap

This keymap provides 16 editable Vial layers for `keebio/iris_lm/k1`. The default key assignments and Vial features are otherwise unchanged from the upstream keymap. Personal layouts are stored on the keyboard and should be backed up separately as Vial `.vil` exports.

After setting up the QMK build dependencies and this repository's ChibiOS submodules, build from the repository root:

```sh
make keebio/iris_lm/k1:vial -j4
```

The resulting file is `keebio_iris_lm_k1_vial.bin`. It is intended only for the **Iris LM-K Rev. 1**, not the LM-G. Both halves have separate microcontrollers and must be flashed separately. Building does not flash either half.

Vial-QMK generates a new random `BUILD_ID` when it builds. A newly built binary therefore differs from an earlier build, even if the keymap has not changed. Flashing a build with a different ID can reset the keyboard's saved layout and settings. Export the current layout from Vial before flashing and restore it afterward if necessary.

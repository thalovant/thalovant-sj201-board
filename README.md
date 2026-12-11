<p align="center">
  <a href="https://thalovant.com/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/thalovant/.github/main/profile/assets/thalovant-logo-dark.png">
      <img src="https://raw.githubusercontent.com/thalovant/.github/main/profile/assets/thalovant-logo-light.png" alt="Thalovant" width="320">
    </picture>
  </a>
</p>

# Thalovant SJ201 for Mycroft Mark II

[![Package build](https://github.com/thalovant/thalovant-sj201-board/actions/workflows/package-review.yml/badge.svg)](https://github.com/thalovant/thalovant-sj201-board/actions/workflows/package-review.yml) [![Release](https://img.shields.io/github/v/release/thalovant/thalovant-sj201-board)](https://github.com/thalovant/thalovant-sj201-board/releases/latest) [![Licence](https://img.shields.io/badge/licence-see%20notice-5c6bc0)](LICENSE) [![Docs](https://img.shields.io/badge/docs-docs.thalovant.com-5c6bc0)](https://docs.thalovant.com/)

Thalovant maintains Linux board support for the SJ201 audio board in the Mycroft Mark II. The work builds on OpenVoiceOS’s VocalFusionDriver and Mycroft AI’s Mark II hardware designs and bring-up tools.

[Thalovant](https://thalovant.com/) · [Thalovant Docs](https://docs.thalovant.com/) · [Thalovant Journal](https://journal.thalovant.com/)

Read the Journal story [Twelve lights on the workbench](https://journal.thalovant.com/sj201-board/) for the LED ring test, Thalovant’s upstream VocalFusion contributions, and why this board has its own repository.

## Mark II demo

[![Watch the Thalovant Mark II demo on YouTube](https://thalovant.com/assets/thalovant-mark-ii-local-voice-video.jpg)](https://www.youtube.com/watch?v=acNXUKS4DiY)

[Watch the Mark II demo on YouTube](https://www.youtube.com/watch?v=acNXUKS4DiY)

## SJ201 R10 validation

Built and tested on **Raspberry Pi OS Lite (Trixie, 64-bit)**.

On a Mycroft Mark II with an SJ201 R10 and Raspberry Pi 4 Model B Rev 1.5, Thalovant ran its standalone ring diagnostic through a 12-LED walk, solid red, green and blue, and off. Each command completed successfully.

## Upstream projects

- [OpenVoiceOS VocalFusionDriver](https://github.com/OpenVoiceOS/VocalFusionDriver) — Linux VocalFusion driver and upstream board support.
- [Mycroft AI Mark II hardware designs](https://github.com/MycroftAI/hardware-mycroft-mark-II) — Mark II and SJ201 hardware reference.
- [Mycroft AI Mark II hardware testing](https://github.com/MycroftAI/mark-ii-hardware-testing) — upstream board bring-up and hardware testing resources.

## Why this repository exists

[OpenVoiceOS VocalFusionDriver](https://github.com/OpenVoiceOS/VocalFusionDriver) is the upstream driver this work builds on. Thalovant maintains this downstream repository for the Mycroft Mark II because the work here spans several pieces that need to be built and checked together: kernel compatibility updates, DKMS packaging, SJ201 device tree overlays, and a standalone R10 LED ring diagnostic. This gives Mark II owners one place to find the board support Thalovant maintains and validates, while preserving attribution to OpenVoiceOS and Mycroft AI.

## Code scope

- VocalFusion Linux sound card driver, DKMS packaging, and audio overlays for Raspberry Pi 4 and 5.
- Optional GPIO button overlays for Raspberry Pi 4 and 5.
- Standalone 12-LED diagnostic and the R10 PWM fan overlay it needs on Raspberry Pi 4 Model B.

The DKMS package installs the driver and overlays. Run the LED diagnostic directly from this checkout. Use the appropriate stock device software and firmware for full board initialization.

## Build

With matching Linux kernel headers and the device tree compiler installed:

```sh
make module
make dtbos
```

On Debian, the package build also requires debhelper and DKMS:

```sh
dpkg-buildpackage -us -uc -b
```

## Mark II buttons

The package includes optional overlays for volume up, volume down, voice command, and the microphone mute switch. Add one overlay line to the Pi's boot configuration (typically `/boot/firmware/config.txt` on Raspberry Pi OS):

| Raspberry Pi | Boot configuration line |
| --- | --- |
| Pi 4 | `dtoverlay=sj201-buttons-overlay` |
| Pi 5 | `dtoverlay=sj201-buttons-overlay-pi5` |

If a button overlay is already enabled, keep a single button overlay entry for your Pi. After reboot, select **SJ201 Buttons** in `sudo evtest` and check for `KEY_VOLUMEUP`, `KEY_VOLUMEDOWN`, `KEY_VOICECOMMAND`, and `KEY_MICMUTE`. Applications can subscribe to these standard Linux input events to implement actions.

The GPIO mapping follows the [OpenVoiceOS Pi 4](https://github.com/OpenVoiceOS/VocalFusionDriver/blob/main/sj201-buttons-overlay.dts) and [Pi 5](https://github.com/OpenVoiceOS/VocalFusionDriver/blob/main/sj201-buttons-overlay-pi5.dts) board references.

## R10 LED ring diagnostic

On a Raspberry Pi 4 Model B with the SJ201 R10, load the R10 PWM fan overlay and disable onboard analog audio. Stop any other ring controller before running the diagnostic and restore it afterwards.

```sh
sudo userspace/bin/sj201-r10-ring-test walk
sudo userspace/bin/sj201-r10-ring-test solid --colour blue
sudo userspace/bin/sj201-r10-ring-test off
```

See [LICENSE](LICENSE) for upstream attribution and redistribution status.

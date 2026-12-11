<p align="center">
  <a href="https://thalovant.com/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/thalovant/.github/main/profile/assets/thalovant-logo-dark.png">
      <img src="https://raw.githubusercontent.com/thalovant/.github/main/profile/assets/thalovant-logo-light.png" alt="Thalovant" width="320">
    </picture>
  </a>
</p>

# Thalovant SJ201 for Mycroft Mark II

Thalovant maintains Linux board support for the SJ201 audio board in the Mycroft Mark II. The work builds on OpenVoiceOS’s VocalFusionDriver and Mycroft AI’s Mark II hardware designs and bring-up tools.

[Thalovant](https://thalovant.com/) · [Thalovant Docs](https://docs.thalovant.com/) · [Thalovant Journal](https://journal.thalovant.com/)

## Why this repository exists

[OpenVoiceOS VocalFusionDriver](https://github.com/OpenVoiceOS/VocalFusionDriver) is the upstream driver. Thalovant maintains this downstream repository for the Mycroft Mark II because our kernel compatibility changes, DKMS packaging, device tree overlays, and standalone R10 LED diagnostic need to be built and checked together. It gives Mark II owners one place to find the board support Thalovant maintains and validates.

## Mark II demo

[![Watch the Thalovant Mark II demo on YouTube](https://thalovant.com/assets/thalovant-mark-ii-local-voice-video.jpg)](https://www.youtube.com/watch?v=acNXUKS4DiY)

[Watch the Mark II demo on YouTube](https://www.youtube.com/watch?v=acNXUKS4DiY)

## SJ201 R10 validation

On a Mycroft Mark II with an SJ201 R10 and Raspberry Pi 4 Model B Rev 1.5, Thalovant ran its standalone ring diagnostic through a 12-LED walk, solid red, green and blue, and off. Each command completed successfully.

## Upstream projects

- [OpenVoiceOS VocalFusionDriver](https://github.com/OpenVoiceOS/VocalFusionDriver) — Linux VocalFusion driver and upstream board support.
- [Mycroft AI Mark II hardware designs](https://github.com/MycroftAI/hardware-mycroft-mark-II) — Mark II and SJ201 hardware reference.
- [Mycroft AI Mark II hardware testing](https://github.com/MycroftAI/mark-ii-hardware-testing) — upstream board bring-up and hardware testing resources.

## Release status

This preview contains project documentation. Source and Debian packages are pending redistribution clearance.

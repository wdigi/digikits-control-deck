# Share firmware

Start with a fork. Use one branch per contribution. Open a pull request for review when your branch is ready.

## New four-key profile

1. Copy `firmware/key-test` to `firmware/my-deck`. Use a unique lowercase folder name with hyphens.
2. Edit `profile.h`. Supply four strings in GP2 to GP5 order. Use 1–12 lowercase English letters or digits per key. This example leaves Enter to the operator.
3. Add this target to `platformio.ini` and replace both occurrences of my-deck with your name.

```ini
[env:my-deck]
build_flags = -Ifirmware/my-deck
```

4. Add a row to the README with a link, intended application, wiring and expected output. Include a sample use. Note the host keyboard layout and any required command aliases.
5. Run `sh tests/run.sh` and `pio run -e my-deck`. Test in a blank editor with other software closed. Report the result honestly, including anything you could not try.

## Different firmware or hardware

For a new runtime, display, encoder, or wiring scheme, create a separate project under `ports/<name>/` or link your public repository in the catalog by pull request. Include source, license, pinned build instructions, board revision, diagram, USB interfaces, input behavior, tests and recovery steps. Add a dedicated test command for each port. The root profile tests only cover the four-button reference design.

Submit source for review. Keep compiled images, credentials, customer designs, private machine settings and automatic command execution out of contributions. Do not request access to someone else's device. Explain any host input or data storage. A maintainer reviews changes before acceptance. Contributions to this repository are offered under its MIT license. External projects keep their own licenses.

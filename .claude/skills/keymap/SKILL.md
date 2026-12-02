---
name: keymap
description: Change, build and flash Brock's ZSA Voyager layout. Use when he wants a key remapped, a layer changed, a QMK feature tried (Chordal Hold, combos, tapping terms), the keyboard flashed or rolled back, or the layout picture redrawn, even if he never says "keymap".
allowed-tools: Bash, PowerShell, Read, Edit, Write, Glob, AskUserQuestion
---

# Change the Voyager layout

The layout is **code-first** (since 2026-12-02): `lJwr0/` in this repo is the only source of truth.
Oryx is retired. Never edit the layout in Oryx and never run anything that fetches from it; the
`oryx` branch is history only.

## The files

- `lJwr0/keymap.c`: the layers (`keymaps[]`), per-key tapping terms (`get_tapping_term`), custom
  behaviour (`process_record_user`, `caps_word_press_user`), Orbital Mouse keys (`OM_*`, layer 4).
- `lJwr0/config.h`: tap-hold settings (`PERMISSIVE_HOLD`, `FLOW_TAP_TERM`), mouse and trackball.
- `lJwr0/rules.mk`: feature switches (`CAPS_WORD_ENABLE`, `REPEAT_KEY_ENABLE`, ...).
- `lJwr0/keymap.json`: community modules (`getreuer/orbital_mouse`, the zsa ones).
- `keymap-drawer/config.yaml`: how the picture names keys. `keymap-drawer/keymap.svg` is drawn by
  the build; never edit it by hand.

`LAYOUT_voyager(...)` takes 52 keys in this order: four rows of 12 (left six then right six, top
row first), then the four thumb keys (left outer, left inner, right inner, right outer).
Layers: 0 Main, 1 Gaming (`TT(1)`), 2 Sym+Num, 3 Nav, 4 System.

**Colemak lives in Windows.** The board sends QWERTY and Windows (built-in Colemak, KBDCMK)
remaps it, so `KC_S` types `r`, `KC_SCLN` types `o`, `KC_P` types `;`. When Brock names a letter,
he means the Colemak letter: translate before editing. Shortcuts follow the Colemak letter too
(Ctrl+C is `KC_C`, but Ctrl+F is `KC_E`). The Caps Word fix treats `KC_SCLN` as a letter for this.

## Steps

1. `git fetch` then `git merge --ff-only origin/main` (the build pushes picture commits, so the
   clone is often one behind; plain `git pull` trips on the submodule).
2. Make the change. Read the QMK docs for any feature you add (docs.qmk.fm, or context7); ZSA's
   fork (`firmware25`) has Chordal Hold and Flow Tap (checked in `quantum/action_tapping.h`,
   2026-12-02); check there before assuming a newer QMK feature exists.
3. Tell Brock in plain words what will change, then commit and push. Stage only what you changed:
   the `qmk_firmware` submodule shows as modified locally and must not be committed by accident.
4. The push starts **Build firmware** (`.github/workflows/build.yml`) on its own:
   ```powershell
   $runId = gh run list --workflow build.yml --limit 1 --json databaseId --jq '.[0].databaseId'
   gh run watch $runId --exit-status
   ```
   `gh repo set-default Brock-Perreca/oryx-with-custom-qmk` is set (the upstream remote answers 403).
   If the build fails, read `gh run view $runId --log-failed`, fix, push again. Never flash a
   failed build.
5. Download the firmware somewhere real (not `$env:LOCALAPPDATA`: the Claude app's MSIX redirect
   hides it from the terminal zapp runs in):
   ```powershell
   $dest = "D:\Jarvis\assets\downloads\voyager-firmware\$runId"
   gh run download $runId --name voyager_lJwr0 --dir $dest
   $firmware = Get-ChildItem $dest -Include *.bin -Recurse | Select-Object -First 1
   ```
6. Flash: start `zapp flash "<full path to the .bin>"` in Brock's Terminal panel
   (`run_in_terminal`) so it is already waiting, then tell him to press the small reset button on
   the underside of the Voyager. Read the terminal for the success line. Never `zapp flash` an
   Oryx URL or run `zapp update`: both pull Oryx's firmware and drop the custom code.
7. Rollback: flash an older `.bin` from `D:\Jarvis\assets\downloads\voyager-firmware\`. Keep the
   last couple there, delete older ones.

## The picture

Every build redraws `keymap-drawer/keymap.svg` (shown in the README on GitHub) with letters as
Colemak. A new custom keycode shows its raw name until it gets a line in
`keymap-drawer/config.yaml`. Keymapp's live layer display reads the layout from Oryx, so it shows
the last Oryx revision (2026-12-01) and drifts from here on; the picture replaces it.

## Firmware updates

ZSA's QMK fork is the `qmk_firmware` submodule, pinned. To move to a newer ZSA release, update the
submodule to the new `firmware<N>` branch head and set `FIRMWARE_VERSION` in `build.yml` to match,
in one commit. Check `security\POLICY.md` in the Jarvis hub for the release cooldown.

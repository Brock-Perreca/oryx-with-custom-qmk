# Voyager layout (lJwr0)

Brock's ZSA Voyager layout, kept as QMK code. It started as a fork of
[poulainpi/oryx-with-custom-qmk](https://github.com/poulainpi/oryx-with-custom-qmk), which merged
Oryx edits with custom QMK code; since 2026-12-02 it is **code-first**: the layout lives only in
`lJwr0/`, and Oryx is no longer used.

![The layout, every layer](keymap-drawer/keymap.svg)

Letters are drawn as they type in Colemak: the board sends QWERTY and Windows remaps it.

## How a change ships

1. Edit `lJwr0/` (keymap, config, rules) and push to `main`.
2. **Build firmware** runs on its own: it builds the firmware (artifact `voyager_lJwr0`) and redraws
   the picture above with [keymap-drawer](https://github.com/caksoylar/keymap-drawer).
3. Flash the `.bin` with `zapp flash <file>` and press the reset button on the underside.

The full procedure, for agents, is the `/keymap` skill in `.claude/skills/keymap/`.

## What the custom code adds

- Orbital Mouse (getreuer's module) on the System layer, with QMK's own mouse keys blocked.
- Caps Word that treats `;` as a letter, because it types `o` in Colemak.
- Per-key tapping terms, Permissive Hold and Flow Tap for the home-row mods.

---
name: merge-oryx
description: Fetch and merge the oryx branch, resolve conflicts interactively, then flash the resulting firmware to the keyboard with zapp
disable-model-invocation: true
allowed-tools: Bash, PowerShell, Read, Edit, Write, Glob, AskUserQuestion
---

# Merge Oryx Branch

Merge changes from the `origin/oryx` branch into the current branch, handling conflicts interactively.

## Process

### 1. Fetch and Attempt Merge

```bash
git fetch
git merge origin/oryx
```

If the merge succeeds with no conflicts, report success and ask if the user wants to push.

### 2. If Conflicts Exist

For each conflicted file:

1. **Read the file** to find conflict markers (`<<<<<<<`, `=======`, `>>>>>>>`)

2. **Explain in plain English**:
   - What section of the file has a conflict
   - **"Your version (main)"**: Describe what your custom code does (e.g., "Your custom Orbital Mouse keys for cursor movement")
   - **"Oryx version"**: Describe what the Oryx-generated code does (e.g., "Oryx set these keys to KC_NO (disabled) because it doesn't know about your custom code")
   - Why they conflict

3. **Ask the user** using AskUserQuestion:
   - Present clear options:
     - Keep your version (main)
     - Keep Oryx version
     - Keep both/combine (explain how)
   - Include context about what each choice means

### 3. Resolve Conflicts

Based on user's choice:
- Edit the file to remove conflict markers
- Keep the appropriate code
- Ensure proper formatting

### 4. Finalize

After all conflicts are resolved:

```bash
git add <conflicted-files>
git commit -m "Merge origin/oryx: <brief description of resolution>"
git push
```

## Important Notes

- Always explain conflicts in non-technical terms when possible
- For QMK keymap conflicts, explain what each key/feature does
- Common pattern: Your custom keys (OM_*, QK_REP, etc.) vs Oryx's KC_NO or KC_TRANSPARENT
- If user is unsure, recommend keeping their custom code since Oryx doesn't know about it
- Verify the file compiles correctly after resolution if possible

## 5. Build & Flash (after push)

The **Fetch and build layout** GitHub Action only runs when started by hand (`workflow_dispatch`; a push does not trigger it). It re-fetches Oryx, merges into `main`, builds, and produces a firmware artifact named `<geometry>_<layout_id>` (e.g. `voyager_lJwr0`) containing a `.bin` (Voyager / Moonlander / Planck / Halfmoon) or `.hex` (ErgoDox EZ).

### 5a. Determine layout id and geometry

- **Layout id**: name of the single non-`qmk_firmware` folder at the repo root containing `keymap.c` (e.g. `lJwr0`).
- **Geometry**: read the workflow default from `.github/workflows/fetch-and-build-layout.yml` `inputs.layout_geometry.default` (currently `voyager`). If the layout id folder doesn't match the geometry's keymap path, ask the user with `AskUserQuestion`.

### 5b. Confirm the user wants to flash

Use `AskUserQuestion`:
- **Flash now** — wait for the Action, download, flash.
- **Skip** — finish here; they'll flash later.

### 5c. Verify gh is authenticated

```powershell
gh auth status
```

This clone has two remotes; `gh repo set-default Brock-Perreca/oryx-with-custom-qmk` is set so `gh` targets the fork, not upstream (upstream answers 403). If `gh auth status` errors with "not logged into any GitHub hosts", stop and tell the user to run `! gh auth login` in the prompt (the `!` prefix runs it inline so the OAuth flow lands here). After auth, retry.

### 5d. Start and watch the GitHub Actions run

Start the build, then find and watch it:

```powershell
gh workflow run fetch-and-build-layout.yml --ref main
Start-Sleep -Seconds 5
$runId = gh run list --workflow "fetch-and-build-layout.yml" --event workflow_dispatch --limit 1 --json databaseId --jq '.[0].databaseId'
if (-not $runId) { throw "No workflow run found yet — check the Actions tab." }

gh run watch $runId --exit-status
```

`gh run watch --exit-status` blocks until the run finishes and exits non-zero on failure. If it fails, surface the conclusion and stop — do not flash.

### 5e. Download the artifact

```powershell
$artifact = "<geometry>_<layout_id>"   # e.g. voyager_lJwr0
$dest = "D:\Jarvis\assets\downloads\voyager-firmware\$runId"   # not %LOCALAPPDATA%: the Claude app (MSIX) redirects it to a private copy that zapp in a real terminal cannot see
New-Item -ItemType Directory -Path $dest -Force | Out-Null
gh run download $runId --name $artifact --dir $dest
$firmware = Get-ChildItem $dest -Include *.bin,*.hex -Recurse | Select-Object -First 1
if (-not $firmware) { throw "Artifact downloaded but no .bin/.hex found in $dest" }
```

Report the resolved path to the user.

### 5f. Confirm bootloader and flash

Before invoking zapp, prompt with `AskUserQuestion`:

> "Put the keyboard into bootloader mode (small reset button on the underside of the Voyager / on the back of the Moonlander), then choose Ready."

Options: **Ready** / **Cancel**.

On **Ready**:

```powershell
zapp flash $firmware.FullName
```

zapp waits for the bootloader, flashes, and reports progress. Start it in the user's Terminal panel (`run_in_terminal`) before they press the reset button, so it is already waiting; then read its output.

### 5g. Post-flash

- Exit 0 → report success and the firmware path (it lives under `D:\Jarvis\assets\downloads\voyager-firmware\<runId>\` if the user wants to roll back).
- Non-zero → show zapp's error and offer to retry (re-enter bootloader → re-run `zapp flash $firmware.FullName`).

## Notes on tooling

- `zapp.exe` lives at `C:\Users\brock\.local\bin\zapp.exe` (on PATH).
- `gh.exe` lives at `C:\Program Files\GitHub CLI\gh.exe` (on PATH).
- **Do not** use `zapp flash <oryx-url>` or `zapp update` here — those pull firmware straight from Oryx and would discard the custom QMK code (Achordion, Repeat Key, Orbital Mouse, etc.) that this repo exists to layer on top. Only `zapp flash <local-file>` is appropriate for this workflow.

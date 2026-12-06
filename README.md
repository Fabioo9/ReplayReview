# Replay Review Plus

A modified version of [Replay Review](https://bakkesplugins.com/plugins/view/173) by **Dizz** ([kade-d/ReplayReview](https://github.com/kade-d/ReplayReview)), a BakkesMod plugin for reviewing Rocket League replays: draw play lines on the field, switch between players with the number keys, show boost amounts, crosshair.

> **Vibecoded with Claude Opus 5.5.** All the changes in this fork were written by Claude Opus 5.5 (Anthropic), with Fabioo9 testing them in game.

## What's new

- **Line color**: pick any color for the play lines (color picker in F2 > Plugins > Replay Review Plus).
- **Line width**: slider from 1 to 20.
- **6 quick colors** (yellow, red, green, blue, cyan, purple), one click each - handy for 3v3 analysis.
- **N key** in replays cycles through the 6 quick colors (rebind with `bind <key> replayreview_next_color` in the F6 console).
- Every line keeps the color and width it was drawn with.
- The crosshair (X) shows the current line color.
- Builds with the current BakkesMod SDK and Visual Studio 2022.

## Controls (in replays)

| Key | Action |
|-----|--------|
| V | Start / stop drawing a line |
| C | Clear all lines |
| N | Next quick color |
| X | Crosshair |
| B | Show boost amounts |
| 1-6 | Switch player view |
| O | Hide the overlay |

Note: since the Easy Anti-Cheat update, BakkesMod only works when Rocket League is launched **without EAC** (offline, training, replays).

## Building

1. Visual Studio 2022 with the "Desktop development with C++" workload.
2. Open `ReplayReview.sln`, select **Release / x64** and build.
3. The DLL ends up in `plugins\`.

The BakkesMod SDK is taken from your BakkesMod installation. If BakkesMod is not installed, clone [BakkesModSDK](https://github.com/bakkesmodorg/BakkesModSDK) next to this repository (`..\BakkesModSDK`). RenderingTools and ImGui are included in the repository.

## Credits and license

- Original plugin: **Dizz** - [kade-d/ReplayReview](https://github.com/kade-d/ReplayReview)
- [RenderingTools](https://github.com/CinderBlocc/RenderingTools) by **CinderBlock** (included in `ReplayReview/RenderingTools`)
- [Dear ImGui](https://github.com/ocornut/imgui), BakkesMod fork from the BakkesMod SDK (included in `ReplayReview/imgui`)
- Changes: Fabioo9 and Claude Opus 5.5, 2026-12-06

Licensed under the **GNU GPL v3**, like the original plugin (see `LICENSE`). This is a modified version of the original work.
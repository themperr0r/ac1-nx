# AC1-NX

## Development Discontinued — January 1, 2027

Active development of AC1-NX has been discontinued.

A more mature independent Nintendo Switch port of
Assassin's Creed is now available, offering better
reported performance and gameplay stability.

**Recommended alternative:**
[iqbalriz/ac1-nx](https://github.com/iqbalriz/ac1-nx)

Rather than duplicating existing efforts, I have decided
to preserve this project as a technical reference and
focus on new static recompilation projects.

The final development snapshot includes experimental
renderer improvements, additional function definitions,
diagnostic tools and function discovery research.

The final changes have not been fully validated on
Nintendo Switch hardware and should not be considered
a stable release.

The source code and research will remain available
under the project's existing license.

Thank you to everyone who supported, tested or showed
interest in this project.

This was my first static recompilation project.
The experience gained here will serve as the foundation
for future projects.

**See you in the next port!**

— themperr0r

---



## Development milestone — 2026-12-30

**Major breakthrough: the previous save-related crash has been overcome in hardware testing!**

### Progress
- Resolved the previous indirect dispatch failure at `0x82202098` in the tested prototype.
- Approximately 15–20 minutes of continuous gameplay achieved.
- Passed the previous save-related termination point.
- Runtime function registrations increased from 52,592 to 52,593.
- New experimental compiler, renderer and profiling improvements published.

### Performance observations
- 19.7 FPS during the latest measured gameplay interval.
- GPU frame time: 45.18 ms.
- Performance varies significantly depending on scene complexity.

### Remaining issues
- Character facial shading artifacts.
- Severe performance drops in complex laboratory scenes.
- Rejected draw calls and rendering errors.
- New indirect dispatch failure at `0x82A2C188`.
- Long-term stability and save integrity require further testing.

The project remains an experimental early alpha.
Published patches are development snapshots and are not yet
a fully verified reproducible hardware build.

[Full milestone report](docs/milestones/2026-12-30.md) |
[Experimental SDK patches](patches/experimental)


Experimental native recompilation of Assassin's Creed
(2007, Xbox 360) for Nintendo Switch.

Developed by themperr0r.

## Current status

Early alpha - first playable prototype.

- Native ARM64 execution
- ReXGlue SDK NX
- Native Deko3D rendering
- Working gameplay and controls
- Audio playback
- Save file creation
- Experimental shader translation and caching
- Pooled guest memory allocation

## Known issues

- Approximately 4-5 FPS in tested gameplay
- Incorrect post-processing and colors
- Unsupported texture resolve formats
- Occasional crashes
- Missing recompiled functions

## Requirements

- Nintendo Switch with homebrew support
- Legally obtained Xbox 360 game files

Original game assets are not included.

## Credits

See [Third-party notices](THIRD_PARTY_NOTICES.md) for source revisions,
license texts and unresolved attribution questions.

- ReXGlue SDK contributors
- ReXGlue SDK NX contributors
- Xbox360-NX contributors
- XenosRecomp contributors
- devkitPro and Deko3D contributors

Unofficial experimental project.
Not affiliated with Ubisoft or Nintendo.

## Development milestone — 2026-12-27

Runtime and renderer improvements:

- R8 resolve format support.
- Improved color/depth resolve selection.
- APC ownership and asynchronous completion fixes.
- Improved indirect dispatch diagnostics.
- Hardware synchronization profiling.
- Reduced progressive performance degradation in tested sessions.

Hardware baseline:

- Nintendo Switch OLED, handheld, stock clocks.
- Approximately 4-5 FPS during tested gameplay.
- Synchronization profiling identified approximately
  4.6 million critical-section spin attempts per second.
- Save/Continue crashes remain unresolved.

The project remains an experimental early alpha.
Performance and compatibility are not guaranteed.

Game data, generated game code and compiled game
binaries are excluded from the public source distribution.

## License

AC1-NX's original project contributions are licensed under
the GNU General Public License v3.0 only (GPL-3.0-only).

See [LICENSE](LICENSE) for the full license text.

Third-party components retain their respective licenses
and copyright notices. See
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

This license does not apply to proprietary game code,
game assets, or Ubisoft intellectual property.

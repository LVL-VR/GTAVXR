# Third-party components and attribution

GTAVXR uses components from the authors listed below. The complete notices and license texts accompany the relevant components or are provided in [LICENSES](LICENSES).

| Component | Use | Reference |
| --- | --- | --- |
| Zstandard | Patch compression and application | [License](LICENSES/Zstandard-LICENSE.txt) |
| Khronos OpenXR | OpenXR headers and loader | [License](LICENSES/OpenXR-LICENSE.txt) |
| ScriptHookVDotNet | Script compatibility | [Licenses and notices](LICENSES/SHVDN) |
| Menyoo, MAFINS, and contributors | Components adapted for the Trainer | [Notice](code/trainer/module/NOTICE.md) · [COPYING](code/trainer/module/COPYING.txt) · [License](code/trainer/module/LICENSE.txt) |
| pugixml, Arseny Kapoulkine | XML parsing in the Trainer | [License](code/trainer/pugixml/LICENSE.md) |
| GTA SA VR Quest and contributors | Reference for parachute gestures and descent controls | [Notice](LICENSES/GTA-SA-VR-QUEST/parachute-NOTICE.md) · [License](LICENSES/GTA-SA-VR-QUEST/parachute-LICENSE.txt) |
| CodeWalker, dexyfex, and the authors credited for each component | Reading and interpreting content in the installer | [Upstream notices](https://github.com/dexyfex/CodeWalker/blob/master/Notice.txt) |

## Community contributions

### FilteredOut (satyaloka93)

Special thanks to [FilteredOut](https://github.com/satyaloka93) for contributing code, investigating issues and documenting the exact checkpoints where players ran into trouble.

- **PSVR2 Sense and the Suite.** GTAVXR integrates the SteamVR Sense input work from [PR #53](https://github.com/LVL-VR/GTAVXR/pull/53). The Suite also adapts the process check from that PR to handle an inaccessible GTA process with no remaining threads.
- **Graphics.** [PR #59](https://github.com/LVL-VR/GTAVXR/pull/59) investigated motion through vehicle glass with DLSS. That work informed the optional windscreen setting. The [PSVR2.10 release](https://github.com/satyaloka93/GTAVXR/releases/tag/v1.0.5-psvr2.10) also provided a reference for sharpening and diagnostics.
- **Story Mode.** The [mission tracker](https://github.com/satyaloka93/GTAVXR/blob/v1.0.5-psvr2.12/docs/STORY_MODE.md) helped identify where to check heist boards in both eyes, camera zoom during missions and movement at the jewelry store display cases.
- **Weapons and vehicles.** The [PSVR2.12 findings](https://github.com/satyaloka93/GTAVXR/releases/tag/v1.0.5-psvr2.12) guided checks and local fixes for the original Railgun reload, weapon selection within a category, cloud changes, bike steering and controller vibration.

The fork and the official release have separate builds and test results. The changes informed by the fork were implemented and checked on the GTAVXR branch. The linked releases document FilteredOut’s own work.

### Brazilian Portuguese

[scarletmodder, PR #33](https://github.com/LVL-VR/GTAVXR/pull/33) contributed Brazilian Portuguese translations for the Suite, VR menu and Trainer.

The individual component notices provide additional attribution and revision details.

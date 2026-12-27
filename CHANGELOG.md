# GTAVXR changelog

## 1.1.1

Fixes for the published 1.1.0 release.

- **Missing ground, walls and objects.** Using the VR menu made the game believe its graphics memory was full, a little more with every change on the panel, until it started removing pieces of the map. Refreshing the menu no longer inflates the game's graphics memory count. When a piece and its simpler version are both missing, the next version that can be shown takes their place until one of them loads. A piece whose load fails for a moment is asked for again; before, it stayed missing for the rest of the session.
- **Updates that never finished.** The Suite can now resume interrupted updates after a profile was deleted, changed or created. You can also remove GTAVXR without finishing it first. When an update fails, the message says so instead of "Could not play".
- **Updating with imported mods.** The Suite no longer mistakes an imported archive’s inspection report for an invalid mod record. A damaged mod record still stops the update to protect its files. The Suite now checks the size and modification time of common.rpf, update.rpf and update2.rpf when deciding whether to rebuild content mods.
- **Cheat Menu.** The old menu no longer flashes while you move through the vehicles, and available vehicle photos stay on the panel. Models without a photo show **No preview**. Every page now has the design of iFruit XR, with its own drawing and icons. The old Cheat Menu color settings have been removed. You can still customize iFruit XR under **Interface → Color**.
- **Snowballs.** With **Snow On Terrain** on, closing the whole hand at the ground now picks up a snowball. Before, a closed trigger could cancel the grab. The reach is also longer.
- **Steering in cars.** Both hands turn one wheel. Turning past the stop and back to center no longer leaves a steering offset. Grabbing near the rim is easier and gives a short vibration.
- **Left-hand snowball.** The left hand now uses its own palm position to place the snowball.
- **Steering with Press once.** Your hand stays on the wheel when the headset loses the controller for a moment.
- **Mission results.** Press X on the left controller when the mission results offer a breakdown. A button already held when the panel opens needs to be released first.
- **Weapon flashlight.** A manually switched light can stay on when you lower the gun, run or reload on foot, including with a single weapon in your right hand.

## 1.1.0

**The Christmas Update** · Changes since the published 1.0.5 release.

Special thanks to [FilteredOut (satyaloka93) and scarletmodder](THIRD_PARTY_NOTICES.md#community-contributions) for their contributions.

### The VR menu and the guide

- **iFruit XR** is the new VR menu. Touch it with a fingertip, point and release the trigger, or move with a stick. Only one of them selects at a time: near the panel the pointer turns off and the fingertip takes over. It opens the vehicle map, subtitles, weapons and interface settings. The former Trainer is now **Cheat Menu**.
- Walk or steer while the menu is open, or change that under **Interface → Play with the menu open**. The panel can come with you, stay where you opened it or follow your view.
- 3D hands follow your wrists and touch the menu. **Home** shows where you are and the time of day.
- [Learn to play](docs/VR_MENU.md#learn-to-play) has short lessons you can practice from any save, and a tutorial that keeps your place. Its first row starts, pauses or continues it.
- **My shortcuts → Quick setup** pins three destinations.
- Portuguese joins English and Spanish in the Suite, the VR menu and Cheat Menu, adapted from [PR #33](https://github.com/LVL-VR/GTAVXR/pull/33).

### Driving

- Hold or toggle each hand on the wheel, handlebar or bicycle, with separate sensitivity and an optional quicker response near the center. [Driving controls](docs/VR_CONTROLS.md#driving-with-the-phone)
- Keep steering during a phone conversation or while you use its apps.
- By default, you enter a regular car or motorcycle with your weapon put away so grip can find the wheel or handlebar. The right shoulder selects a weapon and the left hand can keep steering. The left stick can accelerate while you aim. [Drive and shoot](docs/VR_CONTROLS.md#drive-and-shoot)
- Move the dashboard map with either hand and save it for one model or for the whole type.
- Road vibration, landings and engine feedback reach the hands holding the controls.
- **Sharper windscreen with DLSS** is a new option, off by default. [What it changes](docs/GRAPHICS.md#blur-through-the-windscreen)

### Weapons

- **Steady aim** filters fine hand movement without delaying a deliberate turn. Holding a pistol or a rifle with both hands steadies it further.
- In realistic reloads, a trigger you were already holding no longer fires when you finish. Release it and pull again. This covers pump, magazine, revolver, break-action, muzzle-loaded and hammer weapons.
- On foot, the controls return as soon as you choose a weapon on the wheel. You can also cycle the current category with a centered stick.
- The original Railgun can load one round with a full stroke of its charging handle.
- Laser Sight draws its line and dot in each eye and follows the hand that holds the weapon.
- Physical punches play the native fist-impact sound.
- Reduced hand and weapon jitter caused by coordinate rounding far from the center of the map.

### Movement and comfort

- Optional [movement shortcuts](docs/VR_CONTROLS.md#movement-shortcuts): automatic sprint, stealth, jump, a touch D-pad and character selection. Bicycles can have their own jump button.
- Walking toward your hand now applies to sprinting too.
- When two vibrations overlap, each one lasts its own time.
- In immersive parachute mode, the pull follows the movement of your hand.
- PSVR2 Sense input through SteamVR, from [PR #53](https://github.com/LVL-VR/GTAVXR/pull/53). It has not been tested on that headset. [PSVR2 guide](docs/PSVR2.md)

### Story and the world

- The first switch to Trevor in North Yankton happens automatically. You can turn it off. [First session](docs/FIRST_SESSION.md)
- The view keeps its reference through camera handoffs and character changes after cutscenes and scripts, and when only the controllers lose tracking.
- Race checkpoints, corona lights and similar markers now appear in the headset.
- **Snow On Terrain** works in **Cheat Menu → Weather Options**, with footprints and tire tracks. It is a white layer without depth, and it does not change grip.
- When the VR camera loses track of an interior, the game now uses the player’s room to determine what to draw. This targets missing walls and objects in places such as North Yankton.
- Fixed a crash that could happen when changing the clouds.

### HUD, subtitles and graphics

- [Subtitles](docs/VR_MENU.md#subtitles) have their own page, a preview, a dark background and a separate place in 3D cinema.
- DLSS now requests the level you choose in both eyes. In 1.0.5 it always requested Performance.
- One incomplete frame no longer turns DLSS off for the rest of the session. DLSS fallback changes both eyes together and keeps your saved choice.
- The graphics page shows the resolution per eye and why a limit or fallback applied.
- [Sharpening](docs/GRAPHICS.md#world-sharpening) offers three filters with adjustable strength, off by default.
- HUD panels support MSAA.
- The Suite can replace **NVIDIA PCSS** soft shadows with **Softest** while you play in VR. That avoids shadows that flicker or show in one eye. Your normal GTA keeps its setting.

### Starting VR

- VR startup now handles more tracking states and angled displays. See [headset compatibility](docs/COMPATIBILITY.md) for the limits of testing.
- If VR cannot start, the monitor says why, and the Suite explains what to do when you close the game: headset not found, two graphics cards, tracking, or a headset app that keeps the game waiting. [Headset help](docs/TROUBLESHOOTING.md#headset-and-controllers)
- After losing the connection to the headset, press **F10** to return to VR without restarting GTA.
- When the headset requires a different graphics card, the Suite identifies the mismatch and offers a Windows graphics preference where applicable.

### Saves, mods and the Suite

- Saving and loading work when the path to **Documents** contains accents or another alphabet.
- When OneDrive has not downloaded a save, the Suite names the file and says how to fix it.
- Steam libraries reached through a linked folder are accepted. The Suite shows and uses the real folder.
- **Set aside and continue** moves files of other programs out of the way and lets you put them back. [Files that are not GTAVXR's](docs/TROUBLESHOOTING.md#files-that-are-not-gtavxrs)
- The profile's **Mods** tab says why a mod was not used in the last session. Unsupported files can be skipped individually. Generic members alone no longer cause a compatible SHVDN3 script to be rejected.
- **Force GTA to close** is shown as closed by you, with whether something was saved.
- The Suite highlights the next relevant action. A missing custom library offers to locate it or create a new one. Profile creation explains what is missing.
- DLSS and Neural Rendering use player-supplied NVIDIA files. The Suite offers a folder picker and warns when a saved choice cannot run.
- **Clean up old ones** sends eligible session folders to the Recycle Bin. The last ten stay, along with unfinished sessions and any holding the only copy of a player file.
- Profile settings are written in one step, so an interrupted write keeps the previous file.
- Profiles with active map content or Online Maps at startup now get a [higher Dummy Object limit](docs/TROUBLESHOOTING.md#dummy-object-capacity-and-session-outcomes-in-110). The Suite distinguishes game crashes from a forced close.

### For support

- [Diagnostics](docs/TROUBLESHOOTING.md#short-recordings) records 30 seconds when you ask. [Capture both eyes](docs/TROUBLESHOOTING.md#capture-both-eyes) saves one or three stereo pairs. The Suite can show a report to review before you share it.
- The automatic performance logs are gone.

To update, open the new launcher with your existing library and choose **Update GTAVXR**. Your profiles, saves, mods and VR settings stay. [Installation](docs/INSTALLATION.md)

## 1.0.5

1.0.4 was a test candidate and was not published. Its changes are listed here with the 1.0.5 fixes.

### Added

- **3D cinema** presents supported in-engine Story cutscenes on a fixed screen in stereo. **3D cinema** is the default. A saved choice is preserved and can be changed under **VR Menu → Settings → Camera → Cutscenes**. [Cutscene camera guide](docs/VR_MENU.md#watch-cutscenes-in-3d-cinema)
- **Quick recenter** outside SteamVR. Center both sticks, click **L3 + R3** and release both. SteamVR uses the same gesture for the VR menu and retains its configurable keyboard shortcut. [Runtime shortcuts](docs/VR_CONTROLS.md#open-the-vr-menu-and-recenter)
- Each free tracked hand uses the game's closed-fist pose when you squeeze its trigger while unarmed. The physical strike and guard controls keep their existing behavior. [Physical interaction](docs/VR_CONTROLS.md#physical-interaction)

### Fixed

- Fixed a crash when adjacent interiors reused the same entrance or exit portal and one of them unloaded.
- The Suite handles **Access is denied** when Windows still lists an exited GTA process. A live process still blocks launch and maintenance.
- Preserved stick-click timing when routing single clicks, double clicks and two-stick gestures. With the default controls, double-click **R3** from the driver's seat to switch between cockpit and third person. Click once and release to take out the phone. [Driving camera and phone bindings](docs/VR_CONTROLS.md#vr-gestures)
- 3D cinema falls back to the regular VR camera if its stereo frame cannot be presented. A failed pair is discarded together, and stale depth references are released.
- Added per-eye SR/NR diagnostics around presentation changes to help identify active rendering paths and fallbacks. [Graphics troubleshooting](docs/TROUBLESHOOTING.md#mods-and-graphics)
- If the first stick is still held when you press the second after the 0.1-second window, the second click is ignored until you release it. It no longer forms the **L3 + R3** gesture or the virtual D-pad, and it does not reach the game. The first click keeps its own action. [Runtime shortcuts](docs/VR_CONTROLS.md#open-the-vr-menu-and-recenter)
- **Check files** now also checks the runtime files the game loads from the Suite library, restores them, and reports success only when every file is correct. The Suite can rebuild a missing runtime record and damaged stored copies from this launcher's verified package. It reports files that need further attention. Files held by another program are named for a retry. [Repair and recover](docs/INSTALLATION.md#repair-and-recover)
- **Update GTAVXR** finishes an earlier update to another version that stopped half way, instead of refusing it, including the old files that update still had to remove. A stored file of an old version that no longer matches its record is kept in **reports\damaged-store** and reported, not deleted. [Update and keep your data](docs/INSTALLATION.md#update-and-keep-your-data)
- The Suite shows OFXR as generating frames only when OFXR's status belongs to the running game. When the status does not say whether OFXR is generating, the Suite says so instead of reporting no generation. The status is also shown on the Play screen while the game runs. Values OFXR has not measured show as **not measured**. **Create recommended profile** changes one setting in one OFXR profile. **Undo OFXR change** restores only that setting and keeps other edits, the encoding, and line endings. [OFXR Bridge](docs/GRAPHICS.md#ofxr-bridge)
- **Remove GTAVXR completely** lists libraries and launchers separately and says which DLSS models are removed and which are kept. [Remove GTAVXR completely](docs/INSTALLATION.md#remove-gtavxr-completely)
- Extended Suite validation for in-place updates from 1.0.0, 1.0.2 and the 1.0.4 candidates, and for portable launcher replacement. [Update and keep your data](docs/INSTALLATION.md#update-and-keep-your-data)

## 1.0.3 — development changes included in 1.0.5

- Corrected a Windows executable header issue in the game image that could prevent the OFXR layer from loading.
- Kept existing HUD images when the runtime refuses to grow a panel. A panel can retry or be omitted temporarily without dropping the game projection. Session or device failures still follow the normal recovery path.
- The Suite can offer **Update GTAVXR** when a newer package replaces an earlier candidate with the same version number. It recognizes eligible earlier launchers by their exact identity.

- Update names an occupied file and tells you when to retry. Check files distinguishes a blocked repair from files without a verified replacement.
- Choosing the recommended OFXR profile again makes Undo available after an editor changes the spelling of the off value.
- A crash can leave a size-limited local minidump and its exception signature in the session logs.

## 1.0.2

- Added SteamVR support through OpenXR. Quest 3 via Steam Link verified in Story Mode. Fixed world presentation and duplicate SteamVR startup waits.
- Restored subtitles and objective text in VR and added movable subtitles with a placement guide. HUD changes keep notifications and wanted stars visible in more cases.
- Select the exact Story save before launching a profile. Start a new story or import saves into the existing profile.
- Migrate 1.0.0 profiles in place, choose where the Suite stores its data, and remove GTAVXR completely from managed locations.
- Expanded remapping for special ability, cover, stealth, phone, vehicle camera, aircraft fire and aircraft weapon selection. Added a choice of grip or trigger for weapon support and reload interaction with the free hand.
- Improved graphics and content compatibility checks, disk-space messages, and interrupted-session recovery.

## 1.0

First public release of GTAVXR by LVL.

- Install, configure, and launch GTAVXR from the Suite.
- Explore the open world and play Story Mode missions in VR with OpenXR, head tracking, and motion controllers.
- Manage saves by profile, copy your GTA V Legacy progress, or start a new story.
- Use the integrated Trainer and Script Host for compatible mods.
- Import content packs and choose graphics options by profile.
- Browse code and tests for individual components.

[Compatibility](docs/COMPATIBILITY.md) · [Known issues](docs/KNOWN_ISSUES.md)

# PSVR2 Sense with SteamVR

GTAVXR 1.1.0 integrates the Sense input portion of [PR #53](https://github.com/LVL-VR/GTAVXR/pull/53). The integration is conditional on SteamVR and its detected PlayStation VR2 system. It does not enable eye tracking, foveation, Cheeky or OpenXR layer isolation. It has not been tested on a PSVR2 headset.

SteamVR presents these controllers through its Touch-compatible action profile. Square/Triangle map to X/Y, Cross/Circle to A/B. The System button remains owned by SteamVR. Quest and Index retain their normal mappings.

- Open the VR menu with centered **L3 + R3**, then release both. The configurable keyboard alternative is **F9** by default.
- If SteamVR does not expose both click bindings, bind Triangle touch to the left **secondary_touch** or **dpad_shift** action and touch it before pressing R3. That produces the centered menu chord. Bare R3 retains its phone and double-click driving-camera actions.
- With the touch modifier active, tilt the right stick beyond the activation threshold to use the virtual D-pad. The chord stays in D-pad mode until the modifier is released; returning the stick to center does not turn it into a menu press.
- A bound Create/Menu action is translated to the SteamVR menu chord. Optional touch bindings that SteamVR rejects fall back to the ordinary bindings instead of preventing headset initialization.

Use SteamVR controller bindings to inspect and assign these actions if your controller layout differs. Do not bind the runtime System action as a game action. Lost focus or an unavailable hand clears the synthetic gesture latches; hand poses still require actual tracking.

When reporting input problems, include the selected bindings, controller/system name and the Suite session logs. Rendering acceptance and controller acceptance are separate; a green runtime alone does not prove either.

# GRIDLOCK '02 + Riyadh

New York City, fall 2002. Skate through Hell’s Kitchen, take a cab through Midtown, cross the bridge into New Jersey, or head east over the causeways to the Al-Tahlia drift district. There are twelve jobs to play through and a whole city to explore between them.

**[Play it in your browser](https://sal7two.github.io/gridlock-Wasm/)**, on a computer or a phone.

<p align="center">
  <a href="hells-kitchen.jpg"><img src="hells-kitchen.jpg" width="49%" alt="Skating toward a block party in Hell’s Kitchen"></a>
  <a href="midtown.jpg"><img src="midtown.jpg" width="49%" alt="Driving a yellow cab through Midtown at dusk"></a>
  <a href="al-tahlia.jpg"><img src="al-tahlia.jpg" width="49%" alt="A palm-lined roundabout in Al-Tahlia at dusk"></a>
  <a href="drivers-seat.jpg"><img src="drivers-seat.jpg" width="49%" alt="Driving through Al-Tahlia from behind the wheel of the Ittifaq V6"></a>
</p>

The original game is from Bijan Bowen’s Claude Opus 5.6 test: [OminousIndustries/gridlock-02](https://github.com/OminousIndustries/gridlock-02). This fork runs it in the browser, on desktop and phones, and adds to the city. The whole game still lives in one file, [`src/gridlock.cpp`](src/gridlock.cpp), which generates the streets, vehicles, people, sound effects and music at startup.

## Zero libraries, zero assets

- **No third-party libraries.** No game engine, physics library, model loader or web framework: just the C++ standard library and what the platform provides (WebGL2 and Web Audio in the browser, Apple’s own frameworks on macOS). Emscripten compiles it for the web.
- **No asset files.** There are no models, textures, sounds, music or fonts to download. The code builds all of the geometry, materials, animation, sound effects and music when the game starts, and draws its lettering with fonts already on your device.
- The only image files here are the two app icons and the screenshots on this page.

The game is one C++ file of about 78,000 lines. The browser version adds a small header, [`src/wasm_compat.h`](src/wasm_compat.h), and a plain HTML page for the touch controls.

## What this fork adds

- **Browser version:** WebAssembly and WebGL2, with touch controls. It installs as an app and works offline.
- **Al-Tahlia, a Riyadh-inspired drift district** across the East River: the Riyadh Driftway, Al-Tahlia Blvd, palm-lined roundabouts, café terraces, small parks, the Al-Mamlaka sky-bridge tower and the Hajwala Arena.
- **The Ittifaq V6**, a front-drive family saloon built for hajwala: brake hard with the wheel turned to spin it, or use the handbrake to swing it from side to side.
- **A view from the driver’s seat** in the Ittifaq V6 and the Vesper GT (press C until it comes up).
- **Drift scoring**, nitro, Saher speed cameras and golden supply crates.
- **Eight weapons:** fists, bat, pistol, SMG, shotgun, RPG, pulse cannon and bouncing grenades.
- **Daily contracts**, fast travel, call a ride, slow motion, and time-of-day and weather presets.
- **Rendering:** image-based lighting, cascaded shadows, ambient occlusion, bloom and motion blur.

## Play it

Play the [live version](https://sal7two.github.io/gridlock-Wasm/), or run your own. A compiled copy is in `web/`, so you only need Python 3:

```sh
python3 web/serve.py
```

Then open <http://127.0.0.1:8080/>. Any static web host works too: upload the `web/` folder.

## Build it

For the browser, install [Emscripten](https://emscripten.org/) and run

```sh
./build.sh wasm
```

For macOS, install Apple’s Command Line Tools (`xcode-select --install`) and run

```sh
./build.sh macos
./gridlock
```

## Controls

Press **G** to grab your skateboard, **W** to push and **Space** to ollie. Land a trick or wreck a car, then hit **Z** to watch the replay.

| Key | Action |
| --- | --- |
| WASD or arrow keys | Move or steer |
| Mouse | Look around |
| F | Get in or out of a vehicle |
| G | Get on or off the skateboard |
| Space | Jump, ollie, hop or use the handbrake |
| Shift | Sprint, manual, wheelie or nitro |
| E | Talk, buy something or answer the phone |
| 1 to 8 | Choose a weapon |
| T | Slow motion |
| M | Open the city map |
| Z | Replay the last trick, stunt or crash |
| Tab | Show all controls |
| Esc | Pause |

In the browser, progress is saved on your own device. On macOS, it is saved in `~/Library/Application Support/GRIDLOCK 02/save.txt`.

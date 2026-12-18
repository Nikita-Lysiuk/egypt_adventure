# Egypt Adventure — web build (`genesis-web`)

The original v1 game (branch `genesis`), compiled to WebAssembly and played in an [xterm.js](https://xtermjs.org) terminal.
Gameplay is untouched on purpose: this is "my first game", rough as it was. Only what a browser needs was changed.

## Build and run

Requires Emscripten (`brew install emscripten`) and Python ≥ 3.10.

```bash
./web/build.sh                          # outputs web/dist/egypt_adventure.{js,wasm,data}
python3 -m http.server -d web 8000      # then open http://localhost:8000
```

## How it works

- `src/platform/Terminal.{hpp,cpp}` — clear screen, read key, read line, sleep. Native builds keep the original
  behavior (`system("clear")`, termios / `_getch`, `getline`, `sleep`); the web build talks to JavaScript.
- **ASYNCIFY** lets the original blocking loop wait for a key: wasm pauses and resumes when xterm.js delivers one.
- `web/terminal-host.js` — `EgyptAdventure.mount(element, { scriptUrl })`: creates the terminal, routes
  stdout/stderr into it (stderr in red), queues keys, and restarts the game after "Press any key to play again".
- `assets/configs` is preloaded into the virtual file system, so `../assets/configs/config.json` resolves from `/`.
- Multi-byte escape sequences (arrow keys) are ignored; in v1 their leading ESC would quit the game.

## Embedding elsewhere

Copy `web/terminal-host.js` and `web/dist/`, load xterm.js, then:

```js
EgyptAdventure.mount(document.getElementById("screen"), { scriptUrl: "dist/egypt_adventure.js", cols: 140, rows: 48 });
```

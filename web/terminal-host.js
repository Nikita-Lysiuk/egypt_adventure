// Hosts the Emscripten build of Egypt Adventure (genesis) inside an xterm.js terminal.
// Usage: EgyptAdventure.mount(element, { scriptUrl: "dist/egypt_adventure.js" })
// Requires xterm.js (global `Terminal`) to be loaded first.
(function () {
	"use strict";

	function loadScript(url) {
		return new Promise(function (resolve, reject) {
			if (typeof window.createEgyptAdventure === "function") return resolve();
			var s = document.createElement("script");
			s.src = url;
			s.onload = function () { resolve(); };
			s.onerror = function () { reject(new Error("Failed to load " + url)); };
			document.head.appendChild(s);
		});
	}

	function mount(element, options) {
		options = options || {};
		var scriptUrl = options.scriptUrl || "dist/egypt_adventure.js";

		var term = new Terminal({
			cols: options.cols || 140,
			rows: options.rows || 48,
			convertEol: true,
			cursorBlink: true,
			fontFamily: options.fontFamily || "Menlo, Consolas, 'DejaVu Sans Mono', monospace",
			fontSize: options.fontSize || 14,
			theme: { background: "#000000" },
		});
		term.open(element);
		term.focus();

		// Keys typed in the terminal, waiting to be read by the game.
		var queue = [];
		var waiter = null;

		term.onData(function (data) {
			// Multi-byte escape sequences (arrows, F-keys) are ignored: in v1 their leading ESC
			// would quit the game, which in a browser happens far too easily.
			if (data.length > 1 && data.charCodeAt(0) === 27) return;
			for (var i = 0; i < data.length; i++) {
				var code = data.charCodeAt(i);
				if (waiter) { var w = waiter; waiter = null; w(code); }
				else queue.push(code);
			}
		});

		function readKey() {
			if (queue.length) return Promise.resolve(queue.shift());
			return new Promise(function (resolve) { waiter = resolve; });
		}

		function makeOutput(color) {
			var decoder = new TextDecoder("utf-8");
			var bytes = [];
			var scheduled = false;
			function flush() {
				scheduled = false;
				if (!bytes.length) return;
				var text = decoder.decode(new Uint8Array(bytes), { stream: true });
				bytes = [];
				term.write(color ? color + text + "\x1b[0m" : text);
			}
			return function (byte) {
				if (byte === null) return flush();
				bytes.push(byte & 0xff);
				if (!scheduled) { scheduled = true; Promise.resolve().then(flush); }
			};
		}

		function start() {
			queue.length = 0;
			term.reset();
			return window.createEgyptAdventure({
				// .wasm and .data live next to the script, not next to the page.
				locateFile: function (path) { return new URL(path, new URL(scriptUrl, document.baseURI)).href; },
				// Surface loading/runtime failures in the terminal instead of a silent black screen.
				printErr: function (text) { term.write("\x1b[31m" + text + "\x1b[0m\r\n"); },
				onAbort: function (what) { term.write("\r\n\x1b[31mAborted: " + what + "\x1b[0m\r\n"); },
				egyptTerminal: {
					readKey: readKey,
					echo: function (code) {
						if (code === 8) term.write("\b \b");
						else if (code === 10) term.write("\r\n");
						else term.write(String.fromCharCode(code));
					},
					finished: function () { setTimeout(start, 50); },
				},
				preRun: [function (mod) {
					mod.FS.init(null, makeOutput(null), makeOutput("\x1b[31m"));
				}],
			});
		}

		return loadScript(scriptUrl).then(start).then(function () { return term; });
	}

	window.EgyptAdventure = { mount: mount };
})();

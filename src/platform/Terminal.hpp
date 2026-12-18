#pragma once

#include <string>

// Thin terminal layer so the original game can run both in a real console
// and in the browser (Emscripten + xterm.js).
// Native builds keep the original v1 behavior exactly.
namespace terminal {

	// Clear the screen and move the cursor to the top-left corner.
	void clearScreen();

	// Read one key without echo (raw mode).
	char readKey();

	// Read a line of text (with echo), without the trailing newline.
	std::string readLine();

	// Read an integer from a line; 0 if it is not a number (like std::cin >> int).
	int readInt();

	// Pause for the given number of seconds.
	void sleepSeconds(unsigned int seconds);

	// Called after the game loop ends. On the web: wait for a key and restart.
	void onGameFinished();

}

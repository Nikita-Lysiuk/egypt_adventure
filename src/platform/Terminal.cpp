#include "platform/Terminal.hpp"

#include <cstdlib>
#include <iostream>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#elif defined(_WIN32)
#include <conio.h>
#include <windows.h>
#else
#include <cstdio>
#include <termios.h>
#include <unistd.h>
#endif

#ifdef __EMSCRIPTEN__

// Implemented by the host page (web/terminal-host.js), passed in as Module.egyptTerminal.
EM_ASYNC_JS(int, js_read_key, (), {
	return await Module.egyptTerminal.readKey();
});

EM_JS(void, js_echo, (int code), {
	Module.egyptTerminal.echo(code);
});

EM_JS(void, js_finished, (), {
	Module.egyptTerminal.finished();
});

#endif

namespace terminal {

void clearScreen()
{
#ifdef __EMSCRIPTEN__
	std::cout << "\033[2J\033[H" << std::flush;
#elif defined(_WIN32)
	system("cls");
#else
	system("clear");
#endif
}

char readKey()
{
#ifdef __EMSCRIPTEN__
	std::cout << std::flush;
	return static_cast<char>(js_read_key());
#elif defined(_WIN32)
	return static_cast<char>(_getch());
#else
	struct termios oldt{}, newt{};
	tcgetattr(STDIN_FILENO, &oldt);
	newt = oldt;
	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
	const char input = static_cast<char>(getchar());
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
	return input;
#endif
}

std::string readLine()
{
#ifdef __EMSCRIPTEN__
	std::cout << std::flush;
	std::string line;
	while (true) {
		const int code = js_read_key();
		if (code == '\r' || code == '\n') {
			js_echo('\n');
			return line;
		}
		if (code == 127 || code == 8) {
			if (!line.empty()) {
				line.pop_back();
				js_echo(8);
			}
			continue;
		}
		if (code >= 32 && code < 127) {
			line.push_back(static_cast<char>(code));
			js_echo(code);
		}
	}
#else
	std::string line;
	getline(std::cin, line);
	return line;
#endif
}

int readInt()
{
#ifdef __EMSCRIPTEN__
	const std::string line = readLine();
	char* end = nullptr;
	const long value = std::strtol(line.c_str(), &end, 10);
	return end == line.c_str() ? 0 : static_cast<int>(value);
#else
	int value = 0;
	std::cin >> value;
	return value;
#endif
}

void sleepSeconds(unsigned int seconds)
{
#ifdef __EMSCRIPTEN__
	std::cout << std::flush;
	emscripten_sleep(seconds * 1000);
#elif defined(_WIN32)
	Sleep(seconds * 1000);
#else
	sleep(seconds);
#endif
}

void onGameFinished()
{
#ifdef __EMSCRIPTEN__
	std::cout << std::endl << "Press any key to play again..." << std::endl;
	js_read_key();
	js_finished();
#endif
}

}

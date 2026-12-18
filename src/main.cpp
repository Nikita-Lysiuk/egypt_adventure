

#include "game/Game.hpp"
#include "platform/Terminal.hpp"

int main() {

    Game game;
    game.run();
    terminal::onGameFinished();

    return 0;
}

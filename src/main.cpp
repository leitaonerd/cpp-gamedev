#include "Game.h"
#include "TitleState.h"

int main(int argc, char* argv[]) {
    Game game("Rafael Medeiros de Alencar - 241020760", 1200, 900);
    game.Push(new TitleState());
    game.Run();

    return 0;
}

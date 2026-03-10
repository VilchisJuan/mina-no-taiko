#include "core/game_loop.h"
#include "ui/menu_state.h"
#include "game/gameplay_state.h"
#include <memory>

int main(int /*argc*/, char* /*argv*/[]) {
    mnt::GameLoop game;

    if (!game.init("Mina no Taiko", 1280, 720)) {
        return 1;
    }

    auto menu = std::make_unique<mnt::MenuState>();
    game.state_machine().register_state(mnt::StateId::Menu, std::move(menu));

    auto gameplay = std::make_unique<mnt::GameplayState>();
    game.state_machine().register_state(mnt::StateId::Gameplay, std::move(gameplay));

    game.state_machine().transition_to(mnt::StateId::Menu);

    game.run();
    game.shutdown();

    return 0;
}

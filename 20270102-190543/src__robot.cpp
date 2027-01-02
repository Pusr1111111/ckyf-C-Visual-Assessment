#include "robot.h"

namespace abyss {

void Cleric::OnTurn(BattleContext& ctx) {
    Unit* worst = nullptr;
    int worst_lost = 0;
    
    for (Unit* u : ctx.AliveOf(true)) {
        const int lost = u->MaxHp() - u->Hp();
        if (lost > worst_lost){
            worst_lost = lost;
            worst = u;
        }
    }
    
    if (worst != nullptr) {
        worst->Heal(15);
    }           
}
}  // namespace abyss

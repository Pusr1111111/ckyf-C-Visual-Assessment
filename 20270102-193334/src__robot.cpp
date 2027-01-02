#include "robot.h"
#include "army_manager.h"

namespace abyss {

void Cleric::OnTurn(BattleContext& ctx) {
    //净化
    if(auto* am = dynamic_cast<ArmyManager*>(&ctx)) {
    //为什么可以 dynamic_cast<ArmyManager*>(&ctx)：ctx 的静态类型是 BattleContext&，但实际对象就是 ArmyManager（battle.cpp 传的 am）。BattleContext 有多态（虚函数），所以能 dynamic_cast 成功
        for(Unit* u : ctx.AliveOf(true)) {
            if (am->IsPetrified(u->Id())) {
                ctx.Petrify(u->Id(),0);
                return ;
            }
        }
    }
        
    Unit* worst = nullptr;
    int worst_lost = 0;
    
    for (Unit* u : ctx.AliveOf(true)) {
        if(u == this) continue;
        if(!u->Alive()) continue;
        //真是好扑朔迷离的题目条件，居然好几条都是从日志里倒推出来的吗
        //艾琳不治疗自己？
        const int lost = u->MaxHp() - u->Hp();
        if (lost > worst_lost){
            worst_lost = lost;
            worst = u;
        }
    }
    
    if (worst != nullptr) {
        worst->Heal(15);
    }           
}//onturn结束
}  // namespace abyss

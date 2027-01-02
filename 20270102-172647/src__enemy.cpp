#include "enemy.h"

namespace abyss {

void Mage::OnRoundEnd(BattleContext& ctx,int round) {
    if(!Alive()) return;
    
    //治疗
    std::vector<Unit*> targets = ctx.AliveOf(true);
    //我服了呀，这个扎啤法师给我方回什么血啊。。。。。。。。
    //避免重复调用：AliveOf 会遍历整支队伍、新建 vector。如果你要多次用到“这份存活列表”，存一次比每次重新调便宜
    Unit* lowest = nullptr;
    for(Unit* u :targets) {
        if(u == this) continue;
        //法师不给自己回血
        if(!lowest || u->Hp() < lowest->Hp()) lowest = u;
    }
    if(lowest) lowest->Heal(14) ;
    
    
    //召唤
    if(round%3 == 0) {
        if(static_cast<int>(ctx.AliveOf(false).size()) < 5) {
        //static_cast 是 C++ 的显式类型转换 把 size() 的结果（类型是 size_t）转成 int
            ++summon_count_;
            ctx.SpawnEnemy("skel" + std::to_string(summon_count_),"召唤骷髅",35,11);
        }
    }    
}




}  // namespace abyss

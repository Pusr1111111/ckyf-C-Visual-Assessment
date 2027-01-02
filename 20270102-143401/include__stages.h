// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include "army_manager.h"
#include "enemy.h"
#include "robot.h"


namespace abyss {

void BuildStage1(ArmyManager& am) {
    auto w = std::make_shared<Warrior>("warrior","卡尔文",150,24,2);
    w->Announce();
    am.AddHero(w);
    
    auto s = std::make_shared<Shield>("shield","布莱恩",180,11,4);
    s->Announce();
    am.AddHero(s);
    
    auto c = std::make_shared<Cleric>("cleric","艾琳",130,4,0);
    c->Announce();
    am.AddHero(c);
    
    auto g1 = std::make_shared<Goblin>("gob1","哥布林",55,16,0,0);
    g1->Announce();
    am.AddEnemy(g1);
    
    auto g2 = std::make_shared<Goblin>("gob2","哥布林",55,16,0,0);
    g1->Announce();
    am.AddEnemy(g2);
    
    auto a1 = std::make_shared<SkeletonArcher>("a1","骷髅弓箭手",40,12,0,0);
    a1->Announce();
    am.AddEnemy(a1);
    
    auto a2 = std::make_shared<SkeletonArcher>("a2","骷髅弓箭手",40,12,0,0);
    a1->Announce();
    am.AddEnemy(a2);
    
    auto a3 = std::make_shared<SkeletonArcher>("a3","骷髅弓箭手",40,12,0,0);
    a1->Announce();
    am.AddEnemy(a3);
}    

}  // namespace abyss

#endif  // STAGES_H_

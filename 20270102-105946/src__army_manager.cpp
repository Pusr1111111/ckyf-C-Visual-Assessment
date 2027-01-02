#include "army_manager.h"

namespace abyss {

void ArmyManager::AddHero(std::shared_ptr<Unit> unit) {
    heroes_.push_back(std::move(unit));
}

void ArmyManager::AddEnemy(std::shared_ptr<Unit> unit) {
    enemies_.push_back(std::move(unit));
}

void ArmyManager::SpawnEnemy(const std::string& id,const std::string& name,
                             int hp,int atk) {
     auto unit = std::make_shared<Enemy>(id,name,hp,atk,0,0);  
     unit-> Announce();
     enemies_.push_back(std::move(unit));
}
//管理器自己 make_shared<Enemy>(id, name, hp, atk, 0, 0) 造一个通用的 Enemy（护甲 0、抗性 0），加进敌方。
//适合没有特殊行为的简单召唤物（给个数值就行）。

void ArmyManager::SpawnEnemyUnit(std::shared_ptr<Unit> unit) {
    unit->Announce();
    enemies_.push_back(std::move(unit));
}    
//第 3 关的「龙灵」就是特殊敌人——它有专属行为（每回合对全体施加「灵魂侵蚀」-20），得有自己的类（重写 OnTurn）。这种“有特殊行为、构造好再放进来”的召唤物，就正好走 SpawnEnemyUnit  
//为什么能转：shared_ptr<Derived> 可以隐式转成 shared_ptr<Base>（只要 Derived 继承 Base），和 Derived* → Base* 一样的道理。这里 Unit 是最源头，所以 shared_ptr<DragonSoul> → shared_ptr<Unit> 一步到位。  

std::vector<Unit*> ArmyManager::AliveOf(bool hero_side) {
    std::vector<Unit*> result;
    auto& team = hero_side ? heroes_ : enemies_;
//auto& team 绑到“选中的那个 vector”（不拷贝）    
    for (auto& p: team) {
        if(p && p->Alive()) result.push_back(p.get());
    }
    return result;
}

void ArmyManager::Petrify(const std::string& unit_id,int turns)        

                                       

}  // namespace abyss

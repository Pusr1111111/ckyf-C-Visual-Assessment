#include "army_manager.h"
#include "enemy.h"
//SpawnEnemy 里用的 Enemy 需要 #include "enemy.h"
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
    if (!unit) return;
    //防止传入空指针导致报错。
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

void ArmyManager::Petrify(const std::string& unit_id,int turns) {
    petrify_[unit_id] = turns;       
}

bool ArmyManager::IsPetrified(const std::string& id) const {
    auto it = petrify_.find(id);
//这个地方find（id）返回的是迭代器
//  map 内部是红黑树，元素不连续存放，没法用一个 T* 裸指针“走”下来；
//迭代器是个类对象，它内部封装了树节点的位置，对外仍然伪装成“指针”（你用 ->、++ 就行）。实现方式你不需要关心，当“指向容器某元素的位置”用就是。  

    return it != petrify_.end() && it->second > 0;
//这个地方的second对应的是键值对里面第二个，其实也就是turns
//左边是“对象本身”（或对象的引用）用 .；左边是“指针 / 智能指针 / 迭代器”用 ->。
}

void ArmyManager::TickPetrify() {
    for (auto it = petrify_.begin(); it != petrify_.end();) {
        if(it->second > 0) --it->second;
        if(it->second <= 0 ) it = petrify_.erase(it);
        else ++it;
     }   
 //删掉元素时，erase 已经返回了下一个迭代器（it = erase(it)），所以不能再 ++it（会跳过下一个元素，甚至无效操作）。没删的时候才需要自己 ++it 前进。                                      
//因为这里要边遍历边删元素（石化到 0 要从 map 里删掉）。
//范围 for 的底层迭代器不暴露给你，你没法在删掉后“正确地跳到下一个”。
//而且 erase(it) 之后，it 就失效了（指向被删的节点，不能再用）。
//所以必须显式拿迭代器，用 it = erase(it)：erase 会返回下一个有效迭代器，用它继续；没删的才 ++it。
}

void ArmyManager::Clear() {
    heroes_.clear();
    enemies_.clear();
    petrify_.clear();
 }   
//清空两队和石化表（换关时用）。vector::clear() 会把元素（shared_ptr）都销毁 → 它们拥有的单位也随之 delete。




}  // namespace abyss

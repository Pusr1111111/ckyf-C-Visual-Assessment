// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>
#include <map>
//要给“单位 id → 石化回合数”建一个表，用 std::map

#include "unit.h"

//这个文件用于装载两方单位并且提供各种操作
//因为 Unit::OnTurn 的参数就是 BattleContext&，所以ArmyManager 要继承 BattleContext


//在你这关里，ArmyManager 的职责就是：
//保管我方队伍（heroes_）和敌方队伍（enemies_）——都在它内部的两个 vector 里；
//提供操作：加人（Add）、查存活（AliveOf）、召唤（SpawnEnemy）、石化（Petrify）、清空（Clear）…


namespace abyss {

class ArmyManager : public BattleContext {
    public:
     void AddHero(std::shared_ptr<Unit> unit);
     void AddEnemy(std::shared_ptr<Unit> unit);
//这里用 shared_ptr 的原因：unit.h 里 SpawnEnemyUnit(std::shared_ptr<Unit>) 要求的就是 shared_ptr     
//统一好管理：管理器持有这批单位，个别地方可能还要临时共享同一个单位（比如把一个单位传给 SpawnEnemyUnit），shared_ptr 拷贝很安全。     
//为了 stages.cpp 创建好英雄/敌人后塞进管理器而加的。

     void SpawnEnemy(const std::string&id,const std::string& name,int hp,int atk) override;
 //SpawnEnemy 自己不会保存 id、name（它只是拿来转手给 Enemy），所以它不需要自己的一份。那就别拷贝，用只读引用 const std::string&    
     void SpawnEnemyUnit(std::shared_ptr<Unit> unit) override;
     std::vector<Unit*> AliveOf (bool hero_side) override;
     void Petrify(const std::string& unit_id,int turns) override;
     
     std::vector<std::shared_ptr<Unit>>& Heroes() { return heroes_;}
     std::vector<std::shared_ptr<Unit>>& Enemies() { return enemies_;}
//这个函数返回的不是“一个 vector 的副本”，而是“管理器内部那个 vector 本身（的引用）”。
//std::vector<...>&  Heroes()   // ← 返回类型带 &，返回引用
//std::vector<...>   Heroes()   // ← 不带 &，返回值（拷贝一份）   

     bool IsPetrified(const std::string& id) const;
     void TickPetrify();
     void Clear();  
//TickPetrify()：每回合结束调一次，让剩余石化回合 -1。
//Clear()：清空两队 + 石化表（换关时用）     
    private:
     std::vector<std::shared_ptr<Unit>> heroes_;
     std::vector<std::shared_ptr<Unit>> enemies_;
     std::map<std::string,int> petrify_;
};     
}  // namespace abyss

#endif  // ARMY_MANAGER_H_

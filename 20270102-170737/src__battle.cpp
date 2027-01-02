#include "battle.h"
//我们要实现 RunAllStages，它的声明在这

#include "army_manager.h"
//用 ArmyManager（战场、队伍、AliveOf 等）

#include "report.h"
//用 StageMark / Attack / Die 打印事件

#include "robot.h"
//对应cleric

#include "enemy.h"


namespace abyss {

void BuildStage1(ArmyManager& am);
void BuildStage2(ArmyManager& am);
//RunAllStages 里要调用“搭第 1 关阵容”的函数；
//这个函数的实现写在 stages.cpp，battle.cpp 这边只需要声明它（让编译器知道有这个东西）；
//声明放在 namespace abyss 里，和 stages.cpp 里的定义同属一个命名空间，链接时就能对上。
//以后第 2、3 关再加 BuildStage2、BuildStage3 的声明。

namespace{
    Unit* FirstAlive(const std::vector<std::shared_ptr<Unit>>& team) {
        for(auto& sp : team) {
            if(sp && sp->Alive()) return sp.get();
        }
        return nullptr;
    }
    
    Unit* ChooseEnemyTarget(ArmyManager& am){
        for(auto& sp : am.Heroes()) {
            if(sp && sp->Alive() && sp->Id() == "shield") return sp.get();
        }
        return FirstAlive(am.Heroes());    
    } 
// 一次攻击：算伤害 → 打印 ATTACK → 若目标死了打印 DIE
    void DoAttack(Unit* attacker,Unit* target) {
        if(!attacker || !target) return;
        //防止指针无效
        const int dmg = target->TakeDamage(attacker->Power());
        Attack(attacker->Id(),target->Id(),dmg);
        if(!target->Alive()) Die(target->Id());
    }
    
    bool RunStage(ArmyManager& am) {
            //我方攻击
            for(int round = 0; round < 10000; ++round){
                for(auto& sp: am.Heroes()) {
                    Unit* u = sp.get();
                    if(!u || !u->Alive()) continue;
                    if(am.IsPetrified(u->Id())) continue;
                                                                  
                    u->OnTurn(am);
                    //艾琳治疗，其余无操作，艾琳不攻击。
                    if (dynamic_cast<Cleric*>(u) == nullptr) DoAttack(u,FirstAlive(am.Enemies()));
//dynamic_cast<Cleric*>(u) 的意思是：“u 指向的对象实际是不是 Cleric？是 → 返回一个 Cleric*；不是 → 返回 nullptr。”
                    //删掉原有提前判断语句防止轮中提前结束没有打印艾琳的治疗
                 }
         
                 //敌方攻击
                 for(auto& sp: am.Enemies()) {
                     Unit* e = sp.get();
                     if(!e || !e->Alive()) continue;
             
                     e->OnTurn(am);
                     DoAttack(e,ChooseEnemyTarget(am));
                  }    
                  
                  //第二关中敌方回合末行动    
                  std::vector<Enemy*> enders;
                  //第二个循环遍历的是另一个独立的小 vector enders，不是 am.Enemies() 本身；SpawnEnemy 往 am.Enemies() 加东西影响不到 enders 的遍历。
                  for(auto& sp : am.Enemies()) {
                      if(auto* e =dynamic_cast<Enemy*>(sp.get())) {
                      //dynamic_cast<Enemy*>(sp.get())：把 Unit* 转成 Enemy*（运行时检查），成功返回 Enemy*，失败返回 nullptr。
                      //auto* e = ...：在 if 的条件里定义变量 e，类型由 auto* 推出 Enemy*。
                          if (e->Alive()) enders.push_back(e);
                      }
                  }   
                  for (Enemy* e :enders) e->OnRoundEnd(am,round+1);
                  
                       
          
                  am.TickPetrify();
                  if(FirstAlive(am.Heroes()) == nullptr) return false; 
                  if(FirstAlive(am.Enemies()) == nullptr) return true;  
                  // 在回合循环里，回合末检查          
           }
           // ↓ 不在循环里：只有 for 跑完（1000 回合）还没 return，才执行这行
           return FirstAlive(am.Enemies()) == nullptr;         
           // 敌人全灭吗？→ 返回 bool
    }
}//namespace匿名空间

void RunAllStages(){
    ArmyManager am;
    
    StageMark(1,"腐化前哨");
    BuildStage1(am);
    if (!RunStage(am)) {
        std::cout << "LOSE\n";
        return;
    }
    am.Clear();
    
    StageMark(2,"深渊召唤");
    BuildStage2(am);
    if(!RunStage(am)) {
        std::cout << "LOSE\n";
        return;
    }
            
}    


}  // namespace abyss

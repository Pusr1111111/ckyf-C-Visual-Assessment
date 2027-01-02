// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

class Enemy : public Unit {
    public:
     Enemy(std::string id,std::string name,int hp,int atk,int armor,int resist)
         : Unit(std::move(id),std::move(name),hp,atk),armor_(armor),resist_(resist){}

     bool IsHero() const override { return false; }    
     
     int TakeDamage(int damage) override {
         if (resist_ > 0) 
             damage = (damage * (100 - resist_) + 50) / 100;
          //+50 是“四舍五入”的技巧：加半个 100 再整除。
          damage = std::max(0, damage - armor_);
          return Unit::TakeDamage(damage);   
     }   
     
     virtual void OnRoundEnd(BattleContext& ctx,int round) {
         (void)ctx;
         (void)round;
         //默认空实现；(void) 只是“这两个参数我不用，别警告”。
     }   
     //这个函数用于给法师类重写，用于每回合结束治疗和召唤      
    
    protected:
     int armor_;
     int resist_;         
};

class Goblin : public Enemy {
    public:
     Goblin(std::string id,std::string name,int hp,int atk,int armor,int resist)
         : Enemy(std::move(id),std::move(name),hp,atk,armor,resist){}
};    

class  SkeletonArcher : public Enemy {
    public:
     SkeletonArcher(std::string id,std::string name,int hp,int atk,int armor,int resist)
         :Enemy(std::move(id),std::move(name),hp,atk,armor,resist){}
 };   

class Mage : public Enemy {
    public:
     Mage(std::string id,std::string name,int hp,int atk,int armor,int resist)
         : Enemy(std::move(id),std::move(name),hp,atk,armor,resist){}
     
     void OnRoundEnd(BattleContext& ctx,int round) override;
     
    private:
     int summon_count_ = 0;
    // 已经召唤过几只（用来给骷髅起 id）     
};

class BoneGuard : public Enemy{
    public:
     BoneGuard(std::string id,std::string name,int hp,int atk,int armor,int resist)
         : Enemy(std::move(id),std::move(name),hp,atk,armor,resist){}
};                  

}  // namespace abyss

#endif  // ENEMY_H_

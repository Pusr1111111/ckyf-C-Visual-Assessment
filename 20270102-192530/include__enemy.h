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
             damage = damage * (100 - resist_) / 100;
          //并非四舍五入，而是向下取整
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

class Dragon : public Enemy {
    public: 
     Dragon(std::string id,std::string name,int hp,int atk,int armor,int resist)
         : Enemy(std::move(id),std::move(name),hp,atk,armor,resist){
             form_ = 0;//初始形态：冰霜
             resist_ = 50;
     }
      
     int Power() const override { 
          if(form_ == 0) return atk_ * 7/10;
          if(form_ == 1) return atk_ * 3/2;
          return atk_;
          //atk_ 是 int，所以整个表达式是整数运算,自动就是向下取整.
          //C++ 里两个 int 相除，结果就是截断（对正数就是向下取整）.注意顺序，一定要先乘再除
     }  
     void SetForm(int f) {
         form_ = f;
         if(form_ == 0) resist_ = 50;
         else if(form_ == 1) resist_ = 0;
         else resist_ = 10;
     }
     
     int form() const { return form_;}
     bool soul_spawned() const { return soul_spawned_;}
     void set_soul_spawned(bool v) { soul_spawned_ = v;}
     void RestoreFull() { hp_ = max_hp_;}
     
    private:
     int form_ = 0;
     bool soul_spawned_ = false;
};

class DragonSoul : public Enemy {
    public:
     DragonSoul(std::string id,std::string name,int hp,int atk,int armor,int resist)
         :Enemy (std::move(id),std::move(name),hp,atk,armor,resist){}
};                    
                          

}  // namespace abyss

#endif  // ENEMY_H_

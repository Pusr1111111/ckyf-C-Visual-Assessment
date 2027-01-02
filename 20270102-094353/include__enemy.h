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
         const int after_armor = std::max(0,damage - armor_);
         return Unit::TakeDamage(after_armor);
     }        
    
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
     SkeletonArcher(std::string id,std::string name,int hp,int atk,int armor int resist)
         :Enemy(std::move(id),std::move(name),hp,atk,armor,resist){}
 };            

}  // namespace abyss

#endif  // ENEMY_H_

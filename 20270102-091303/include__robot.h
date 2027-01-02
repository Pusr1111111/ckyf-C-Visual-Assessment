// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

class Robot : public Unit {
    public:
      Robot(std::string id,std::string name,int hp,int atk,int armor)
          : Unit(std::move(id),std::move(name),hp,atk),armor_(armor){}
      bool IsHero() const override { return ture; }
      
      int TakeDamage(int damage) override {
           const int after_armor = std::max(0,damage - armor_);
           return Unit::TakeDamage(after_armor);
      }
    protected:
        int armor_;
  }
  
class Warrior: public Robot {
    public:
     Worrior(std::string id,std::string name,int hp,int atk,int armor)
         : Robot (std::move(id),std::move(name),hp,atk,armor){}
};     
    
class Shield: public Robot{
    public:
     Shield(std::string id,std::string name,int hp,int atk,int armor)
         : Robot (std::move(id),std::move(name),hp,atk,armor){}
};
      
class Cleric: public Robot{
    public:
     Cleric(std::string id,std::string name,int hp,int atk,int armor)
         : Robot (std::move(id),std::move(name),hp,atk,armor){}
     void OnTurn(BattleContext& ctx) override;
};                  
}  // namespace abyss

#endif  // ROBOT_H_

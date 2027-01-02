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
     Robot(std::string id,std::string name,int hp,int atk,int armor)
         : Unit (std::move(id),std::move(name),hp,atk,armor)
}  // namespace abyss

#endif  // ROBOT_H_

// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

class Robot : public Unit {
    public:
      Robot(std::string id,std::string name,int hp,int atk,int armor)
          : Unit(std::move(id),std::move(name),hp,atk),armor_(armor){}
      bool IsHero() const override { return true; }
      
      int TakeDamage(int damage) override {
           const int after_armor = std::max(0,damage - armor_);
           return Unit::TakeDamage(after_armor);
      }
      
      void Erode(int n) { hp_ = std::max(0 , hp_ - n);}
      //用于无视护甲的灵魂侵蚀
    protected:
        int armor_;
};
  
class Warrior: public Robot {
    public:
     Warrior(std::string id,std::string name,int hp,int atk,int armor)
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
//BattleContext 是 unit.h 里那个抽象接口（一堆纯虚函数的类）。
//& 是引用：ctx 是这个 BattleContext 对象的别名，不拷贝。
//为什么用引用而不是值？因为 BattleContext 是抽象类，没法按值拷贝；而且我们希望操作的就是那个真的战场对象。     
     
};                  
}  // namespace abyss

#endif  // ROBOT_H_

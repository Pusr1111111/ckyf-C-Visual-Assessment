// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include "army_manager.h"
#include "enemy.h"
#include "robot.h"


namespace abyss {

 void BuildStage1(ArmyManager& am);   
 void BuildStage2(ArmyManager& am);
 void BuildStage3(ArmyManager& am);

}  // namespace abyss

#endif  // STAGES_H_

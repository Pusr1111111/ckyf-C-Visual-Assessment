// 训练场实现（你要写的就是这个文件）
//
//  一共 8 个 TODO，按顺序做。每个 TODO 上面都写了「这里该写什么」，
//  照着写就能过。真正要花时间的是理解：为什么是这个位置、这个类型。
//
//  做题顺序建议：
//    TODO 1 → 2   （先让场景一跑通，最简单）
//    TODO 3 → 4   （场景二，练 STL 算法）
//    TODO 5 → 6   （场景三，练虚函数 + 回血）
//    TODO 7 → 8   （判胜负 + CMake）
//
//  每做完一组就点「施展咒文」，看战报里事件序列对不对。
#include "trainer.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

namespace witch {
namespace {
    
    
//匿名命名空间的作用：里面的东西“只在本 .cpp 文件内可见”，别的 .cpp 文件看不到、也链接不到它。
//WalkThroughDuel、WalkThroughGroup、WalkThroughScarecrow 是内部辅助函数，只给本文件用，不该被外部调用。
//放进匿名命名空间后，它们就成了本文件私有——哪怕别的文件也写了个同名的 WalkThroughDuel，也不会冲突（互相看不到）。



// ===========================================================================
//  场景一：单体对练
//
//  学徒 vs 一个木桩人偶。
//  这里只有最基础的两件事：读接口 + 扣血。
// ===========================================================================

void WalkThroughDuel() {
  std::vector<Unit*> units;

  // 注意：这里用 new，下面手动 delete —— 本关**故意**不用智能指针，
  // 你只要保证构造和析构配对就行。
  auto* hero = new Apprentice("hero", "小女巫", 120, 18);
  
  //new Apprentice(...)：在堆上创建一个 Apprentice 对象，返回 Apprentice*（指向它的指针）。
  auto* dummy = new Dummy("dummy", "木桩人偶", 60, 8);

  units.push_back(hero);
  units.push_back(dummy);

  for (auto* u : units) {
  //范围 for：u 依次是 units 里的每个元素，类型 Unit*。
    u->Announce();
  }
  std::cout << "MSG 训练场一：单体对练开始。\n";

  int guard = 0;
  while (guard < 100) {
    ++guard;
    bool acted = false;
//acted确保这一轮有人动手，防止空转
    // ---- 学徒出手 ----
    if (hero->Alive() && dummy->Alive()) {
      // >>> TODO 1 <<<
      //  这里要输出一行 ATTACK，格式：
      //      ATTACK <攻击者id> <目标id> <实际伤害>
      //  攻击者是 hero，目标是 dummy。
      //
      //  提示：实际伤害 = dummy->TakeDamage(hero->Power())
      //        TakeDamage 会返回「真的扣了多少血」（不超过剩余血量）。
      //        这样写才能保证最后一击的伤害是准确的，而不是超出上限的值。
      //
      //  写法参考（把下面这行替换掉）：
      //      const int dmg = dummy->TakeDamage(hero->Power());
      //      std::cout << "ATTACK " << hero->Id() << ' ' << dummy->Id()
      //                << ' ' << dmg << '\n';

      // >>> TODO 1 在这里写 <<<
       const int dmg = dummy->TakeDamage(hero->Power());
       std::cout << "ATTACK " << hero->Id() << ' ' << dummy->Id() << ' '
               << dmg << '\n';
               
      // 如果这一击把木桩打死了，要输出 DIE
      if (!dummy->Alive()) {
        std::cout << "DIE " << dummy->Id() << '\n';
      }
      acted = true;
    }
    if (!dummy->Alive() || !hero->Alive()) break;

    // ---- 木桩反击 ----
    if (dummy->Alive() && hero->Alive()) {
      const int dmg = hero->TakeDamage(dummy->Power());
      std::cout << "ATTACK " << dummy->Id() << ' ' << hero->Id() << ' '
                << dmg << '\n';
      if (!hero->Alive()) {
        std::cout << "DIE " << hero->Id() << '\n';
      }
      acted = true;
    }
    if (!hero->Alive()) break;
    if (!acted) break;
  }

  // 手动释放：new 出来的必须 delete
  delete hero;
  delete dummy;
}

// ===========================================================================
//  场景二：群体对练
//
//  学徒 vs 三个人偶。这里练两件事：
//    1. 用 STL 算法在 vector 里找「最弱的活着的敌人」
//    2. 用 STL 算法判断「还有没有活着的敌人」
// ===========================================================================

void WalkThroughGroup() {
  std::vector<Unit*> units;
  
//如果用智能指针：std::vector<std::unique_ptr<Unit>> units;

  units.push_back(new Apprentice("hero", "小女巫", 150, 20));
  
//units.push_back(std::make_unique<Apprentice>("hero", "小女巫", 120, 18));
//units[0] 是 unique_ptr<Unit>。
//units[0].get() 取出它管着的那个裸指针（指向真实的 Apprentice 对象）。
//Unit* hero = ... 只是给这个指针起个名字 hero
//不转移所有权。hero 只是“借来的指针”，真正的拥有者还是 units[0] 这个 unique_ptr。所以不能 delete hero（会双重释放），对象生命由 unique_ptr 管。

//此处智能指针导致的迭代器区别
//现在 vector<unique_ptr<Unit>>：元素是 unique_ptr
//每个元素是 unique_ptr<Unit>，unique_ptr 不能拷贝（你学过的：独占所有权，只能 move）。
//如果还写 for (auto u : units) → 会试着拷贝每个 unique_ptr → 编译报错。
//所以必须用引用 auto&（或 const auto&）来“不拷贝地拿到元素本身”。


  // 三个木桩的差别只在数据上，用表驱动的方式批量创建 ——
  
  //不动手写三遍 new Dummy(...)，而是把三只木桩的差异放进一张“表”里，再用一个循环照着表批量生成。
  
  // 这样加一个木桩只要多写一行数据，不用再复制一段 new。
  struct DummySpec {
    const char* id;
    const char* name;
    int hp;
    int atk;
  };
  const DummySpec specs[] = {
      {"d1", "木桩甲", 40, 6},
      {"d2", "木桩乙", 30, 5},
      {"d3", "木桩丙", 50, 7},
  };
  //此处是把“d1”这个字面量的地址给了id这个指针变量 char* id = “d1”不是把d1塞到指针里
  for (const auto& spec : specs) {
    units.push_back(new Dummy(spec.id, spec.name, spec.hp, spec.atk));
  }

  for (auto* u : units) {
    u->Announce();
  }
  std::cout << "MSG 训练场二：群体对练开始。\n";

  Unit* hero = units[0];

  int guard = 0;
  while (guard < 200) {
    ++guard;

    // ---- 找出所有活着的敌人 ----
    std::vector<Unit*> alive_enemies;
    std::copy_if(units.begin(), units.end(), std::back_inserter(alive_enemies),
                 [](Unit* u) { return !u->IsHero() && u->Alive(); });
    //back_inserter(v) 是一个特殊的迭代器适配器：每次往里写一个元素，它就自动调 v.push_back(...)，让 vector 自己扩容。
    //需要 #include <iterator>（通常 <algorithm> 也会间接带进来，但显式写更稳）。
    //此处第三个位置指的是输出到哪里，第四个是lambda当条件
    if (alive_enemies.empty()) {
      break;
    }

    // >>> TODO 2 <<<
    //  从 alive_enemies 里挑出「血量最低」的那一个，存进 target。
    //
    //  提示：用 std::min_element + lambda。
    //      auto weakest = std::min_element(
    //          alive_enemies.begin(), alive_enemies.end(),
    //          [](Unit* a, Unit* b) { return a->Hp() < b->Hp(); });
    //      Unit* target = *weakest;
    //
    //min_element 本身不知道“谁小”——对 int 默认能用 <，但你的元素是 Unit*，得告诉它按什么比。第三个参数 cmp 就是定义“a 比 b 小”的规则：
    //a 的血量 < b 的血量 → 认为 a 更小
    
    //min_element内部：
    //smallest = 第一个元素;
    //for (每个元素 x)
    //if (cmp(x, smallest))    // x 比当前最小还小？
    //   smallest = x;        // 那最小换成 x
    //   return smallest;
    
    //min_element 要求 cmp 满足严格弱序，不可以用《=
    
    //std::min_element(...) 的返回值是一个迭代器——可以理解成“指向那个最小元素的指针/位置”，而不是元素值本身。
    //weakest 这个迭代器指向那个槽位（里面装的是血量最低敌人的 Unit*）。
    //所以要拿到真正的 Unit*，得 *weakest 解引用：
    
    
    //  注意比较函数要满足严格弱序：用 < 而不是 <=。
    //
    // >>> TODO 2 在这里写 <<<
    auto weakest = std::min_element(alive_enemies.begin(),alive_enemies.end(),
                                    [](Unit* a,Unit* b){return a->Hp() < b->Hp();});
    Unit* target = *weakest;                                
    

    // ---- 学徒打最弱的那个 ----
    if (hero->Alive()) {
      const int dmg = target->TakeDamage(hero->Power());
      std::cout << "ATTACK " << hero->Id() << ' ' << target->Id() << ' '
                << dmg << '\n';
      if (!target->Alive()) {
        std::cout << "DIE " << target->Id() << '\n';
      }
    }

    // ---- 所有活着的敌人依次反击 ----
    for (auto* enemy : units) {
      if (enemy->IsHero() || !enemy->Alive() || !hero->Alive()) continue;
      const int dmg = hero->TakeDamage(enemy->Power());
      std::cout << "ATTACK " << enemy->Id() << ' ' << hero->Id() << ' '
                << dmg << '\n';
      if (!hero->Alive()) {
        std::cout << "DIE " << hero->Id() << '\n';
        break;
      }
    }
    if (!hero->Alive()) break;
  }

  for (auto* u : units) {
    delete u;
  }
}

// ===========================================================================
//  场景三：会回血的稻草人
//
//  这里练两件事：
//    1. 用 override 改掉 Power()（第 3 关的多态）
//    2. 用 count_if 统计「还有几个活着的」
// ===========================================================================

void WalkThroughScarecrow() {
  std::vector<Unit*> units;

  units.push_back(new Apprentice("hero", "小女巫", 160, 22));
  units.push_back(new Scarecrow("sc1", "回血稻草人", 80, 10));
  units.push_back(new Scarecrow("sc2", "回血稻草人乙", 60, 8));

  for (auto* u : units) {
    u->Announce();
  }
  std::cout << "MSG 训练场三：稻草人会自己回血，注意节奏。\n";

  Unit* hero = units[0];

  int guard = 0;
  while (guard < 200) {
    ++guard;

    // >>> TODO 3 <<<
    //  用 std::count_if 统计「活着的敌人」还剩几个，存进 alive_count。
    //
    //  提示：
    //      const auto alive_count = std::count_if(
    //          units.begin(), units.end(),
    //          [](Unit* u) { return !u->IsHero() && u->Alive(); });
    //
    //  注意 alive_count 的类型是 ptrdiff_t，直接用 int 接也行。

    // >>> TODO 3 在这里写 <<<
    const auto alive_count = std::count_if(
                units.begin(),units.end(),
                [](Unit* u) { return !u->IsHero() && u->Alive();});

    std::cout << "MSG 剩余敌人 " << alive_count << '\n';
    if (alive_count == 0) break;

    // ---- 学徒打第一个活着的敌人 ----
    Unit* target = nullptr;
    for (auto* u : units) {
      if (!u->IsHero() && u->Alive()) {
        target = u;
        break;
      }
    }
    if (target == nullptr) break;

    if (hero->Alive()) {
      const int dmg = target->TakeDamage(hero->Power());
      std::cout << "ATTACK " << hero->Id() << ' ' << target->Id() << ' '
                << dmg << '\n';
      if (!target->Alive()) {
        std::cout << "DIE " << target->Id() << '\n';
      }
    }

    // ---- 活着的敌人反击 ----
    for (auto* enemy : units) {
      if (enemy->IsHero() || !enemy->Alive() || !hero->Alive()) continue;

      // >>> TODO 4 <<<
      //  稻草人每次出手后自愈 4 点，但**不能超过最大血量**。
      //  在打印 ATTACK 之前把回血清掉，血量变化才不会被判题看到。
      //
      //  提示：Unit 里 hp_ 是 protected，但你在这里拿不到（不在派生类里）。
      //        所以回血逻辑要放到 Scarecrow::Power() 里做（见 TODO 5）。
      //        （这里其实什么都不用写，看懂为什么即可，然后去写 TODO 5）
      //protected 成员谁能访问？（回顾：类自己、它的派生类内部，以及 friend）
      // >>> TODO 4 在这里写（可以直接跳过，去看 TODO 5）<<<
      
      //看 enemy->Power() 出现在哪：它是 hero->TakeDamage(enemy->Power()) 的参数，也就是说 —— Power() 是在 TakeDamage 之前被调用的，而 ATTACK 那行是这之后才 cout 的。
      //所以只要把回血写在 Power() 内部，它自然就发生在打印 ATTACK 之前。这解释了 TODO4 那句“在打印 ATTACK 之前把回血清掉”。
      
      

      const int dmg = hero->TakeDamage(enemy->Power());
      std::cout << "ATTACK " << enemy->Id() << ' ' << hero->Id() << ' '
                << dmg << '\n';
      if (!hero->Alive()) {
        std::cout << "DIE " << hero->Id() << '\n';
        break;
      }
    }
    if (!hero->Alive()) break;
  }

  // >>> TODO 6 <<<
  //  判断学徒是否还活着，输出 WIN 或 LOSE（必须是整个程序最后一行）。
  //
  //  提示：遍历 units 找 IsHero() && Alive()，用 std::find_if。
  //      const bool won = std::find_if(
  //          units.begin(), units.end(),
  //          [](Unit* u) { return u->IsHero() && u->Alive(); }) != units.end();
  //如果 find_if 返回的不是 end（说明找到了一个活着的英雄）→ 表达式为 true → won = true；
  //      std::cout << (won ? "WIN" : "LOSE") << '\n';

  // >>> TODO 6 在这里写 <<<
    const bool won = std::find_if(
        units.begin(),units.end(),
        [](Unit* u){ return u->IsHero() && u->Alive();}) != units.end();
    std::cout << (won ? "WIN" : "LOSE") << '\n';    
  for (auto* u : units) {
    delete u;
  }
}

}  // namespace

void TrainingGround1() { WalkThroughDuel(); }

void TrainingGround2() { WalkThroughGroup(); }

void TrainingGround3() { WalkThroughScarecrow(); }

// ===========================================================================
//  Scarecrow 的 Power()：这里才是 TODO 5 真正要写的地方
// ===========================================================================
//
//  >>> TODO 5 <<<
//  目标：血量**低于或等于一半**时，攻击力翻倍；同时每次出手后自愈 4 点。
//
//  提示：Power() 返回的是「这一次攻击的伤害」，所以自愈要写在返回值之前。
//      int Power() const override {
//        // 先回血：不能超过 max_hp_
//        const_cast<Scarecrow*>(this)->hp_ =
//            std::min(hp_ + 4, max_hp_);
//        return hp_ * 2 <= max_hp_ ? atk_ * 2 : atk_;
//      }
//const_cast<Scarecrow*>(this) 就得到“可写的 this 指针”
//  为什么要 const_cast？因为 Power() 是 const 成员函数，不能改成员。
//  这是个**教学上的小恶习**，正式代码里应该把回血放到单独的 Tick() 函数里。
//  本关用它只是为了让你看清「const 约束到底卡在哪一步」。
//
//  >>> TODO 5 在这里写 <<<

}  // namespace witch

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <ctime>
#include<cmath>
#include<random>
#include <thread>
#include <chrono> 
#include <unordered_map>
using namespace std;



//基类：旅伴抽象类(Abstract Base Class)
//使用纯虚函数实现多态
class Companion {
    // 数据成员(封装在基类中，通过公共接口访问)
    protected:
        string name;    //旅伴名字
        int star;       // 1-4星
        string attack_type;  // 攻击类型,远程,近战
        float damage;   //伤害
        int base_price; //基础价格
        
    public:
        //成员函数
        // 构造函数(Constructor):初始化旅伴的属性
        Companion(string n, int s, string at, float d,int price) 
            : name(n), star(s), attack_type(at), damage(d), base_price(price) {}

        // 虚析构函数（Virtual Destructor）
        // 确保通过基类指针删除派生类对象时，能正确调用派生类的析构函数
        virtual ~Companion() {}

        // 纯虚函数(Pure Virtual Function):多态核心
        // 定义旅伴的攻击行为
        virtual void attack() const = 0; // 纯虚函数，必须由派生类实现
        
        // 纯虚函数(原型模式):克隆当前旅伴对象
        // 用于旅伴合成时创建新对象，避免直接拷贝
        virtual shared_ptr<Companion> clone(int newStar) const = 0;

        // 运算符重载(Operator Overloading):合成升星
        // 实现旅伴合成逻辑，同名同星级旅伴可合成更高星级
        shared_ptr<Companion> operator+(const Companion& other) {
            if (this->name == other.name && this->star == other.star && star < 4) {
                return this->clone(star + 1); // 调用 clone 方法
            }
            return nullptr;
        }
        
        //友元函数 operator<<,用于重载输出流操作符 <<,以便直接输出 Companion 对象的自定义格式
        friend ostream& operator<<(ostream& os, const Companion& c) {
            os << c.name << "(" << c.star << "★ " << c.attack_type << ")";
            return os;
        }
        //通过友元函数（friend）声明,可以直接访问 Companion 类的私有或受保护成员(如 name、star、weapon)

        // 成员函数：增加伤害百分比
        // 参数：percentage-伤害提升比例（如0.1表示提升10%）
        void increaseDamage(float percentage) {
            damage *= (1 + percentage);
        }

        // 成员函数：增加固定伤害值
        void addDamage(float value) {
            damage += value;
        }

        // 虚函数：计算当前波次的价格
        virtual int getPrice(int wave) const {
        // 基础价格乘以波次系数
            return static_cast<int>(base_price * getWaveMultiplier(wave));
        }
    
        // 虚函数：获取波次价格系数
        virtual float getWaveMultiplier(int wave) const {
        // 默认实现：波次越高价格越高
            return 1.0f + (wave - 1) * 0.2f;  // 每波次增加20%
        }

        // 以下为公共访问方法(Getters),提供对受保护成员的只读访问
        string getName() const { return name; }

        int getStar() const { return star; }

        string getAttackType() const { return attack_type; }

        float getDamage() const { return damage; }

        int getPrice() const { return base_price; }
};

// 具体旅伴类:眯眼狐(继承自 Companion)
// 实现基类的纯虚函数,定义眯眼狐的特定行为
class SquintEyed_Fox : public Companion {
    public:
        // 构造函数：初始化眯眼狐的属性
        SquintEyed_Fox(int star) 
            : Companion("眯眼狐", star, "近战", 40 * pow(1.8, star-1), 32) {}

        // 实现基类的纯虚函数 attack()
        // 输出眯眼狐的攻击动作和伤害值
        void attack() const override {
            cout << name << "酒瓶敲击!伤害:" << damage << endl;
        }

        // 重写基类的波次价格系数方法
        float getWaveMultiplier(int wave) const override {
            if (wave == 1) return 0.8f;  // 第一波0.8倍
            if (wave == 2) return 1.0f;  // 第二波原价
            return 1.4f;  // 第三波1.4倍
        }

        // 实现基类的纯虚函数 clone()
        // 创建并返回当前对象的副本(原型模式)
        shared_ptr<Companion> clone(int newStar) const override {
            return make_shared<SquintEyed_Fox>(newStar);
        }
    };

// 具体旅伴类：鼓舞兔(继承自 Companion)
class Cheerful_Hare : public Companion {
    public:
        // 构造函数：初始化鼓舞兔的属性
        Cheerful_Hare(int star) 
            : Companion("鼓舞兔", star, "远程", 50 * pow(1.8, star-1), 30) {}

        // 实现基类的纯虚函数 attack()
        void attack() const override {
            cout << name << "灭火器喷雾攻击! 伤害: " << damage << endl;
        }

        // 重写基类的波次价格系数方法
        float getWaveMultiplier(int wave) const override {
            if (wave == 1) return 0.8f;  // 第一波0.8倍
            if (wave == 2) return 1.0f;  // 第二波原价
            return 1.4f;  // 第三波1.4倍
        }

        // 实现基类的纯虚函数 clone()
        // 创建并返回当前对象的副本(原型模式)
        shared_ptr<Companion> clone(int newStar) const override {
            return make_shared<Cheerful_Hare>(newStar);
        }
};

// 具体旅伴类:小白菜(继承自 Companion)
class WhiteCabbage : public Companion {
    public:
        // 构造函数：初始化小白菜的属性
        WhiteCabbage(int star) 
            : Companion("小白菜", star, "撞击", 30 * pow(1.8, star-1), 25) {}

        // 实现基类的纯虚函数 attack()
        void attack() const override {
            cout << name << "撞击! 伤害：" << damage << endl;
        }

        // 重写基类的波次价格系数方法
        float getWaveMultiplier(int wave) const override {
            if (wave == 1) return 0.8f;  // 第一波0.8倍
            if (wave == 2) return 1.0f;  // 第二波原价
            return 1.4f;  // 第三波1.4倍
        }

        // 实现基类的纯虚函数 clone()
        // 创建并返回当前对象的副本(原型模式)
        shared_ptr<Companion> clone(int newStar) const override {
            return make_shared<WhiteCabbage>(newStar);
        }
    };

// 商品抽象基类(Abstract Base Class)
class Goods{
    private:
        string name;    // 商品名称
        int base_price; // 基础价格
        string type;    // 商品类型
        string describe;    // 商品描述
        int star;   // 商品星级
        static int currentWave; // 静态成员，表示当前波次(影响价格计算)
    
    public:
        // 虚析构函数:确保派生类对象能正确销毁
        virtual ~Goods() = default;

        // 纯虚函数:获取商品名称
        virtual string getName() const = 0;

        // 纯虚函数:获取商品类型
        virtual string getType() const = 0; // 返回类型

        // 纯虚函数:获取商品星级
        virtual int getStar() const = 0;// 返回商品星级

        // 纯虚函数:获取基础价格
        virtual int getBase_price() const = 0;   // 返回价格

        // 纯虚函数:获取商品描述
        virtual string getDescribe() const = 0;// 返回商品描述

        // 构造函数(带基础价格参数)
        Goods(int price) : base_price(price) {}

        // 虚函数:计算当前波次下的实际价格
        virtual int getPrice(int wave) const {
            return static_cast<int>(base_price * getWaveMultiplier(wave));
        }
        
        // 虚函数:计算波次乘数
        virtual float getWaveMultiplier(int wave) const {
            return 1.0f + (wave - 1) * 0.15f;  // 默认每波次增加15%
        }

        // 静态方法:设置当前波次
        static void setCurrentWave(int wave) { currentWave = wave; }

        // 枚举类型:定义支付方式
        enum class PaymentType { GOLD, EGG };  // 支付方式：金币或蛋

        // 纯虚函数:获取支付方式
        virtual PaymentType getPaymentType() const = 0;  // 子类必须实现支付方式

        // 友元函数:重载输出运算符(<<),用于打印商品信息
        friend ostream& operator<<(ostream& os, const Goods& goods) {
            os << goods.getName() << " ";
            for (int i = 0; i < goods.getStar(); i++) os << "★ ";
            os << "\n" << goods.getDescribe() << "\n";
            os << " 价格: " << goods.getPrice(currentWave) << (goods.getPaymentType() == PaymentType::EGG ? "蛋" : "金");;
            return os;
        }
};

// 静态成员初始化
int Goods::currentWave = 1;

// 具体商品类:手机(继承自 Goods)
class Phone : public Goods{
    // 功能：探梦者工资+15
    public:
    // 实现基类的纯虚函数:getName()-获取商品名称
    string getName() const override {return "名称:手机";}

    // 实现基类的纯虚函数:getType()-获取商品类型
    string getType() const override { return "工具"; }

    // 实现基类的纯虚函数:getStar()-获取商品星级
    int getStar() const override{return 2 ;}

    // 实现基类的纯虚函数:getBase_price()-获取基础价格
    int getBase_price() const override { return 22; }

    // 构造函数:初始化基础价格为22
    Phone() : Goods(22) {}

    // 实现基类的纯虚函数:getDescribe()-获取商品描述
    string getDescribe() const override { return "购买后探梦者工资+15"; }

    // 实现基类的纯虚函数:getPaymentType()-获取支付类型
    PaymentType getPaymentType() const override { 
        return PaymentType::GOLD;  
    }
};

//由于以下具体类函数都相同,下面的就不具体注释了

// 具体商品类:吹风机(继承自 Goods)
class Hair_dryer : public Goods{
    // 功能：全队+12%额外伤害
    public:
    string getName() const override {return "名称:廉价吹风机";}

    string getType() const override { return "工具"; }

    int getStar() const override{return 2 ;}

    int getBase_price() const override { return 24; }

    Hair_dryer() : Goods(24) {}

    string getDescribe() const override { return "购买后全队+12%额外伤害"; }

    PaymentType getPaymentType() const override { 
        return PaymentType::GOLD;  
    }
};

// 具体商品类:怠惰(继承自 Goods)
class Greed : public Goods{
    // 功能：全队近程伤害+2,远程伤害+2
    public:
    string getName() const override {return "名称:怠惰";}

    string getType() const override { return "好心"; }

    int getStar() const override{return 3 ;}

    int getBase_price() const override { return 1; }

    Greed() : Goods(1) {}

    string getDescribe() const override { return "购买后全队近程伤害+2,远程伤害+2"; }

    PaymentType getPaymentType() const override { 
        return PaymentType::EGG;  // 用蛋购买
    }
};

// 具体商品类:降噪耳机(继承自 Goods)
class Ear_phone : public Goods{
    // 功能：探梦者闪避+5%
    public:
    string getName() const override {return "名称:降噪耳机";}

    string getType() const override { return "工具"; }

    int getStar() const override{return 3 ;}

    int getBase_price() const override { return 45; }

    Ear_phone() : Goods(45) {}

    string getDescribe() const override { return "购买后探梦者闪避+5%"; }

    PaymentType getPaymentType() const override { 
        return PaymentType::GOLD;
    }
};

// 具体商品类:清泉水(继承自 Goods)
class Clear_water : public Goods{
    // 功能：探梦者减3额外伤害,购买饮料时+1生命
    public:
    //名称:清泉水 探梦者减3额外伤害,购买饮料时+1生命
    string getName() const override {return "名称:清泉水";}

    string getType() const override { return "饮料"; }

    int getStar() const override{return 2 ;}

    int getBase_price() const override { return 50; }

    Clear_water() : Goods(50) {}

    string getDescribe() const override { return "购买后探梦者探梦者减3额外伤害,购买饮料时+1生命"; }

    PaymentType getPaymentType() const override { 
        return PaymentType::GOLD;
    }
};

// 具体商品类:午后惊醒(继承自 Goods)
class wk_in_afternoon : public Goods{
    // 功能：全队+2近程伤害
    public:
    string getName() const override {return "名称:午后惊醒";}

    string getType() const override { return "饮料"; }

    int getStar() const override{return 1 ;}

    int getBase_price() const override { return 13; }

    wk_in_afternoon() : Goods(13) {}

    string getDescribe() const override { return "购买后全队+2近程伤害"; }

    PaymentType getPaymentType() const override { 
        return PaymentType::GOLD;  // 用蛋购买
    }
};

// 前向声明(Forward Declaration):提前声明DreamChaser类
// 用于解决头文件循环引用问题,允许在GrowthStrategy中使用DreamChaser引用
class DreamChaser;

// 基类：成长策略抽象类
class GrowthStrategy {
public:
    // 虚析构函数(Virtual Destructor)
    // 确保通过基类指针删除派生类对象时能正确调用派生类的析构函数
    virtual ~GrowthStrategy() = default;

    // 纯虚函数(Pure Virtual Function):策略模式核心
    virtual void applyGrowth(DreamChaser& chaser, int wave) = 0;

    // 纯虚函数：获取成长策略描述信息
    virtual string getGrowthDescription() const = 0;

    // 纯虚函数(原型模式):克隆当前策略对象
    virtual unique_ptr<GrowthStrategy> clone() const = 0;
};

// 探梦者角色类
// 使用组合模式(Composition)管理旅伴集合
// 使用策略模式(Strategy Pattern)动态改变成长算法
class DreamChaser {
    private:
        // 数据成员(封装在类中，通过公共接口访问)
        string name;    // 角色名称
        vector<shared_ptr<Companion>> companions; //// 旅伴集合(组合关系),指向Companion的共享指针
        int gold; //游戏道具金币,用于购买物品
        int eggs; //游戏特殊道具,用于购买特殊物品
        int blood;  // 生命值
        int short_damage;   // 近战伤害加成
        int remote_damage;  // 远程伤害加成
        int luck; // 幸运值
        int baseSalary; //工资
        int extra_damage; //额外伤害
        int dodge;  // 闪避率百分比
        int drinkCount; // 记录购买饮料的次数
        bool hasClearWater; // 是否拥有清泉水
        unique_ptr<GrowthStrategy> growthStrategy; // 成长策略对象(策略模式)
        int currentWave;    // 当前游戏波次

    public:
        // 构造函数(Constructor):初始化探梦者属性
        DreamChaser(string n, unique_ptr<GrowthStrategy> strategy) 
        : name(n),  //探梦者名字
          gold(0),  //初始金币数量
          eggs(0),  //初始蛋数量
          blood(15),    //初始血量
          short_damage(0),  // 初始近战伤害
          remote_damage(0), // 初始远程伤害
          luck(0),  // 初始幸运值
          baseSalary(-5),   // 默认基础工资
          extra_damage(0),  //初始额外伤害
          dodge(0), // 初始闪避率百分比        
          growthStrategy(move(strategy)), // 使用move转移策略所有权
          currentWave(1),   //波次
          drinkCount(0),    //饮料数量
          hasClearWater(false)  //是否有特殊商品
        {}

        // 成员函数：进入下一波次
        void nextWave() {
            currentWave++;
        }

        // 成员函数：显示角色状态
        // 使用ANSI颜色代码增强可读性
        void displayStatus() const {
            cout << "\033[1;32m===== 角色当前状态 =====\033[0m" << endl;
            cout << "名称: " << name << endl;
            cout << "生命值: " << blood << endl;
            cout << "近战伤害: " << short_damage << endl;
            cout << "远程伤害: " << remote_damage << endl;
            cout << "额外伤害: " << extra_damage << "%" << endl;
            cout << "闪避率: " << dodge << "%" << endl;
            cout << "幸运值: " << luck << endl;
            cout << "基础工资: " << baseSalary << endl;
            cout << "当前金币: " << gold << endl;
            cout << "蛋的数量: " << eggs << endl;
            
            // 显示旅伴队伍(使用多态调用operator<<)
            cout << "\n旅伴队伍(" << companions.size() << "):" << endl;
            for (size_t i = 0; i < companions.size(); ++i) {
                cout << i+1 << ". " << *companions[i] << endl;
            }
            cout << "\033[1;32m=======================\033[0m" << endl;
        }

        // 成员函数：添加随机初始旅伴
        void addRandomStartingCompanion() {
                random_device rd;   // 随机设备种子
                mt19937 gen(rd());  // Mersenne Twister随机数引擎
                uniform_int_distribution<int> dist(0, 2); // 均匀分布
                
                int choice = dist(gen); // 生成随机选择
                shared_ptr<Companion> starter;  // 使用智能指针管理旅伴
                
                // 根据随机选择创建具体旅伴对象(工厂方法模式)
                switch(choice) {
                    case 0: starter = make_shared<WhiteCabbage>(1); break;
                    case 1: starter = make_shared<SquintEyed_Fox>(1); break;
                    case 2: starter = make_shared<Cheerful_Hare>(1); break;
                }
                
                addCompanion(starter);// 添加到队伍
                cout << "获得初始旅伴: " << *starter << endl;
            }
            
        // 成员函数：检查并执行旅伴合成
        // 使用哈希表(unordered_map)进行分组统计
        void checkAndMergeCompanions() {
            if (companions.size() < 3) return; // 最少需要3个才能合成
                
            // 按名称和星级分组(嵌套哈希表)
            unordered_map<string, unordered_map<int, vector<shared_ptr<Companion>>>> groups;
            
            // 分组统计
            for (auto& c : companions) {
                groups[c->getName()][c->getStar()].push_back(c);
            }
                
            // 查找可以合成的组合(同名同星级≥3个且星级<4)
            for (auto& name_group : groups) {
                for (auto& star_group : name_group.second) {
                    if (star_group.second.size() >= 3 && star_group.first < 4) {
                        // 使用重载的+运算符进行合成
                        auto newCompanion = *star_group.second[0] + *star_group.second[1];
                        if (newCompanion) {
                            // 使用remove_if和lambda表达式移除已合成的旅伴
                            auto it = remove_if(companions.begin(), companions.end(), 
                                [&](shared_ptr<Companion> c) {
                                    return c->getName() == name_group.first && 
                                         c->getStar() == star_group.first;
                                });
                            companions.erase(it, companions.end());
                                
                            // 添加新旅伴
                            addCompanion(newCompanion);
                            cout << "合成成功！获得: " << *newCompanion << endl;
                                
                            // 递归检查是否还能继续合成
                            checkAndMergeCompanions();
                            return;
                        }
                    }
                }
            }
        }

        // 成员函数：添加旅伴(组合关系)
        //向 DreamChaser 类的 companions 容器中添加一个 Companion 对象的智能指针
        void addCompanion(shared_ptr<Companion> c) {
            companions.push_back(c);
            checkAndMergeCompanions(); // 添加后立即检查是否可以合成
        }

        // 成员函数：战斗模拟（多态调用）
        //模拟一个简单的战斗过程，并更新 DreamChaser 对象的状态
        //第一轮22s 第二轮25s 第三轮30s 第四轮30s
        // 参数:waveDuration - 战斗持续时间(秒)
        bool battle(int waveDuration) {
            // 随机数生成器初始化
            random_device rd;
            mt19937 gen(rd());

            cout << "\n----- 战斗开始 -----" << endl;
            // 记录开始时间(使用chrono库进行时间计算)
            auto start_time = chrono::steady_clock::now();
            auto end_time = start_time + chrono::seconds(waveDuration);
            uniform_int_distribution<int> health_change(-3, 3);
            uniform_int_distribution<int> interval_dist(1, 6);

            // 基础触发间隔 5 秒，±2 秒随机波动
            const chrono::milliseconds base_interval(5000);
            uniform_int_distribution<int> jitter(-2000, 2000);
            auto next_trigger_time = start_time + base_interval;
            
            // 多态调用:所有旅伴执行攻击动作
            //输出伴侣攻击方式
            //简单输出攻击方式,在每场战斗中都这么攻击,略去重复输出
            for (auto& c : companions) c->attack();

            // 模拟战斗持续指定时间(实时循环)
            while (chrono::steady_clock::now() < end_time) {
                auto current_time = chrono::steady_clock::now();
                int random_number = interval_dist(gen);

                // 事件触发检查
                if (current_time >= next_trigger_time) {
                    int change = health_change(gen);
                    blood += change;

                    if (change < 0) {
                        cout << "受到伤害, 生命值 " << change << endl;
                    } else if (change > 0) {
                        cout << "捡到爱心, 生命值回复 +" << change << endl;
                    }

                    // 更新下次触发时间（带随机波动）
                    next_trigger_time = current_time + base_interval + chrono::milliseconds(jitter(gen));
                }

                this_thread::sleep_for(chrono::milliseconds(100));  // 降低CPU占用 
            }

            // 战斗奖励计算(带随机浮动)
            double base_multiplier = 1.6;
            double float_percentage = 0.10;  // 10%
            
            // 生成随机乘数计算奖励金币
            uniform_real_distribution<double> dist(
                base_multiplier * (1 - float_percentage),
                base_multiplier * (1 + float_percentage)
            );
 
            // 生成随机乘数
            double random_multiplier = dist(gen);
            int earned_gold = 90 * random_multiplier;
            gold += earned_gold;
            if (rand() % 3 == 0) eggs++; // 33%概率获得蛋
            gold += baseSalary;  // 结算工资

            // 检查角色是否死亡
            if (blood <= 0) {
                cout << "角色死亡，战斗失败！" << endl;
                return false;
            }

            if(currentWave != 4) cout << "----- 成功存活! -----" << endl;

            // 输出战斗结果
            cout << "战斗奖励: " << earned_gold << "金币" << (eggs ? " +1蛋" : "") << endl;
            if(baseSalary > 0) cout << "工资结算: +" << baseSalary << "金币" << endl;
            else if(baseSalary < 0) cout << "工资结算: " << baseSalary << "金币" << endl;
            cout << "当前金币: " << gold << endl;
            return true;
        }
        
        // 成员函数：商店购买界面
        // 商店购买（同时出售商品和伴侣）
        void buyFromShop() {
            cout << "\n----- 商店 -----" << endl;
            
            // 创建商店库存(使用工厂方法创建商品对象)
            vector<shared_ptr<Goods>> goods_list = {
                make_shared<Phone>(),// 手机(增加工资)
                make_shared<Hair_dryer>(),// 吹风机(增加伤害)
                make_shared<Greed>(),// 怠惰(增加双伤)
                make_shared<Ear_phone>(),// 耳机(增加闪避)
                make_shared<Clear_water>(),// 清泉水(特殊效果)
                make_shared<wk_in_afternoon>()// 午后惊醒(增加近战)
            };
            
            // 可购买的旅伴列表
            vector<shared_ptr<Companion>> companion_list = {
                make_shared<WhiteCabbage>(1),
                make_shared<SquintEyed_Fox>(1),
                make_shared<Cheerful_Hare>(1)
            };
            
            // 初始化随机数生成器
            random_device rd;
            mt19937 gen(rd());
            
            // 随机选择2个不同的商品(使用shuffle算法)
            shuffle(goods_list.begin(), goods_list.end(), gen);
            vector<shared_ptr<Goods>> selected_goods = {
                goods_list[0],
                goods_list[1]
            };
            
            // 随机选择1个伴侣
            shuffle(companion_list.begin(), companion_list.end(), gen);
            shared_ptr<Companion> selected_companion = companion_list[0];
            
            // 设置商品当前波次(用于动态定价)
            Goods::setCurrentWave(currentWave);

            // 显示商店菜单
            cout << "1. " << *selected_goods[0] << endl;
            cout << "2. " << *selected_companion << endl;
            cout << "3. " << *selected_goods[1] << endl;
            cout << "0. 离开商店" << endl;
            
            int choice;
            
            // 购买状态跟踪
            vector<bool> purchased = { false, false, false }; // 标记是否已购买
            int remaining_purchases = 3; // 最多购买3次

            // 购买循环
            do {
                cout << "\n选择购买(1-3)或离开(0): ";
                int choice;
                cin >> choice;

                if (choice == 0) break;

                if (choice < 1 || choice > 3) {
                    cout << "无效选择！" << endl;
                    continue;
                }

                // 检查是否已购买
                if (purchased[choice - 1]) {
                    cout << "已购买过，请选择其他商品！" << endl;
                    continue;
                }

                // 根据选择处理购买逻辑
                if (choice == 1 || choice == 3) {
                    auto& goods = (choice == 1) ? selected_goods[0] : selected_goods[1];
                    int price = goods->getPrice(currentWave);

                    // 判断支付方式
                    if (goods->getPaymentType() == Goods::PaymentType::GOLD) {
                        if (gold >= price) {
                            gold -= price;
                            applyGoodsEffect(goods);
                            if (goods->getType() == "饮料") buyDrink();
                            cout << "购买成功！剩余金币: " << gold << endl;
                            purchased[choice - 1] = true;
                            remaining_purchases--;
                        } else {
                            cout << "金币不足！" << endl;
                        }
                    } else { 
                        // 用蛋支付
                        if (eggs >= 1) {
                            eggs--;
                            applyGoodsEffect(goods);
                            cout << "购买成功！剩余蛋: " << eggs << endl;
                            purchased[choice - 1] = true;
                            remaining_purchases--;
                        } else {
                            cout << "蛋不足！" << endl;
                        }
                    }
                } 
                else if (choice == 2) { // 旅伴固定用金币购买
                    int price = selected_companion->getPrice(currentWave);
                    if (gold >= price) {
                        gold -= price;
                        addCompanion(selected_companion);
                        cout << "购买成功！剩余金币: " << gold << endl;
                        purchased[1] = true; // choice=2对应索引1
                        remaining_purchases--;
                    } else {
                        cout << "金币不足！" << endl;
                    }
                }
            } while (remaining_purchases > 0);

            cout << "----- 离开商店 -----" << endl;
            cout << endl;
            
            displayStatus();// 更新显示状态
        }

        // 成员函数：应用商品效果
        void applyGoodsEffect(shared_ptr<Goods> goods) {
            string type = goods->getType();
            string name = goods->getName();
            
            if (name == "名称:手机") {
                baseSalary += 15;
                cout << "工资增加15,当前工资: " << baseSalary << endl;
            } 
            else if (name == "名称:廉价吹风机") {
                // 全队伤害额外增加12%(使用多态调用)
                for (auto& c : companions) {
                    c->increaseDamage(0.12);
                }
                extra_damage += 12;
                cout << "全队额外伤害增加12%，当前额外伤害: " << extra_damage << "%" << endl;
            } 
            else if (name == "名称:怠惰") {
                // 近程伤害+2,远程伤害+2
                short_damage += 2;
                remote_damage += 2;
                cout << "近程伤害+2,远程伤害+2" << endl;
            }
            else if(name == "名称:降噪耳机"){
                dodge += 5;
                cout << "闪避率+5%，当前闪避: " << dodge << "%" << endl;
            }
            else if(name == "名称:清泉水"){
                extra_damage -= 3;  // 减3额外伤害
                hasClearWater = true; // 标记拥有清泉水
                cout << "额外伤害-3,当前额外伤害: " << extra_damage << "%" << endl;
            }
            else if(name == "名称:午后惊醒"){
                short_damage += 2;
                cout << "近程伤害+2" << endl;
            }
        }

        // 成员函数：记录饮料购买
        // 效果:更新饮料计数，如有清泉水则回复生命
        void buyDrink() {
            drinkCount++;
            // 清泉水特殊效果:每次购买饮料回复1点生命
            if (hasClearWater) {
                blood++;
                cout << "购买了饮料,生命值+1" << endl;
            }
        }

        // 以下为公共访问方法(Getters)和修改方法(Setters)
        // 提供对私有成员的受控访问
        // 获取当前金币数量
        int getGold() const { return gold; }
        // 获取当前蛋的数量
        int getEggs() const { return eggs; }

        int getBlood() const { return blood; }

        int getLuck() const { return luck; }

        int getBaseSalary() const { return baseSalary; }

        // 成员函数：应用成长策略
        void applyGrowth(int wave) {
            if (growthStrategy) {
                growthStrategy->applyGrowth(*this, wave);
            }
        }

        // 成员函数：设置成长策略
        // 参数:strategy - 新的策略对象(使用移动语义转移所有权)
        void setGrowthStrategy(unique_ptr<GrowthStrategy> strategy) {
            growthStrategy = move(strategy);
        }

        void setBlood(int newBlood) { blood = newBlood; }

        void setLuck(int newLuck) { luck = newLuck; }

        void setBaseSalary(int newSalary) { baseSalary = newSalary; }
};

// 具体成长策略实现类
// 实现GrowthStrategy接口的具体策略类，每种策略代表不同的成长方式
// 1. 平衡成长策略类
class BalancedGrowth : public GrowthStrategy {
public:
    // 重写applyGrowth方法:实现具体的成长逻辑
    void applyGrowth(DreamChaser& chaser, int wave) override {
        chaser.setBlood(chaser.getBlood() + 3);
        chaser.setLuck(chaser.getLuck() + 3);
    }
    
    // 重写getGrowthDescription方法:返回策略描述
    string getGrowthDescription() const override {
        return "每波次成长: 生命+3, 幸运+3";
    }

    // 重写clone方法:实现原型模式
    // 用途:允许策略对象的深拷贝，支持策略的复制和替换
    unique_ptr<GrowthStrategy> clone() const override {
        return make_unique<BalancedGrowth>(*this);
    }
};

// 2. 激进成长策略类
class AggressiveGrowth : public GrowthStrategy {
public:
    // 重写applyGrowth方法:实现具体的成长逻辑
    void applyGrowth(DreamChaser& chaser, int wave) override {
        chaser.setBlood(chaser.getBlood() + 5);
        chaser.setBaseSalary(chaser.getLuck() + 3);
    }
    
    // 重写getGrowthDescription方法:返回策略描述
    string getGrowthDescription() const override {
        return "每波次成长: 生命+5, 幸运+3";
    }

    // 重写clone方法:实现原型模式
    unique_ptr<GrowthStrategy> clone() const override {
        return make_unique<AggressiveGrowth>(*this);
    }
};

// 3. 高薪成长策略类
class SalaryGrowth : public GrowthStrategy {
public:
    // 重写applyGrowth方法:实现具体的成长逻辑
    void applyGrowth(DreamChaser& chaser, int wave) override {
        chaser.setBlood(chaser.getBlood() + 3);
        chaser.setLuck(chaser.getBaseSalary() + 5);
    }
    
    // 重写getGrowthDescription方法:返回策略描述
    string getGrowthDescription() const override {
        return "每波次成长: 生命+3, 工资+5";
    }

    // 重写clone方法:实现原型模式
    unique_ptr<GrowthStrategy> clone() const override {
        return make_unique<SalaryGrowth>(*this);
    }
};

// 游戏管理类(单例模式)
// 使用Meyer's Singleton实现线程安全的单例模式
// 职责：控制游戏流程、管理角色选择、处理波次逻辑
class GameManager {
    //私有成员
    private:
        // 静态成员变量
        static GameManager* instance;//静态指针,用于实现单例模式,确保只有一个 GameManager 实例

        // 游戏数据成员
        vector<string> chasers = {"哲", "凝视汪","妮可"}; //存储可选的探梦者名称

        // 角色成长策略映射表
        // 使用unordered_map存储角色名称到策略对象的映射
        // unique_ptr确保策略对象的独占所有权
        unordered_map<string, unique_ptr<GrowthStrategy>> characterStrategies;

        // 私有方法：初始化角色策略
        // 作用：建立角色名称与对应成长策略的映射关系
        void initializeStrategies() {
            characterStrategies.emplace("哲", make_unique<BalancedGrowth>());
            characterStrategies.emplace("凝视汪", make_unique<AggressiveGrowth>());
            characterStrategies.emplace("妮可", make_unique<SalaryGrowth>());
        }

        // 私有构造函数
        GameManager() {} //防止外部直接实例化 GameManager 对象
    public:
        // 删除拷贝构造和赋值操作
        GameManager(const GameManager&) = delete;
        GameManager& operator=(const GameManager&) = delete;

        //// 静态方法：用于获取 GameManager 的单例实例
        static GameManager* getInstance() {
            if (!instance) instance = new GameManager(); //如果 instance 为空，则创建一个新的 GameManager 实例
            return instance;
        }

        // 主游戏流程控制方法
        void startGame() {
            // 初始化策略映射
            initializeStrategies();

            //打印游戏标题
            cout << "===== 怪奇旅伴模拟 =====" << endl;
        
            // 角色选择界面
            cout << "可选探梦者: " << endl;
            // 显示角色及其成长策略描述
            for (size_t i = 0; i < chasers.size(); ++i) {
                auto& name = chasers[i];
                // 使用迭代器查找策略(避免重复查找)
                auto it = characterStrategies.find(name);
                if (it != characterStrategies.end()) {
                    cout << i+1 << ". " << name << " - " 
                        << it->second->getGrowthDescription() << endl;
                }
            }
            
            // 角色选择输入处理
            cout << "请选择角色(1-" << chasers.size() << "): ";
            int choiceIndex;
            cin >> choiceIndex;
            // 验证输入
            while (choiceIndex < 1 || choiceIndex > chasers.size()) {
                cout << "无效选择，请重新输入(1-" << chasers.size() << "): ";
                cin >> choiceIndex;
            }
            
            // 创建玩家角色
            string choice = chasers[choiceIndex-1];
            auto strategy = characterStrategies[choice]->clone();// 使用原型模式克隆策略

            DreamChaser player(choice, move(strategy));// 转移策略所有权

            // 添加初始随机旅伴
            player.addRandomStartingCompanion();

            // 定义每波次的持续时间（秒）
            vector<int> waveDurations = {22, 25, 30, 30}; // 第一波22秒,第二波25秒,第三波30秒,第四波30秒
            
            // 简单模式下的游戏循环(简单模式下只有四个波次)
            for(int wave = 1; wave <= 4; wave++){
                cout << "----- 第 " << wave << " 波次 -----" << endl;

                // 显示当前状态
                cout << "\n===== 当前状态 =====" << endl;
                cout << "角色:" << choice << " 金币:" << player.getGold() << " 蛋:" << player.getEggs() << endl;

                bool result = player.battle(waveDurations[wave - 1]);

                if (result) {
                    if(wave != 4){
                        player.buyFromShop();   // 商店阶段
                        player.applyGrowth(wave); // 应用成长
                        player.nextWave(); //进入下一波次
                        cout << "\n准备进入第 " << wave+1 << " 波次..." << endl;
                        this_thread::sleep_for(chrono::seconds(1));  // 暂停1秒(C++14时间字面量)
                    }
                    else cout << "----- 战斗胜利! -----" << endl;
                } 
                else {
                    cout << "----- 战斗失败 -----" << endl;
                    break;
                }
            }
        }
};

// 静态成员初始化
GameManager* GameManager::instance = nullptr;

int main() {
    // 初始化随机数生成器
    srand(time(0));
    // 获取游戏管理器实例并启动游戏
    GameManager::getInstance()->startGame();
    return 0;
}
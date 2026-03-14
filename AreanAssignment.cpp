using namespace std;
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <vector>
#include <random>

class Monster{
    public:
        string name;
        string team;
        int health;
        int damage;
        Monster(string teamName, string startingName = "Monster", int startingHealth = 100, int startingDamage = 10) : team(teamName), name(startingName), health(startingHealth), damage(startingDamage) {}

    virtual ~Monster() {}

    virtual string OnTarget(Monster& attacker){
        this->health -= attacker.damage;
        this_thread::sleep_for(chrono::seconds(1));
        return attacker.team + " " + attacker.name + " attacks " + this->team + " " + this->name + " for " + to_string(attacker.damage) + " damage\n";
    }

    virtual string Attack(Monster& target){    
        target.health -= this->damage;
        this_thread::sleep_for(chrono::seconds(1));
        return this->team + " " + this->name + " attacks " + target.team + " " + target.name + " for " + to_string(this->damage) + " damage\n";
    }
};

class Goblin : public Monster{
    public:
        int attacks;
        
        Goblin(string teamName, int startingAttacks = 3) : Monster(teamName, "Goblin", 70, 13),  attacks(startingAttacks){}

    virtual string Attack(Monster& target) override{
        string consoleOutput;
        for (int i = 0; i < this->attacks; i++){
            target.health -= this->damage;
            consoleOutput += this->team + " " + this->name + " attacks " + target.team + " " + target.name + " for " + to_string(this->damage) + " damage\n";
        }

        this_thread::sleep_for(chrono::seconds(1));
        return consoleOutput;
    }
};
//One goblin defeats one troll, but loses to two trolls

class Troll : public Monster{
    public:
        int regeneration;

        Troll(string teamName, int regenAmt = 10) : Monster(teamName, "Troll", 100, 15), regeneration(regenAmt){}

    virtual string Heal(){
        this->health += this->regeneration;
        this_thread::sleep_for(chrono::seconds(1));
        return this->team + " " + this->name + " regenerates " + to_string(this->regeneration) + " health\n";
    }
};
//One troll defeats one orc, but loses to two orcs

class Orc : public Monster{
    public:
        int damageBlocked;
        int damageReflected;

        Orc(string teamName, int damageBlocked = 8, int damageReflected = 3) : Monster(teamName, "Orc", 70, 15), damageBlocked(damageBlocked), damageReflected(damageReflected){}
    
    virtual string OnTarget(Monster& attacker) override{
        string damageString = "";
        int damageTaken = attacker.damage - this->damageBlocked;

        if (Goblin* g = dynamic_cast<Goblin*>(&attacker))
        {
            for (int i = 0; i < g->attacks; i++)
            {
                damageString += attacker.team + " " + attacker.name + " attacks " + this->team + " " + this->name + " for " + to_string(attacker.damage) + " damage, dealing " + to_string(damageTaken) + " damage, and receiving " + to_string(this->damageReflected) + " reflected damage\n";
                attacker.health -= this->damageReflected;
                this->health -= damageTaken;
            }
        }

        else{
            damageString = attacker.team + " " + attacker.name + " attacks " + this->team + " " + this->name + " for " + to_string(attacker.damage) + " damage, dealing " + to_string(damageTaken) + " damage, and receiving " + to_string(this->damageReflected) + " reflected damage\n";
            attacker.health -= this->damageReflected; 
            this->health -= damageTaken;
        }

        if (damageTaken < 0){
            damageTaken = 0;
        }

        this_thread::sleep_for(chrono::seconds(1));
        return damageString;
    }
};
//One orc defeats one goblin, but loses to two goblins

string BattleSummary(Monster& monster1, Monster& monster2, int& turn){
        string output = "\n[ " + monster1.team + " | " + monster1.name + "(" + to_string(monster1.health) + " HP) ] vs [ " + monster2.name +"(" + to_string(monster2.health) + " HP) " + monster2.team +  "]\n\n" +
        "-----------------------------------------------------------------------------------------------------------------------\n" +
        "\nTurn " + to_string(turn) + "\n";

        return output;
};

void CheckDeath(vector<unique_ptr<Monster>>& monstersList1, vector<unique_ptr<Monster>>& monstersList2){
    if (monstersList1.back()->health <= 0 && monstersList2.back()->health <= 0)
    {
        cout << "Both " + monstersList1.back()->team + " " + monstersList1.back()->name + " and " + monstersList2.back()->team + " " + monstersList2.back()->name + " have died\n\n";
        monstersList1.pop_back();
        monstersList2.pop_back();
    }
    else if (monstersList1.back()->health <= 0)
    {
        cout << monstersList1.back()->team + " " + monstersList1.back()->name + " has died\n\n";
        monstersList1.pop_back();
    }
    else if (monstersList2.back()->health <= 0)
    {
        cout << monstersList2.back()->team + " " + monstersList2.back()->name + " has died\n\n";
        monstersList2.pop_back();
    }

    if (monstersList1.empty() && monstersList2.empty())
    {
        cout << "Battle over. Both teams have been defeated.\n";
    }
    else if (monstersList1.empty())
    {
        cout << "Battle over. " + monstersList2.back()->team + " team wins!\n";
    }
    else if (monstersList2.empty())
    {
        cout << "Battle over. " + monstersList1.back()->team + " team wins!\n";
    }
};

void Battle(vector<unique_ptr<Monster>>& monstersToBattle1, vector<unique_ptr<Monster>>& monstersToBattle2, int scenario, bool displayMonsterNames = true){
    int turn = 1;

    if (monstersToBattle1.empty() || monstersToBattle2.empty()) return;

    const string name1 = monstersToBattle1.back()->name;
    const string name2 = monstersToBattle2.back()->name;
    string battleStartOutput = "";

    if (displayMonsterNames){
        if (monstersToBattle1.size() > 1 && monstersToBattle2.size() > 1)
        {
            battleStartOutput = "\nBattle start!\nScenario " + to_string(scenario) + ": " + to_string(monstersToBattle1.size()) + " " + name1 + "s vs " + to_string(monstersToBattle2.size()) + " " + name2 + "s\n";
        }
        else if (monstersToBattle1.size() > 1)
        {
            battleStartOutput = "\nBattle start!\nScenario " + to_string(scenario) + ": " + to_string(monstersToBattle1.size()) + " " + name1 + "s vs " + to_string(monstersToBattle2.size()) + " " + name2 + "\n";
        }
        else if (monstersToBattle2.size() > 1)
        {
            battleStartOutput = "\nBattle start!\nScenario " + to_string(scenario) + ": " + to_string(monstersToBattle1.size()) + " " + name1 + " vs " + to_string(monstersToBattle2.size()) + " " + name2 + "s\n";
        }
        else
        {
            battleStartOutput = "\nBattle start!\nScenario " + to_string(scenario) + ": " + to_string(monstersToBattle1.size()) + " " + name1 + " vs " + to_string(monstersToBattle2.size()) + " " + name2 + "\n";
        }
    }
    else{
        battleStartOutput = "\nBattle start!\nScenario " + to_string(scenario) + ": " + to_string(monstersToBattle1.size()) + " monsters vs " + to_string(monstersToBattle2.size()) + " monsters\n";
    }

    cout << battleStartOutput;

    while (!monstersToBattle1.empty() && !monstersToBattle2.empty()){
        Monster& monster1 = *monstersToBattle1.back();
        Monster& monster2 = *monstersToBattle2.back();
        bool isOrc = dynamic_cast<Orc*>(&monster1) || dynamic_cast<Orc*>(&monster2);

        cout << BattleSummary(monster1, monster2, turn);

        if (isOrc){
            if (Orc* o = dynamic_cast<Orc*>(&monster1)){
                cout << o->Attack(monster2);

                if (Goblin* g = dynamic_cast<Goblin*>(&monster2))
                {
                    cout << o->OnTarget(monster2);
                }
                if (Troll* t = dynamic_cast<Troll*>(&monster2))
                {
                    cout << o->OnTarget(monster2);
                }
            }

            if (Orc* o = dynamic_cast<Orc*>(&monster2))
            {
                if (Goblin* g = dynamic_cast<Goblin*>(&monster1))
                {
                    cout << o->OnTarget(monster1);
                }
                if (Troll* t = dynamic_cast<Troll*>(&monster1))
                {
                    cout << o->OnTarget(monster1);
                }

                cout << o->Attack(monster1);
            }
        }

        else{
            if (Goblin* g = dynamic_cast<Goblin*>(&monster1)){
                cout << g->Attack(monster2);
            }
            if (Troll* t = dynamic_cast<Troll*>(&monster1)){
                cout << t->Attack(monster2);
            }
            
            if (Goblin* g = dynamic_cast<Goblin*>(&monster2))
            {
                cout << g->Attack(monster1);
            }
            if (Troll* t = dynamic_cast<Troll*>(&monster2))
            {
                cout << t->Attack(monster1);
            }
        }

        if (Troll* trollPtr = dynamic_cast<Troll*>(&monster1)){
            if (trollPtr->health > 0){
                cout << trollPtr->Heal();
            }
        }
        if (Troll* trollPtr = dynamic_cast<Troll*>(&monster2)){
            if (trollPtr->health > 0){
                cout << trollPtr->Heal();
            }
        }

        turn++;
        CheckDeath(monstersToBattle1, monstersToBattle2);
    }
}

int main()
{
    vector<unique_ptr<Monster>> team1;
    vector<unique_ptr<Monster>> team2;

    //Scenario 1: One Goblin vs One Troll
    Goblin* goblin1 = new Goblin("Red");
    team1.push_back(unique_ptr<Monster>(goblin1));
    Troll* troll1 = new Troll("Blue");
    team2.push_back(unique_ptr<Monster>(troll1));
    Battle(team1, team2, 1);
    team1.clear();
    team2.clear();
    this_thread::sleep_for(chrono::seconds(3));

    //Scenario 2: One Goblin vs Two Trolls
    Goblin* goblin2 = new Goblin("Red");
    team1.push_back(unique_ptr<Monster>(goblin2));
    Troll* troll2 = new Troll("Blue");
    Troll* troll3 = new Troll("Blue");
    team2.push_back(unique_ptr<Monster>(troll2));
    team2.push_back(unique_ptr<Monster>(troll3));
    Battle(team1, team2, 2);
    team1.clear();
    team2.clear();
    this_thread::sleep_for(chrono::seconds(3));

    //Scenario 3: One Troll vs One Orc
    Troll* troll4 = new Troll("Red");
    team1.push_back(unique_ptr<Monster>(troll4));
    Orc* orc1 = new Orc("Blue");
    team2.push_back(unique_ptr<Monster>(orc1));
    Battle(team1, team2, 3);
    team1.clear();
    team2.clear();
    this_thread::sleep_for(chrono::seconds(3));
    
    //Scenario 4: One Troll vs Two Orcs
    Troll* troll5 = new Troll("Red");
    team1.push_back(unique_ptr<Monster>(troll5));
    Orc* orc2 = new Orc("Blue");
    Orc* orc3 = new Orc("Blue");
    team2.push_back(unique_ptr<Monster>(orc2));
    team2.push_back(unique_ptr<Monster>(orc3));
    Battle(team1, team2, 4);
    team1.clear();
    team2.clear();
    this_thread::sleep_for(chrono::seconds(3));

    //Scenario 5: One Orc vs One Goblin
    Orc* orc4 = new Orc("Red");
    team1.push_back(unique_ptr<Monster>(orc4));
    Goblin* goblin3 = new Goblin("Blue");
    team2.push_back(unique_ptr<Monster>(goblin3));
    Battle(team1, team2, 5);
    team1.clear();
    team2.clear();
    this_thread::sleep_for(chrono::seconds(3));

    //Scenario 6: One Orc vs Two Goblins
    Orc* orc5 = new Orc("Red");
    team1.push_back(unique_ptr<Monster>(orc5));
    Goblin* goblin4 = new Goblin("Blue");
    Goblin* goblin5 = new Goblin("Blue");
    team2.push_back(unique_ptr<Monster>(goblin4));
    team2.push_back(unique_ptr<Monster>(goblin5));
    Battle(team1, team2, 6);
    team1.clear();
    team2.clear();
    this_thread::sleep_for(chrono::seconds(3));

    //Scenario 7: Four random monsters on each team
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 3);

    for (int i = 0; i < 4; i++){
        int randomNum1 = dis(gen);
        int randomNum2 = dis(gen);
        switch (randomNum1)
        {
        case 1:
            team1.push_back(unique_ptr<Monster>(new Goblin("Red")));
            break;
        case 2:
            team1.push_back(unique_ptr<Monster>(new Troll("Red")));
            break;
        case 3:
            team1.push_back(unique_ptr<Monster>(new Orc("Red")));
            break;
        default:
            break;
        }

        switch (randomNum2)
        {
        case 1:
            team2.push_back(unique_ptr<Monster>(new Goblin("Blue")));
            break;
        case 2:
            team2.push_back(unique_ptr<Monster>(new Troll("Blue")));
            break;
        case 3:
            team2.push_back(unique_ptr<Monster>(new Orc("Blue")));
            break;
        
        default:
            break;
        }
    }
    Battle(team1, team2, 7, false);
    team1.clear();
    team2.clear();
    this_thread::sleep_for(chrono::seconds(3));

    return 0;
}
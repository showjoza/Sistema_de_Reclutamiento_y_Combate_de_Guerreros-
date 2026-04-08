#include "Warrior.h"
#include <sstream>
#include <iostream>
using namespace EIF201;

int Warrior::clampRange(int value, int min, int max) {
	if (value < min) {
		return min;
	}
	if (value > max) {
		return max;
	}
	return value;
}

bool Warrior::isValidClass(std::string cls) {
	return cls == "Tank" || cls == "Assasin"
		|| cls == "Mage" || cls == "Support";

}

Warrior::Warrior(std::string name, std::string combatClass,
	int attack, int defense, int health, int maxSkills)
	: name(name.empty() ? "Unknown" : name), combatClass(isValidClass(combatClass) ? combatClass : "Support"),
	attack(clampRange(attack, 1, 100)), defense(clampRange(defense, 1, 100)), 
	health(clampRange(health, 1, 100)), 
	skillCount(0), 
	maxSkills(maxSkills > 0 ? maxSkills : 3) {

	skills = new Skill * [maxSkills];
	for (int i = 0; i < maxSkills; i++) {
		skills[i] = nullptr;
	}
}
Warrior::~Warrior() {
	for (int i = 0; i < maxSkills; i++) {
		delete skills[i];
		skills[i] = nullptr;
	  }
	delete skills;
	skills = nullptr;
}

bool Warrior::learnSkill(std::string name, std::string type, int power, int cost) {
	if (skillCount >= maxSkills) {
		return false;
	}
	for (int i = 0; i < skillCount; i++) {
		if (skills[i] != nullptr && skills[i]->getName() == name) {
			return false;
		}
	}
		skills[skillCount] = new Skill(name, type, power, cost);
		skillCount++;
	
	
		return true;
	}


bool Warrior::hasSkill(std::string name) const {
	for (int i = 0; i < skillCount; i++) {
		if (skills[i] != nullptr && skills[i]->getName() == name) {
			return true;
		}
	}
		return false;

}

int Warrior::totalSkillEffect() const {
	int sum = 0;
	for (int i = 0; i < skillCount; i++) {
		sum += skills[i]->calculateEffect();
	}
	return sum;
}

int Warrior::calculatePower() const {

	return (attack * 2) + defense + (health / 10) + totalSkillEffect();

	return 0;
}

std::string Warrior::getName() const { return name; }
std::string Warrior::getCombatClass() const {
	return combatClass;
}
int Warrior::getAttack() const { return attack; }
int Warrior::getDefense() const { return defense; }
int Warrior::getHealth() const { return health; }
int Warrior::getSkillCount() const { return skillCount; }

std::string Warrior::toString() const {
	std::ostringstream oss;
	oss << "[" << combatClass << "] " << name
	<< " | ATK:" << attack << " DEF:" << defense
		<< " HP:" << health << " | Skills:" << skillCount << "/" << maxSkills
		<< " | Power:" << calculatePower();
	return oss.str();
	}

void Warrior::showSkills() const {
	std::cout << "  Skills of " << name
		<< ":" << std::endl;
	for (int i = 0; i < skillCount; i++) {
		std::cout << "      - "
			<< skills[i]->toString()
			<< std::endl;
	}
}
bool Warrior::forgetSkill(std::string name) {
	for (int i = 0; i < skillCount; i++) {
		if (skills[i] != nullptr && skills[i]->getName() == name) {
			delete skills[i];

			for (int j = i; j < skillCount - 1; j++) {
				skills[j] = skills[j + 1];
			}
			skills[skillCount - 1] = nullptr;
			skillCount--;

			return true;
		}
	}
	return false;
}
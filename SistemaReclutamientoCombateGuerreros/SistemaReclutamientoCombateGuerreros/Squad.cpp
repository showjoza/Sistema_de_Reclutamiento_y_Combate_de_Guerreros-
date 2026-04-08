#include "Squad.h"
#include <iostream>
using namespace EIF201;

Squad::Squad(std::string name, int capacity) : name(name), capacity(capacity), count(0) {

	warriors = new Warrior * [capacity];
	for (int i = 0; i < capacity; i++) {
		warriors[i] = nullptr;
	}
}


Squad::~Squad() {
	for (int i = 0; i < count; i++) {
		delete warriors[i];
		warriors[i] = nullptr;
}
	delete[] warriors;
	warriors = nullptr;
}
Warrior* Squad::recruit(std::string name, std::string cls, int atk, int def, int hp, int maxSkills) {
	if (count >= capacity) {
		int newCapacity = capacity * 2;

		Warrior** newWarriors = new Warrior * [newCapacity];

		for (int i = 0; i < count; i++) {
			newWarriors[i] = warriors[i];
		}
		for (int i = count; i < newCapacity; i++) {
			newWarriors[i] = nullptr;
		}

		delete[] warriors;
		warriors = newWarriors;
		capacity = newCapacity;

	}
	Warrior* newWarrior = new Warrior(name, cls, atk, def, hp, maxSkills);
	warriors[count] = newWarrior;
	count++;

	return newWarrior;
}

bool Squad::dismiss(std::string name) {
	int position = -1;

	for (int i = 0; i < count; i++) {
		if (warriors[i] != nullptr && warriors[i]->getName() == name) {
			position = i;
			break;
		}
	}

	if (position == -1) {
		return false;
	}

	delete warriors[position];
	warriors[position] = nullptr;

	for (int i = position; i < count - 1; i++) {
		warriors[i] = warriors[i + 1];
	}

	warriors[count - 1] = nullptr;
	count--;

	return true;
}
int Squad::totalPower() const {
	int suma = 0;
	for (int i = 0; i < count; i++) {

		if (warriors[i] != nullptr) {
			int power = warriors[i]->calculatePower();
			if (power > 0) {
				suma += power;
			}
		}
	}
		return suma;
}

void Squad::showSquad() const {
	std::cout << "===" << name << "===" << std::endl;
	for (int i = 0; i < count; i++) {
		if (warriors[i] != nullptr) {
			std::cout << warriors[i]->toString() << std::endl;
			std::cout << "====================================" << std::endl;
		}
	}

			std::cout << "Total Power: " << totalPower() << std::endl;

}

int Squad::getCount() const {
	return count;
}

std::string Squad::getName() const {
	return name;
}


Warrior** Squad::getByClass(std::string cls, int& resultCount) const {
	resultCount = 0;
	for (int i = 0; i < count; i++) {
		if (warriors[i] != nullptr && warriors[i]->getCombatClass() == cls) { 
			resultCount++;
		}
	}
	if (resultCount == 0) {
		return nullptr;
	}

	Warrior** result = new Warrior * [resultCount];
	int j = 0;

	for (int i = 0; i < count; i++) {
		if (warriors[i] != nullptr && warriors[i]->getCombatClass() == cls) {
			result[j] = warriors[i];
			j++;
		}
	}
	return result;
}

void Squad::sortByPower() {
	for (int i = 0; i < count - 1; i++) {
		for (int j = i + 1; j < count; j++) {
			if (warriors[i] != nullptr && warriors[j] != nullptr) {
				if (warriors[i]->calculatePower() < warriors[j]->calculatePower()) {
					Warrior* temp = warriors[i];
					warriors[i] = warriors[j];
					warriors[j] = temp;
				}
			}
		}
	}
}
std::string Squad::simulateBattle(const Squad& enemy) const {
	int Power = totalPower();
	int enemyPower = enemy.totalPower();
	std::string result = "";

	if (Power > enemyPower) {
		result = "Victory for " + name;
	}
	else if (Power < enemyPower) {
		result = "Victory for " + enemy.getName();
	}
	else {
		result = "Draw";
	}
	std::string summary =
		"=== Battle Result ===\n" +
		name + " Power: " + std::to_string(Power) + "\n" +
		enemy.getName() + " Power: " + std::to_string(enemyPower) + "\n" +
		"Result: " + result;

	return summary;
}
bool Squad::transferWarrior(std::string name, Squad& target) {
	int position = -1;

	for (int i = 0; i < count; i++) {
		if (warriors[i] != nullptr && warriors[i]->getName() == name) {
			position = i;
			break;
		}
	}
	if (position == -1) {
		return false;
	}
	Warrior* movedWarrior = warriors[position];

	for (int i = position; i < count - 1; i++) {
		warriors[i] = warriors[i + 1];
	}
	warriors[count - 1] = nullptr;
	count--;

	if (target.count >= target.capacity) {
		int newCapacity = target.capacity * 2;

		Warrior** newArray = new Warrior * [newCapacity];

		for (int i = 0; i < target.count; i++) {
			newArray[i] = target.warriors[i];
		}
		for (int i = target.count; i < newCapacity; i++) {
			newArray[i] = nullptr;
		}

		delete[] target.warriors;
		target.warriors = newArray;
		target.capacity = newCapacity;
	}
	target.warriors[target.count] = movedWarrior;
	target.count++;

	return true;
}
std::string Squad::detailBattle(const Squad& enemy) const {
	int Count = count;
	int enemyCount = enemy.count;

	Warrior** thisMine = new Warrior * [count];
	Warrior** myEnemies = new Warrior * [enemyCount];

	for (int i = 0; i < Count; i++) {
		thisMine[i] = warriors[i];
	}
	for (int i = 0; i < enemyCount; i++) {
		myEnemies[i] = enemy.warriors[i];
	}
	for (int i = 0; i < Count - 1; i++) {
		for (int j = i + 1; j < Count; j++) {
			if (thisMine[i]->calculatePower() < thisMine[j]->calculatePower()) {
				Warrior* temp = thisMine[i];
				thisMine[i] = thisMine[j];
				thisMine[j] = temp;
			}
		}

	}
	for (int i = 0; i < enemyCount - 1; i++) {
		for (int j = i + 1; j < enemyCount; j++) {
			if (myEnemies[i]->calculatePower() < myEnemies[j]->calculatePower()) {
				Warrior* temp = myEnemies[i];
				myEnemies[i] = myEnemies[j];
				myEnemies[j] = temp;
			}
		}
	}

	int rounds = (Count < enemyCount) ? Count : enemyCount;
	int winsMine = 0;
	int winsEnemy = 0;

	std::string report = "--- Detail Battle --- \n";

	for (int i = 0; i < rounds; i++) {
		int Power = thisMine[i]->calculatePower();
		int enemyPower = myEnemies[i]->calculatePower();

		report += thisMine[i]->getName() + " (" + std::to_string(Power) + ") vs ";
		report += myEnemies[i]->getName() + " (" + std::to_string(enemyPower) + ") -> ";

		if (Power > enemyPower) {
			report += "WINNER: " + thisMine[i]->getName() + " \n";
			winsMine++;
		}
		else if (Power < enemyPower) {
			report += "WINNER: " + myEnemies[i]->getName() + "\n";
			winsEnemy++;
		}
		else {
			report += "Draw \n";
		}
	}

	if (winsMine > winsEnemy) {
		report += "Final Result: Victory for " + name;
	}
	else if (winsMine < winsEnemy) {
		report += "Final Result: Victory for " + enemy.getName();

	}
	else {
		report += "Final Result: Draw";
	}
	delete[] thisMine;
	delete[] myEnemies;


	return report;
}
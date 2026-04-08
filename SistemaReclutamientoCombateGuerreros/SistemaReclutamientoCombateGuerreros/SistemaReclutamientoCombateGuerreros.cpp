
#include <iostream>
#include "Squad.h"
using namespace EIF201;

int main()
{
	Squad squad1("Heroes", 3);

	Warrior* w1 = squad1.recruit("Ares", "Tank", 20, 15, 120, 4);
	Warrior* w2 = squad1.recruit("Luna", "Mage", 25, 8, 90, 4);
	Warrior* w3 = squad1.recruit("Riven", "Assassin", 28, 6, 80, 4);
	Warrior* w4 = squad1.recruit("Drake", "Knight", 22, 14, 110, 4);
	Warrior* w5 = squad1.recruit("Iris", "Archer", 24, 9, 85, 4);


	w1->learnSkill("Shield Bash", "Physical", 30, 10);
	w1->learnSkill("Iron Wall", "Magical", 20, 8);

	w2->learnSkill("Fireball", "Magical", 40, 15);
	w2->learnSkill("Ice Lance", "Physical", 35, 12);

	w3->learnSkill("Shadow Strike", "Physical", 45, 14);
	w3->learnSkill("Poison cloud", "Magical", 25, 10);

	std::cout << "===== SQUAD 1 =====" << std::endl;
	squad1.showSquad();

	std::cout << " \n===== SKILLS OF LUNA =====" << std::endl;
	std::cout << w2->toString() << std::endl;
	w2->showSkills();

	std::cout << " \n===== SORTED BY POWER =====" << std::endl;
	squad1.sortByPower();
	squad1.showSquad();

	int resultCount = 0;
	Warrior** mages = squad1.getByClass("Mage", resultCount);

	std::cout << " \n===== FILTER BY CLASS: Mage =====" << std::endl;
	if (mages != nullptr) {
		for (int i = 0; i < resultCount; i++) {
			std::cout << mages[i]->toString() << std::endl;
		}
		delete[] mages;
		mages = nullptr;
	}
	else {
		std::cout << "No warriors found for that class." << std::endl;

	}

	std::cout << " \n===== DISMISS LUNA =====" << std::endl;
	if (squad1.dismiss("Luna")) {
		std::cout << "Warrior dismissed successfully." << std::endl;
	}
	else {
		std::cout << "Warrior not found." << std::endl;
	}
	std::cout << "\n==== UPDATED SQUAD 1 =====" << std::endl;
	squad1.showSquad();

	Squad squad2("Villains", 3);

	Warrior* e1 = squad2.recruit("Kratos", "Tank", 23, 16, 130, 4);
	Warrior* e2 = squad2.recruit("Morgana", "Mage", 27, 7, 85, 4);
	Warrior* e3 = squad2.recruit("Vex", "Assassin", 30, 5, 75, 4);

	e1->learnSkill("Crush", "Physical", 35, 11);
	e1->learnSkill("Earth Slam", "Magical", 28, 9);

	e2->learnSkill("Dark Flame", "Magical", 42, 14);
	e2->learnSkill("Curse", "Physical", 30, 10);

	e3->learnSkill("Backstab", "Physical", 48, 15);
	e3->learnSkill("Night Blade", "Magical", 29, 11);

	std::cout << "\n==== SQUAD 2 =====" << std::endl;
	squad2.showSquad();

	std::cout << " \n====== BATTLE =====" << std::endl;
	std::cout << squad1.simulateBattle(squad2) << std::endl;

	std::cout << " \n====== DISMISS NON-EXISTENT WARRIOR =====" << std::endl;
	if (squad1.dismiss("Zeus")) {
		std::cout << "Warrior dismissed." << std::endl;
	}
	else {
		std::cout << "dismiss returned false correctly." << std::endl;
	}
	return 0;
}

		
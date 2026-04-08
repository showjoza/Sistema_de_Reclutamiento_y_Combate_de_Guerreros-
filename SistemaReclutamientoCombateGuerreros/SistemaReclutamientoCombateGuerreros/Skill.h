#include <string>
#ifndef SKILL_H
#define SKILL_H

namespace EIF201 {
	class Skill
	{
	private:
		std::string name;
		std::string damageType;
		int power;
		int energyCost;

		int clampRange(int value, int min, int max);
		bool isValidType(std::string tipo);

	public:

		Skill(std::string name, std::string TypeOfDamage, int power, int energyCost);
		~Skill();

		std::string getName() const;
		std::string getDamageType() const;
		int getPower() const;
		int getEnergyCost() const;

		int calculateEffect() const;
		std::string toString() const;
	};
}



#endif

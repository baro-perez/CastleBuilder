#include "UserProfile.h"
#include "GameConstants.h"

void UserProfile::GainCoins(int c)
{
	coins += c;
}

void UserProfile::GainExp(int e)
{
	exp += e;

	while (exp >= GameConstants::MaxExp)
	{
		++level;
		exp -= GameConstants::MaxExp;
	}
}

void UserProfile::GainHappiness(int h)
{
	happiness += h;
}

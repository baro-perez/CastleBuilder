#pragma once

class GameState
{
public:
	inline int GetCoins() const { return coins; }
	inline int GetHapiness() const { return hapiness; }
	inline int GetExp() const { return exp; }

private:
	int coins = 100;
	int hapiness = 65;
	int exp = 300;
};
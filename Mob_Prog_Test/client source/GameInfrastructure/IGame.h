#pragma once

class IGame
{
public:
	virtual void Update(float dTime) = 0;
	virtual void Render() = 0;
};
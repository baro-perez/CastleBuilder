#pragma once
#include "Renderer.h"
#include "Input.h"

class IGame
{
public:
	virtual void Update() = 0;
	virtual void Render() = 0;
};
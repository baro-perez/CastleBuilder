#pragma once
#include <GameInfrastructure/Renderer.h>

class IGameController
{
public:
	inline bool GetEnabled() { return enabled; }
	inline virtual void SetEnabled(bool e) { enabled = e; }

	inline void Draw(Renderer& renderer)
	{
		if (enabled)
		{
			DrawImpl(renderer);
		}
	}

	inline void Update(float dTime, bool inputBlockedByUi)
	{
		if (enabled)
		{
			UpdateImpl(dTime, inputBlockedByUi);
		}
	}

protected:
	virtual void UpdateImpl(float dTime, bool inputBlockedByUi)=0;
	virtual void DrawImpl(Renderer& renderer){}

private:
	bool enabled;
};
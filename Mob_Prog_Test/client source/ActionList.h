#pragma once

#include <functional>
#include <vector>

class ActionList
{
public:

	inline void Add(std::function<void()> f)
	{
		tasks.push_back(f);
	}

	inline void Consume()
	{
		Run();
		tasks.clear();
	}

	inline void Run()
	{
		for (auto& task : tasks)
		{
			task();
		}
	}

private:
	std::vector<std::function<void()>> tasks;
};

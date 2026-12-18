#pragma once
#include <functional>
#include <unordered_map>
#include <iostream>

typedef size_t EventSubscriptionId;

template<typename... Args>
class Event
{
public:
	using Callback = std::function<void(Args...)>;

	EventSubscriptionId Subscribe(Callback callback)
	{
		const auto id = nextId++;
		callbacks[id] = std::move(callback);
		return id;
	}

	void Unsubscribe(EventSubscriptionId id)
	{
		callbacks.erase(id);
	}

	void Invoke(Args... args)
	{
		// Copy to allow subscribers to unsubscribe while the event is being invoked.
		std::unordered_map<EventSubscriptionId, Callback> callers = callbacks;

		for (auto& [id, callback] : callers)
		{
			if (callbacks.find(id) != callbacks.end())
			{
				callback(args...);
			}
		}
	}

private:
	std::unordered_map<EventSubscriptionId, Callback> callbacks;
	EventSubscriptionId nextId = 1;
};

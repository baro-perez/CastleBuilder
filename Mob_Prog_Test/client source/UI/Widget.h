#pragma once
#include <SDL.h>
#include <vector>
#include <GameInfrastructure/Input.h>
#include <GameInfrastructure/Renderer.h>

enum class HAlign { Left, Center, Right };
enum class VAlign { Top, Center, Bottom };

// Base widget: position is described relative to the parent (alignment + offset),
// so the layout adapts when the window is resized.
class Widget
{
public:
	HAlign hAlign = HAlign::Left;
	VAlign vAlign = VAlign::Top;

	SDL_FPoint offsetBegin{ 0, 0 };
	SDL_FPoint offsetEnd { 0, 0 };
	SDL_FPoint size{ 0, 0 };

	bool expandWidth = false;
	bool expandHeight = false;

	bool visible = true;
	bool blocksInput = false;
	SDL_FRect rect{ 0, 0, 0, 0 };

	virtual ~Widget() = default;

	template <typename T, typename... Args>
	T* Add(Args&&... args);
	bool Remove(Widget* widget);

	// Set position according to parent
	virtual void Layout(const SDL_FRect& parent);

	// Returns true when the Widget blocks the mouse input
	virtual bool Update(float dTime, const Input& input, bool inputBlocked);

	virtual void Draw(Renderer& renderer);

	virtual bool Contains(SDL_FPoint p) const;

protected:
	std::vector<std::unique_ptr<Widget>> children;
};

template<typename T, typename ...Args>
inline T* Widget::Add(Args && ...args)
{
	auto child = std::make_unique<T>(std::forward<Args>(args)...);
	T* raw = child.get();
	children.push_back(std::move(child));
	return raw;
}
#pragma once
#include "Widget.h"
#include "Panel.h"
#include <utility>

template <typename T>
class ModalWindow : public Panel
{
public:
    template <typename... Args>
    ModalWindow(Args&&... args);

    T* GetChild() const { return child; }

private:
    T* child = nullptr;
};

template <typename T>
template <typename... Args>
ModalWindow<T>::ModalWindow(Args&&... args)
{
    expandWidth = true;
    expandHeight = true;
    blocksInput = true;
    color = { 0, 0, 0, 64 };
    child = Add<T>(std::forward<Args>(args)...);
}
#pragma once
#include <string_view>
enum class FengShuiElement {
	None = 0,
	Wood,
	Fire,
	Earth,
	Metal,
	Water,
};

inline std::string_view GetElementName(FengShuiElement element) {
	switch (element) {
	case FengShuiElement::Wood:  return "Wood";
	case FengShuiElement::Fire:  return "Fire";
	case FengShuiElement::Earth: return "Earth";
	case FengShuiElement::Metal: return "Metal";
	case FengShuiElement::Water: return "Water";
	default:                     return "None";
	}
}
enum class CellType {
	None,
	Window,
	Door,
};
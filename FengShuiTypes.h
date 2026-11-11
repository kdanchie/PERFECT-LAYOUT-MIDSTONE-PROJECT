#pragma once
enum class FengShuiElement {
	None,
	Wood,
	Fire,
	Earth,
	Metal,
	Water,
};

struct FurnitureData {
	FengShuiElement Element;
	//bool IsSharp;
	// ... other restrictions
};
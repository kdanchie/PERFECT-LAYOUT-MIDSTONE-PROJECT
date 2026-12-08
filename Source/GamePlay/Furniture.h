#pragma once
#include "raylib.h"
#include "FengShuiTypes.h"
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <cmath>

enum Category {
	Rest,
	Storage,
	Plant,
	Electric
};

const std::vector<std::string_view> CategoryNames = { "Rest", "Storage", "Plant", "Electric" };

class Furniture {
public:
	FengShuiElement element = FengShuiElement::None; // Replace the original Attribute
	Category category = Category::Rest;
	int rotationAngle = 0;
	Ray orentation{};
	float rotation = 0.0f;
	Texture2D furnitureTexture{};
	Rectangle object{};
	Rectangle hitbox{};
	int points = 0;
	int baseValues[4] = { 100, 75, 25, 50 };
	

	Furniture() = default;

	Furniture(FengShuiElement element, Category category, float posX, float posY, float width, float height)
		: element(element), category(category), object({ posX, posY, width, height }) {

		hitbox = { posX - (width / 12), posY - (height / 12), object.width + 10, object.height + 10 };
		points = baseValues[category];

	}
	~Furniture() = default;

	std::string_view GetElementNameStr() const {
		return GetElementName(element);
	}

	std::string_view GetCatName(Category category) const {
		return CategoryNames[(int)category];
	}

	void ScreenLimit(int screenlimit) {


		//stops the box from moving off screen
		if ((object.x + object.width) >= GetScreenWidth())object.x = GetScreenWidth() - object.width;
		else if (object.x <= 0) object.x = 0;

		if ((object.y + object.height) >= GetScreenHeight()) object.y = GetScreenHeight() - object.height;
		else if (object.y <= screenlimit) object.y = (float)screenlimit;


		//same for the hitbox
		if ((hitbox.x + hitbox.width) >= GetScreenWidth())hitbox.x = GetScreenWidth() - hitbox.width;
		else if (hitbox.x <= 0) hitbox.x = 0;

		if ((hitbox.y + hitbox.height) >= GetScreenHeight()) hitbox.y = GetScreenHeight() - hitbox.height;
		else if (hitbox.y <= screenlimit) hitbox.y = (float)screenlimit;


	}

	const void AddPoints(int plusPoints) {
		points += plusPoints;
	}

	// Updates the Ray position and direction based on the furniture rotation
	void updateRay()
	{
		float angleInRad = rotationAngle * DEG2RAD;

		orentation.position = { object.x, object.y, 0.0f };

		orentation.direction = { sinf(angleInRad), -cosf(angleInRad), 0.0f };
	}


	// Draw the Ray for debugging purposes
	void drawRay()
	{
		Vector2 start = {
			orentation.position.x,
			orentation.position.y
		};

		Vector2 end = {
			start.x + orentation.direction.x * 1000.0f,
			start.y + orentation.direction.y * 1000.0f
		};
		DrawLineEx(start, end, 2.0f, RED);
	}
};

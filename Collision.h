#pragma once
#include "raylib.h"
#include "Furniture.h"
#include <iostream>
#include <string>

namespace COLLISION {

	bool detection(const Furniture& a, const Furniture& b) {
		return CheckCollisionRecs(a.hitbox, b.hitbox);

	}

	void info(const Furniture& a, const Furniture& b, int screenLimit) {
		std::to_string(a.attribute);
		

		if (CheckCollisionRecs(a.hitbox, b.hitbox)) {

			DrawText("collided with", GetScreenWidth() / 2 - MeasureText("collided with", 20) / 2, screenLimit / 2 - 10, 20, BLACK);
			DrawText(a.attText, (GetScreenWidth() / 2 - 150), screenLimit / 2 - 10, 20, BLACK);
			DrawText(b.attText, (GetScreenWidth() / 2 + 100), screenLimit / 2 - 10, 20, BLACK);
		}

	}















}
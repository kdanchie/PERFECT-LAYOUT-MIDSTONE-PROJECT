#pragma once
#include "raylib.h"
#include "Furniture.h"
#include <string>

namespace COLLISION {


	bool detection(const Furniture& a, const Furniture& b);
	// Calculates the relationship points between two furniture objects.
	int relationshipPoints(const Furniture& a, const Furniture& b);
	void info(const Furniture& a, const Furniture& b, int screenLimit);
	void updatePoints(Furniture& a, const Furniture& b);
	int fireUpdate(const Furniture& a, const Furniture& b);
	int woodUpdate(const Furniture& a, const Furniture& b);
	int metalUpdate(const Furniture& a, const Furniture& b);
	int waterUpdate(const Furniture& a, const Furniture& b);
	int earthUpdate(const Furniture& a, const Furniture& b);
	int FinalPoints(std::vector<Furniture> levelItems);
}

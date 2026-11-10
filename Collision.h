#pragma once
#include "raylib.h"
#include "Furniture.h"
#include <string>

namespace COLLISION {
	bool detection(const Furniture& a, const Furniture& b);
	void info(const Furniture& a, const Furniture& b, int screenLimit);
}

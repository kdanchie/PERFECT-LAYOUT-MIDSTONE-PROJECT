#include "Collision.h"
#include <iostream>

namespace COLLISION {

	bool detection(const Furniture& a, const Furniture& b) {
		return CheckCollisionRecs(a.hitbox, b.hitbox);

	}

	int relationshipPoints(const Furniture& a, const Furniture& b) {
		// Checks which Feng Shui element the first furniture object belongs to.
		switch (a.element) {
		case FengShuiElement::Fire:  return fireUpdate(a, b);
		case FengShuiElement::Wood:  return woodUpdate(a, b);
		case FengShuiElement::Metal: return metalUpdate(a, b);
		case FengShuiElement::Water: return waterUpdate(a, b);
		case FengShuiElement::Earth: return earthUpdate(a, b);
		default: return 0;
		}
	}

	void info(const Furniture& a, const Furniture& b, int screenLimit) {
		if (CheckCollisionRecs(a.hitbox, b.hitbox)) {

			DrawText(TextFormat("%s %s collided with %s %s", 
				a.GetCatName(a.category).data(), a.GetElementNameStr().data(), b.GetCatName(b.category).data(), b.GetElementNameStr().data()),
				GetScreenWidth() / 2 - MeasureText("blank blank collided with blank blank", 20) / 2, screenLimit / 2 - 10, 20, BLACK);

		}
	}

	void updatePoints(Furniture& a, const Furniture& b) {
		if (CheckCollisionRecs(a.hitbox, b.hitbox)) {
			switch (a.element) {
			case FengShuiElement::Fire:
				a.AddPoints(fireUpdate(a, b));
				break;
			case FengShuiElement::Wood:
				a.AddPoints(woodUpdate(a, b));
				break;
			case FengShuiElement::Metal:
				a.AddPoints(metalUpdate(a, b));
				break;
			case FengShuiElement::Water:
				a.AddPoints(waterUpdate(a, b));
				break;
			case FengShuiElement::Earth:
				a.AddPoints(earthUpdate(a, b));
				break;
			}

		}
	}

	int fireUpdate(const Furniture& a, const Furniture& b){
		switch (b.element) {

			case FengShuiElement::Earth:
			case FengShuiElement::Wood:
				return 100;
		
			case FengShuiElement::Water:
			case FengShuiElement::Metal:
				return -50;
		default:
			return a.points;
		}
	}
	int woodUpdate(const Furniture& a, const Furniture& b){
		switch (b.element) {

		case FengShuiElement::Fire:
		case FengShuiElement::Water:
			return 100;

		case FengShuiElement::Earth:
		case FengShuiElement::Metal:
			return -50;
		default:
			return a.points;
		}
	}

	int metalUpdate(const Furniture& a, const Furniture& b){
		switch (b.element) {

		case FengShuiElement::Earth:
		case FengShuiElement::Water:
			return 100;

		case FengShuiElement::Fire:
		case FengShuiElement::Wood:
			return -50;
		default:
			return a.points;
		}
	}

	int waterUpdate(const Furniture& a, const Furniture& b){
		switch (b.element) {

		case FengShuiElement::Metal:
		case FengShuiElement::Wood:
			return 100;

		case FengShuiElement::Earth:
		case FengShuiElement::Fire:
			return -50;
		default:
			return a.points;
		}
	}

	int earthUpdate(const Furniture& a, const Furniture& b){
		switch (b.element) {

		case FengShuiElement::Metal:
		case FengShuiElement::Earth:
			return 100;

		case FengShuiElement::Water:
		case FengShuiElement::Wood:
			return -50;
		default:
			return a.points;
		}
	}




	int FinalPoints(std::vector<Furniture> levelItems){
		int points = 0;

		for (int i = 0; i < levelItems.size(); i++) {
			points += levelItems[i].points;
		}
		
		
		return points;
	}
}
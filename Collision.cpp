#include "Collision.h"
#include <iostream>

namespace COLLISION {

	bool detection(const Furniture& a, const Furniture& b) {
		return CheckCollisionRecs(a.hitbox, b.hitbox);

	}

	void info(const Furniture& a, const Furniture& b, int screenLimit) {
		if (CheckCollisionRecs(a.hitbox, b.hitbox)) {

			DrawText(TextFormat("%s %s collided with %s %s", 
				a.GetCatName(a.category).data(), a.GetElementNameStr().data(), b.GetCatName(b.category).data(), b.GetElementNameStr().data()),
				GetScreenWidth() / 2 - MeasureText("blank blank collided with blank blank", 20) / 2, screenLimit / 2 - 10, 20, BLACK);

		}
	}

	void updatePoints(const Furniture& a, const Furniture& b) {
		//if (CheckCollisionRecs(a.hitbox, b.hitbox)) {
		//	switch(a.attribute)
		//		case 1:
		//	//	a.AddPoints(fireUpdate(a, b));
		//
		//
		//
		//
		//
		//}
	}
	int fireUpdate(const Furniture& a, const Furniture& b){
		switch (b.element) {
		case FengShuiElement::Earth:
			return 100;

		default:
			return 0;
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
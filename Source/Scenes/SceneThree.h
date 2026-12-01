#pragma once
#include "Scene.h"
#include "Furniture.h"
#include "Collision.h"

class SceneThree : public Scene {


public:
	Rectangle boxA, boxB, hitboxB;
	int screenUpperLimit = 40;
	bool collision = false;
	Furniture newBox = Furniture(FengShuiElement::Fire, Category::Storage, GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60);
	Furniture staticBox = Furniture(FengShuiElement::Water, Category::Rest, GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60);
	int totalPoints;

	SceneThree() {
		boxA = { 10, GetScreenHeight() / 2.0f - 50, 200, 100 };
		boxB = { GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60 };
		hitboxB = { GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, boxB.width + 15, boxB.height + 15 };
	};
	~SceneThree() = default;

	std::string_view get_name() const override { return "Scene Three"; }

	void resize(int width, int height) override {}
	void update(float time, float dt) override {


		newBox.object.x = GetMouseX() - newBox.object.width / 2;
		newBox.object.y = GetMouseY() - newBox.object.height / 2;
		newBox.hitbox.x = GetMouseX() - newBox.hitbox.width / 2;
		newBox.hitbox.y = GetMouseY() - newBox.hitbox.height / 2;

		newBox.ScreenLimit(screenUpperLimit);
		staticBox.ScreenLimit(screenUpperLimit);

		std::vector<Furniture> PlacedFurniture;
		PlacedFurniture.push_back(newBox);
		PlacedFurniture.push_back(staticBox);

		COLLISION::info(newBox, staticBox, screenUpperLimit);

		
		totalPoints = COLLISION::FinalPoints(PlacedFurniture);
			

	}
	void render() override
	{
		ClearBackground(RAYWHITE);


		DrawText("Welcome to Perfect Layout!", 200, 200, 20, LIGHTGRAY);
		DrawRectangleRec(staticBox.object, GOLD);
		DrawRectangleLinesEx(staticBox.hitbox, 1, GOLD);

		DrawRectangleRec(newBox.object, BLUE);
		DrawRectangleLinesEx(newBox.hitbox, 1, BLUE);

		if (IsKeyPressed(KEY_SPACE)) {
			DrawText(TextFormat("The point total is %d", totalPoints), GetScreenWidth() / 2 - MeasureText("the point total is num", 20) / 2, screenUpperLimit / 2 + 30, 20, BLACK);
		}

		//if (collision)
		//{

		//	// Draw collision message
		//	DrawText("COLLISION!", GetScreenWidth() / 2 - MeasureText("COLLISION!", 20) / 2, screenUpperLimit / 2 - 10, 20, BLACK);
		//}
	}
};

struct SceneThreeFactory : public SceneFactory
{
	std::unique_ptr<Scene> create() override { return std::make_unique<SceneThree>(); }

};

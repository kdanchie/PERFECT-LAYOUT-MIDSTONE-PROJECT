#pragma once
#include "Scene.h"
#include "Furniture.h"

class SceneOne : public Scene{


public:
	Rectangle boxA, boxB, hitboxB;
	int screenUpperLimit = 40;
	bool collision = false;

	SceneOne() {
		boxA = { 10, GetScreenHeight() / 2.0f - 50, 200, 100 };
		boxB = { GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, 60, 60 };
		hitboxB = { GetScreenWidth() / 2.0f - 30, GetScreenHeight() / 2.0f - 30, boxB.width + 15, boxB.height + 15 };
	};
	~SceneOne() = default;

	std::string_view get_name() const override { return "Scene One"; }

	void resize(int width, int height) override {}
	void update(float time, float dt) override {


		boxB.x = GetMouseX() - boxB.width / 2;
		boxB.y = GetMouseY() - boxB.height / 2;
		hitboxB.x = GetMouseX() - hitboxB.width / 2;
		hitboxB.y = GetMouseY() - hitboxB.height / 2;

		// Make sure Box B does not go out of move area limits
		if ((boxB.x + boxB.width) >= GetScreenWidth()) boxB.x = GetScreenWidth() - boxB.width;
		else if (boxB.x <= 0) boxB.x = 0;

		if ((boxB.y + boxB.height) >= GetScreenHeight()) boxB.y = GetScreenHeight() - boxB.height;
		else if (boxB.y <= screenUpperLimit) boxB.y = (float)screenUpperLimit;

		//same for the hitbox
		if ((hitboxB.x + hitboxB.width) >= GetScreenWidth()) hitboxB.x = GetScreenWidth() - hitboxB.width;
		else if (hitboxB.x <= 0) hitboxB.x = 0;

		if ((hitboxB.y + hitboxB.height) >= GetScreenHeight()) hitboxB.y = GetScreenHeight() - hitboxB.height;
		else if (hitboxB.y <= screenUpperLimit) hitboxB.y = (float)screenUpperLimit;

		collision = CheckCollisionRecs(boxA, hitboxB);
	
	
	
	}
	void render() override
	{
		ClearBackground(RAYWHITE);


		DrawText("Welcome to Perfect Layout!", 200, 200, 20, LIGHTGRAY);
		DrawRectangleRec(boxA, GOLD);
		DrawRectangleRec(boxB, BLUE);
		DrawRectangleLinesEx(hitboxB, 1, BLUE);

		if (collision)
		{

			// Draw collision message
			DrawText("COLLISION!", GetScreenWidth() / 2 - MeasureText("COLLISION!", 20) / 2, screenUpperLimit / 2 - 10, 20, BLACK);
		}
	}
};

struct SceneOneFactory : public SceneFactory
{
	std::unique_ptr<Scene> create() override { return std::make_unique<SceneOne>(); }

};


#pragma once
#include "Scene.h"
#include "Furniture.h"

class SceneTwo : public Scene {


	Furniture tempFurniture;
	

public:
	SceneTwo() {
		
		tempFurniture.object = { 400, 300, 100, 60 };
		tempFurniture.rotationAngle = 0.0;

	} 
	~SceneTwo() = default;

	std::string_view get_name() const override { return "Scene Two"; }

	void resize(int width, int height) override {}// Change the window size
	void update(float time, float dt) override {
		
		//update the ray orientation
		tempFurniture.updateRay();

		//rotate clockwise
		if (IsKeyPressed(KEY_P))
		{
			tempFurniture.rotationAngle += 45;

			if (tempFurniture.rotationAngle >= 360)
				tempFurniture.rotationAngle = 0;
		}
		//rotate counterclockwise
		if (IsKeyPressed(KEY_O))
		{
			tempFurniture.rotationAngle -= 45;

			if (tempFurniture.rotationAngle < 0)
				tempFurniture.rotationAngle = 315;
		}
		
	
	
	
	}
	void render() override
	{
		//Background of the scene
		ClearBackground(DARKBROWN);
		DrawText(get_name().data(), 10, 10, 20, BLACK);
		

		//temporary furniture
		DrawRectanglePro(tempFurniture.object, { tempFurniture.object.width / 2.0f, tempFurniture.object.height / 2.0f }, tempFurniture.rotationAngle, LIGHTGRAY);
		
		//draw the ray
		tempFurniture.drawRay();

		//Rotation text
		DrawText(TextFormat("Rotation: %d degrees", tempFurniture.rotationAngle), 460, 290, 20, LIGHTGRAY);
		
		//=========================================================================================
		//Temporary code, only used to test if the Ray works

		Rectangle tempwall = { -70, 260, 100, 80 };
		bool detected = false;

		DrawRectangleRec(tempwall, BLACK);

		for (int i = 0; i < 1000; i += 5){
			Vector2 point = {
				tempFurniture.orentation.position.x + tempFurniture.orentation.direction.x * i,
				tempFurniture.orentation.position.y + tempFurniture.orentation.direction.y * i
			};

			if (CheckCollisionPointRec(point, tempwall)){
				detected = true;
				break;
			}
		}

		if (detected){
			DrawText("Wall Detected!", 310, 200, 25, ORANGE);}
		//=========================================================================================
		

	}
};




struct SceneTwoFactory : public SceneFactory
{
	std::unique_ptr<Scene> create() override { return std::make_unique<SceneTwo>(); }
};

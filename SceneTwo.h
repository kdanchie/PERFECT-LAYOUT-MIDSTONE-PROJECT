#pragma once
#include "Scene.h"
#include "Furniture.h"

class SceneTwo : public Scene {

	Furniture tempFurniture;
	

public:
	SceneTwo() {
		
		tempFurniture.object = { 400, 300, 100, 60 };
		tempFurniture.rotationAngle = 0.0f;

	} 
	~SceneTwo() = default;

	std::string_view get_name() const override { return "Scene Two"; }

	void resize(int width, int height) override {}//Mudar o tamanho da janela
	void update(float time, float dt) override {
		
		//rotaicionar sentido horário
		if (IsKeyPressed(KEY_P))
		{
			tempFurniture.rotationAngle += 45;

			if (tempFurniture.rotationAngle >= 360)
				tempFurniture.rotationAngle = 0;
		}
		//rotaicionar sentido anti-horário
		if (IsKeyPressed(KEY_O))
		{
			tempFurniture.rotationAngle -= 45;

			if (tempFurniture.rotationAngle < 0)
				tempFurniture.rotationAngle = 315;
		}
		
	
	
	
	}
	void render() override
	{
		//Fundo da cena
		ClearBackground(DARKBROWN);
		DrawText(get_name().data(), 10, 10, 20, BLACK);
		DrawText("Welcome to Perfect Layout :)", 250, 200, 20, BLACK);

		// Sofa improvisado
		DrawRectanglePro(tempFurniture.object,{ tempFurniture.object.width / 2.0f, tempFurniture.object.height / 2.0f },tempFurniture.rotationAngle,LIGHTGRAY);

		// Texto de rotação
		DrawText( TextFormat("Rotation: %d degrees", tempFurniture.rotationAngle), 460, 290, 20, LIGHTGRAY);
	}
};



//codigo fodase
struct SceneTwoFactory : public SceneFactory
{
	std::unique_ptr<Scene> create() override { return std::make_unique<SceneTwo>(); }
};

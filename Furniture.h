#pragma once
#include "raylib.h"
#include <iostream>
#include <string>



class Furniture{

public:
	int attribute; 
	int color;
	int rotationAngle;
	Ray orentation;
	float rotation = 0.0f;
	Rectangle object;
	Rectangle hitbox;
	const char* attText;

	Furniture() = default;

	Furniture(int givenAttribute, int givenColor, float posX, float posY, float width, float height) {

		object = { posX, posY, width, height };
		hitbox = { posX - (width / 12), posY - (height / 12), object.width + 10, object.height + 10 };
		CheckAttribute(givenAttribute);

	}
	~Furniture() = default;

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


	void CheckAttribute(int attribute) {
		switch (attribute) {
			case 1:
				attText = "fire";
				break;
			case 2:
				attText = "water";
				break;
			case 3:
				attText = "earth";
				break;
			case 4:
				attText = "metal";
				break;
			case 5:
				attText = "metal";
				break;
		}



	}






};


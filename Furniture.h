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
		if (attribute == 1) {
			attText = "fire";
		}
		else if (attribute == 2) {
			attText = "water";
		}

	}






};


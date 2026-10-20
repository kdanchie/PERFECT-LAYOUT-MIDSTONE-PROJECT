#pragma once
#include "Scene.h"

class SceneThree : public Scene {
	//PUT VARIABLES HERE, OUTSIDE OF ANY SCOPE (refer to SceneOne for any examples)

public:
	SceneThree() = default; // PUT INITALIZERS INSIDE THIS CONSTRUCTOR 
	~SceneThree() = default;

	std::string_view get_name() const override { return "Scene Three"; }

	void resize(int width, int height) override {}//you can use this if you wanna resize the window i think but you can probably just ignore it
	void update(float time, float dt) override {
	//PUT ALL UPDATE CODE HERE
	//movements, checks, etc. this is runnign every tick so this is where the actual stuff happens (eg. physics)
	//in scene 1 you can see i put the code for the box following the mouse here
	
	
	
	
	
	}
	void render() override
	{
		//INSERT RENDER CODE HERE. 
		//you can delete these 2 lines and put whatever you need in here, again refer to SceneOne for an example
		ClearBackground(DARKGRAY);
		DrawText(get_name().data(), 10, 10, 20, WHITE);
		DrawText("Welcome to Perfect Layout!", 250, 200, 20, WHITE);

	}
};


//dont worry about this i dont really know what it does exactly but juriel had it in here to manage stuff? or something idk
struct SceneThreeFactory : public SceneFactory
{
	std::unique_ptr<Scene> create() override { return std::make_unique<SceneThree>(); }
};

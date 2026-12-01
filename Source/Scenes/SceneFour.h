#if 0
#pragma once
#include "Scene.h"
#include "Furniture.h"
#include "Interaction.h"

class SceneFour : public Scene {
	//PUT VARIABLES HERE, OUTSIDE OF ANY SCOPE (refer to SceneOne for any examples)
private:
   Interaction interact{ 5, 5 };

public:
	SceneFour() {
        int numToGenerate = 5;

        for (int i = 0; i < numToGenerate; i++) {
            int randomAttr = GetRandomValue(0, 4);

           // int randomCol = GetRandomValue(0, interact.gridCols - 1);
           // int randomRow = GetRandomValue(0, interact.gridRows - 1);

            //Rrandomly generate different furniture sizes such as 1x1 or 1x2.
            int sCols = GetRandomValue(1, 2);
            int sRows = GetRandomValue(1, 2);

            // Boundary limits must deduct furniture dimensions
            int randomCol = GetRandomValue(0, interact.gridCols - sCols);
            int randomRow = GetRandomValue(0, interact.gridRows - sRows);

            // Using IsAreaOccupied ensures the generated area is completely clear.
            while (interact.IsAreaOccupied(randomCol, randomRow, sCols, sRows)) {
                randomCol = GetRandomValue(0, interact.gridCols - sCols);
                randomRow = GetRandomValue(0, interact.gridRows - sRows);
            }

            GridFurniture gf;
            gf.col = randomCol;
            gf.row = randomRow;
            gf.spanCols = sCols;
            gf.spanRows = sRows;
            gf.item = Furniture((Attribute)randomAttr, Category::Electric, 0, 0, 50, 50);
            interact.furnitures.push_back(gf);
        }
        resize(GetScreenWidth(), GetScreenHeight());
	}
	~SceneFour() = default;

	std::string_view get_name() const override { return "Scene Four"; }

	void resize(int width, int height) override {
        interact.RefreshScreenLayout();
    }

	void update(float time, float dt) override {
        interact.HandleInput(GetMousePosition());
    }

	void render() override	{
		ClearBackground(DARKGRAY);
        interact.DrawGrid();
    }
};


//dont worry about this i dont really know what it does exactly but juriel had it in here to manage stuff? or something idk
struct SceneFourFactory : public SceneFactory
{
	std::unique_ptr<Scene> create() override { return std::make_unique<SceneFour>(); }
};
#endif
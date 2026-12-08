#if 0
#pragma once
#include "Scene.h"
#include "raylib.h"
#include "Furniture.h"
#include "Interaction.h"
#include "LevelGenerator.h"
#include "LevelConfig.h"
#include "Timer.h"



class SceneTestLevel : public Scene{
public:
    enum class LevelState { Playing, Success, GameOver };

    SceneTestLevel();
    ~SceneTestLevel() override = default;

    std::string_view get_name() const override;
    void resize(int width, int height) override;
    void update(float time, float dt) override;
    void render() override;
    int totalPoints = 0;
   

private:
    LevelGenerator level;
    LevelConfig currentConfig;
    Camera2D camera{};
    Timer levelTimer{ 30.0f };
    LevelState levelState = LevelState::Playing;
    Rectangle restartButton = { 280, 300, 240, 50 };
    Rectangle inventoryPanel = { 680, 70, 110, 300 };
    float inventoryScroll = 0.0f; // Control storage compartment scrolling
    float displayImpurity = 1.0f; // The Impurity meter is full at the start of the level.

    //=======Grid Stuff========
    Interaction interact{ 1, 1 };

    void LoadFromConfig(const LevelConfig& config);
    void ResetLevel();
    void DrawInventoryUI();
    void UpdateInventoryUI(Vector2 mousePos);
    void CalculateFinalPoints();
};

struct SceneTestLevelFactory : public SceneFactory{
    std::unique_ptr<Scene> create() override{
        return std::make_unique<SceneTestLevel>();
    }
};
#endif 
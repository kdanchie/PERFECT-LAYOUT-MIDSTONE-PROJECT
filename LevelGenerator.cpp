#include "LevelGenerator.h"
#include <fstream>
#include <iostream>
//#include <nlohmann/json.hpp> // Import the json library
#include <tmxlite/Map.hpp>
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include <tmxlite/ObjectGroup.hpp>

bool LevelGenerator::LoadLevelData(const std::string& filePath, std::vector<std::vector<GridCell>>& outGrid, std::vector<Furniture*>& outFurnitureList){



	return false;
}

CellType LevelGenerator::MapIntToCellType(int typeCode){



	return CellType();
}

FengShuiElement LevelGenerator::MapStringToElement(const std::string& elementStr){



	return FengShuiElement();
}

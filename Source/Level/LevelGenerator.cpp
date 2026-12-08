#include "LevelGenerator.h"
#include <tmxlite/Layer.hpp>
#include <tmxlite/TileLayer.hpp>
#include <tmxlite/ObjectGroup.hpp>

// Automatically release image memory upon termination
LevelGenerator::~LevelGenerator() {
	if (IsTextureValid(tilesetTexture)) {
		UnloadTexture(tilesetTexture);
	}
}

// Load .tmx map files and .png tileset images
bool LevelGenerator::Load(const std::string& tmxPath, const std::string& tilesetPath){

// Load map file
mapLoaded = map.load(tmxPath);
if (!mapLoaded)
{
    TraceLog(LOG_ERROR, "Could not load map");
    return false;
}

// Check if the map has a Tileset configuration.
const auto& tilesets = map.getTilesets();
if (tilesets.empty())
{
    TraceLog(LOG_ERROR, "No tileset found!");
    mapLoaded = false;
    return false;
}

// Load Tile Images
tilesetTexture = LoadTexture(tilesetPath.c_str());
if (!IsTextureValid(tilesetTexture))
{
    TraceLog(LOG_ERROR, "Could not load tileset!");
    mapLoaded = false;
    return false;
}

// Calculate the pixel width and height of the entire map (number of tiles * size per tile)
auto mapSize = map.getTileCount();
auto tileSize = map.getTileSize();
mapWidth = (float)(mapSize.x * tileSize.x);
mapHeight = (float)(mapSize.y * tileSize.y);

return true;
}


void LevelGenerator::Draw() const
{
    if (!mapLoaded)
        return;

    const auto& tileset = map.getTilesets()[0];
    auto tileSize = map.getTileSize();
    auto sourceTileSize = tileset.getTileSize();

   
    int columns = tilesetTexture.width / sourceTileSize.x;
    if (columns <= 0)
        return;

    
    for (const auto& layer : map.getLayers())
    {
        
        if (layer->getType() != tmx::Layer::Type::Tile)
            continue;

        const auto& tileLayer = layer->getLayerAs<tmx::TileLayer>();
        const auto& tiles = tileLayer.getTiles();
        auto layerSize = tileLayer.getSize();

        
        for (unsigned int y = 0; y < layerSize.y; y++)
        {
            for (unsigned int x = 0; x < layerSize.x; x++)
            {
                int index = x + y * layerSize.x;
                if (index >= (int)tiles.size())
                    continue;

                unsigned int id = tiles[index].ID;
                                
                if (id == 0 || id < tileset.getFirstGID())
                    continue;
                                
                int localID = id - tileset.getFirstGID();
                                
                Rectangle source = {
                    (float)((localID % columns) * sourceTileSize.x),
                    (float)((localID / columns) * sourceTileSize.y),
                    (float)sourceTileSize.x,
                    (float)sourceTileSize.y
                };
                                
                Rectangle destination = {
                    (float)(x * tileSize.x),
                    (float)(y * tileSize.y),
                    (float)tileSize.x,
                    (float)tileSize.y
                };

                DrawTexturePro(tilesetTexture, source, destination, { 0, 0 }, 0.0f, WHITE);
            }
        }
    }
}




//bool LevelGenerator::LoadLevelData(const std::string& filePath, std::vector<std::vector<GridCell>>& outGrid, std::vector<Furniture*>& outFurnitureList){
//	
//	return false;
//}
//CellType LevelGenerator::MapIntToCellType(int typeCode){
//
//	return CellType();
//}
//
//FengShuiElement LevelGenerator::MapStringToElement(const std::string& elementStr){
//
//	return FengShuiElement();
//}

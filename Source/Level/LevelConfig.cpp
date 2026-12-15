#include "LevelConfig.h"
#include <tmxlite/Map.hpp>
#include <tmxlite/ObjectGroup.hpp>
#include <tmxlite/Property.hpp>
#include <tmxlite/Tileset.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>
#include <type_traits>

namespace
{
    // property search
    const tmx::Property* FindProperty(const std::vector<tmx::Property>& properties, const std::string& name){

        for (const auto& property : properties){
            if (property.getName() == name)
                return &property;

            if (property.getType() == tmx::Property::Type::Class){
                if (const auto* result = FindProperty(property.getClassValue(), name)){
                    return result;
                }
            }
        }
        return nullptr;
    }

    const tmx::Property* FindProperty(const std::vector<tmx::Property>& objectProperties, const std::vector<tmx::Property>& tileProperties, const std::string& name)
    {
        if (const auto* property = FindProperty(objectProperties, name))
            return property;

        return FindProperty(tileProperties, name);
    }


   
	// property conversion
    
          template<typename T>
      T GetPropertyValue(const std::vector<tmx::Property>& objectProperties, const std::vector<tmx::Property>& tileProperties, const std::string& name, T fallback){
          const auto* property = FindProperty(objectProperties, tileProperties, name);

          if (!property)
              return fallback;

          try{
              if constexpr (std::is_same_v<T, std::string>){

                  switch (property->getType()){
                  case tmx::Property::Type::String:
                      return property->getStringValue();

                  case tmx::Property::Type::Int:
                      return std::to_string(property->getIntValue());

                  case tmx::Property::Type::Float:
                      return std::to_string(property->getFloatValue());

                  default:
                      return fallback;
                  }
              }
              else if constexpr (std::is_same_v<T, int>){

                  switch (property->getType()){
                  case tmx::Property::Type::Int:
                      return property->getIntValue();

                  case tmx::Property::Type::Float:
                      return static_cast<int>(property->getFloatValue());

                  case tmx::Property::Type::String:
                      return std::stoi(property->getStringValue());

                  default:
                      return fallback;
                  }
              }
              else if constexpr (std::is_same_v<T, float>){

                  switch (property->getType()){

                  case tmx::Property::Type::Float:
                      return property->getFloatValue();

                  case tmx::Property::Type::Int:
                      return static_cast<float>(property->getIntValue());

                  case tmx::Property::Type::String:
                      return std::stof(property->getStringValue());

                  default:
                      return fallback;
                  }
              }
          }
          catch (...)
          {
              return fallback;
          }

          return fallback;
      }
     

	  // element conversion
    FengShuiElement ParseElement(int value){

        switch (value){
        case 1: return FengShuiElement::Wood;
        case 2: return FengShuiElement::Fire;
        case 3: return FengShuiElement::Earth;
        case 4: return FengShuiElement::Metal;
        case 5: return FengShuiElement::Water;
        default: return FengShuiElement::None;
        }
    }

    FengShuiElement ParseElement(const std::string& value){

        std::string lowerValue = value;
        std::transform(lowerValue.begin(), lowerValue.end(),
            lowerValue.begin(), ::tolower);

        if (lowerValue == "wood") return FengShuiElement::Wood;
        if (lowerValue == "fire") return FengShuiElement::Fire;
        if (lowerValue == "earth") return FengShuiElement::Earth;
        if (lowerValue == "metal") return FengShuiElement::Metal;
        if (lowerValue == "water") return FengShuiElement::Water;

        return FengShuiElement::None;
    }


	//category conversion

    Category ParseCategory(int value){

        switch (value){
        case 1: return Storage;
        case 2: return Plant;
        case 3: return Electric;
        default: return Rest;
        }
    }

    Category ParseCategory(const std::string& value){

        std::string lowerValue = value;
        std::transform(lowerValue.begin(), lowerValue.end(), lowerValue.begin(), ::tolower);

        if (lowerValue == "rest") return Rest;
        if (lowerValue == "storage") return Storage;
        if (lowerValue == "plant") return Plant;
        if (lowerValue == "electric") return Electric;

        return Rest;
    }


	//tileset search
    const tmx::Tileset* FindTileset(std::uint32_t globalID, const std::vector<tmx::Tileset>& tilesets){

        for (const auto& tileset : tilesets){
            if (tileset.hasTile(globalID))
                return &tileset;
        }
        return nullptr;
    }


    //automatic load tileset image
        bool LoadTilesetPath(const std::string& mapPath, std::string& output){
            
        tmx::Map map;

        if (!map.load(mapPath)){
            std::cerr << "ERROR: Could not load map: " << mapPath << '\n';
            return false;
        }

        const auto& tilesets = map.getTilesets();

        if (tilesets.empty()){
            std::cerr << "ERROR: No tileset found in: " << mapPath << '\n';
            return false;
        }

        std::string imagePath = tilesets.front().getImagePath();

        if (imagePath.empty()){
            std::cerr << "ERROR: Tileset image path is empty.\n";
            return false;
        }

        std::filesystem::path resolvedPath(imagePath);
        std::filesystem::path mapDirectory =
            std::filesystem::path(mapPath).parent_path();

        if (resolvedPath.is_relative()){

            if (!std::filesystem::exists(resolvedPath)){
                std::filesystem::path mapRelativePath =
                    mapDirectory / resolvedPath;

                if (std::filesystem::exists(mapRelativePath)){
                    resolvedPath = mapRelativePath;
                }

                else{
                    resolvedPath = mapDirectory / resolvedPath.filename();
                }
            }
        }

        resolvedPath = std::filesystem::absolute(resolvedPath);

        if (!std::filesystem::exists(resolvedPath)){
            std::cerr << "ERROR: Tileset file does not exist: " << resolvedPath.string() << '\n';
            return false;
        }

        output = resolvedPath.string();

        std::cout << "INFO: Tileset loaded: " << output << '\n';

        return true;
    }


   //load furniture objects

    bool LoadFurnitureObjects(const std::string& path, int tileSize, std::vector<FurnitureSpawnData>& output){
        tmx::Map furnitureMap;

        if (!furnitureMap.load(path)){
            std::cerr << "ERROR: Could not load furniture map: " << path << '\n';
            return false;
        }

        const auto& tilesets = furnitureMap.getTilesets();

        if (tilesets.empty()){
            std::cerr << "WARNING: No tileset found in furniture map: " << path << '\n';
            return false;
        }

        int furnitureCount = 0;

        for (const auto& layer : furnitureMap.getLayers()){
            if (layer->getType() != tmx::Layer::Type::Object)
                continue;

            const auto* objectGroup = dynamic_cast<const tmx::ObjectGroup*>(layer.get());

            if (!objectGroup)
                continue;

            for (const auto& object : objectGroup->getObjects()){
                const std::uint32_t globalID = object.getTileID();

                if (globalID == 0){
                    std::cerr << "WARNING: Skipping furniture without tile GID: "
                        << object.getName() << '\n';
                    continue;
                }

                const tmx::Tileset* tileset = FindTileset(globalID, tilesets);

                if (!tileset){
                    std::cerr << "ERROR: Could not find tileset for GID: " << globalID << '\n';
                    continue;
                }

                const tmx::Tileset::Tile* tile = tileset->getTile(globalID);

                if (!tile){
                    std::cerr << "ERROR: Could not find tile data for GID: " << globalID << '\n'; continue;
                }

                const auto& objectProperties = object.getProperties();
                const auto& tileProperties = tile->properties;

                FurnitureSpawnData furniture;

                // name
                furniture.name = GetPropertyValue<std::string>( objectProperties, tileProperties, "Name", "Furniture");

				// element (attribute)
                const auto* attributeProperty = FindProperty(objectProperties, tileProperties, "Attribute");

                if (attributeProperty){

                    if (attributeProperty->getType() == tmx::Property::Type::Int){
                        furniture.element = ParseElement(attributeProperty->getIntValue());
                    }

                    else{
                        furniture.element = ParseElement(GetPropertyValue<std::string>(objectProperties, tileProperties, "Attribute", "0"));
                    }
                }
                else{
                    furniture.element = FengShuiElement::None;
                }

				// category
                const auto* categoryProperty = FindProperty(objectProperties, tileProperties, "Category");

                if (categoryProperty){

                    if (categoryProperty->getType() == tmx::Property::Type::Int){
                        furniture.category = ParseCategory(categoryProperty->getIntValue());
                    }
                    else{
                        furniture.category = ParseCategory(GetPropertyValue<std::string>(objectProperties, tileProperties, "Category", "0"));
                    }
                }
                else
                {
                    furniture.category = Rest;
                }

                // possition 
                const auto position = object.getPosition();
                furniture.tiledX = static_cast<int>(position.x / tileSize);
                furniture.tiledY = static_cast<int>(position.y / tileSize);

                // size
                const float width = GetPropertyValue<float>(objectProperties, tileProperties, "Width", 1.0f);
                const float height = GetPropertyValue<float>(objectProperties, tileProperties, "Height", 1.0f);

                furniture.spanCols = std::max(1,static_cast<int>(std::ceil(width)));
                furniture.spanRows = std::max(1,static_cast<int>(std::ceil(height)));

                // tile ID
                furniture.localTileID = globalID - tileset->getFirstGID();

                // image
                furniture.imagePath = tile->imagePath;

                if (furniture.imagePath.empty()){
                    std::cerr << "WARNING: Invalid image for furniture: " << furniture.name << '\n';
                    continue;
                }

				// save furniture
                output.push_back(furniture);
                furnitureCount++;

                std::cout << "INFO: Loaded furniture: " << furniture.name
                    << " | Element: " << GetElementName(furniture.element)
                    << " | Category: " << (int)furniture.category
                    << " | Size: " << furniture.spanCols << "x"
                    << furniture.spanRows
                    << " | Grid Pos: (" << furniture.tiledX << ", "
                    << furniture.tiledY << ")"
                    << '\n';
            }
        }

        if (furnitureCount == 0){
            std::cerr << "WARNING: No furniture objects loaded from: " << path << '\n';
        }

        return true;
    }


	//load door

    bool LoadDoorObjects( const std::string& path, int houseStartCol, int houseStartRow, int gridCols, int gridRows, float gridScale, std::vector<SpecialCellData>& output){
        tmx::Map map;

        if (!map.load(path)){
            std::cerr << "ERROR: Could not load room map: " << path << '\n';
            return false;
        }

        const auto tileSize = map.getTileSize();

        if (tileSize.x == 0 || tileSize.y == 0){
            std::cerr << "ERROR: Invalid tile size in map: " << path << '\n';
            return false;
        }

        const float roomStartX = static_cast<float>(houseStartCol * tileSize.x);
        const float roomStartY = static_cast<float>(houseStartRow * tileSize.y);

        const float cellW = tileSize.x * gridScale;
        const float cellH = tileSize.y * gridScale;


        bool foundDoorLayer = false;
        int doorCount = 0;

        for (const auto& layer : map.getLayers()){

            if (layer->getType() != tmx::Layer::Type::Object)
                continue;

            if (layer->getName() != "Door")
                continue;

            const auto* objectGroup = dynamic_cast<const tmx::ObjectGroup*>(layer.get());

            if (!objectGroup)
                continue;

            foundDoorLayer = true;

            for (const auto& object : objectGroup->getObjects()){
                const auto bounds = object.getAABB();

                if (bounds.width <= 0 || bounds.height <= 0)
                    continue;

                /*const int firstCol = static_cast<int>(std::floor((bounds.left - roomStartX) / tileSize.x));

                int firstRow = static_cast<int>(std::floor((bounds.top - roomStartY) / tileSize.y));

                const int lastCol = static_cast<int>(std::ceil((bounds.left + bounds.width - roomStartX) / tileSize.x)) - 1;

                int lastRow = static_cast<int>(std::ceil((bounds.top + bounds.height - roomStartY) / tileSize.y)) - 1;*/

                const int firstCol = static_cast<int>(std::floor((bounds.left - roomStartX) / cellW));
                int firstRow = static_cast<int>(std::floor((bounds.top - roomStartY) / cellH));
                const int lastCol = static_cast<int>(std::ceil((bounds.left + bounds.width - roomStartX) / cellW)) - 1;
                int lastRow = static_cast<int>(std::ceil((bounds.top + bounds.height - roomStartY) / cellH)) - 1;

                if (firstRow == gridRows && lastRow == gridRows){
                    firstRow = gridRows - 1;
                    lastRow = gridRows - 1;
                }

                for (int row = firstRow; row <= lastRow; ++row){

                    for (int col = firstCol; col <= lastCol; ++col){
                        if (col < 0 || row < 0 || col >= gridCols || row >= gridRows){
                            continue;
                        }

                        const bool alreadyExists = std::any_of(output.begin(), output.end(), [col, row](const SpecialCellData& cell){
                                    return cell.col == col && cell.row == row && cell.type == CellType::Door;
                                }
                            );

                        if (alreadyExists)
                            continue;

                        output.push_back({col, row, CellType::Door, FengShuiElement::None});
                        doorCount++;
                    }
                }
            }
        }

        if (!foundDoorLayer)
        {
            std::cerr << "WARNING: Object Layer 'Door' not found in " << path << '\n';
        }

        std::cout << "INFO: Loaded " << doorCount << " door cells\n";
            return foundDoorLayer;
    }
}


//Level config (funcion that loads the level config from the tmx and level.tmx files)

LevelConfig LoadLevelConfig(const std::string& mapPath, const std::string& levelPath){
    LevelConfig config;

    if (mapPath.empty() || levelPath.empty())
    {
        std::cerr << "ERROR: Invalid file paths provided\n";
        config.loaded = false;
        return config;
    }

    std::cout << "\n========== Loading Level Config ==========\n";

    config.tmxPath = mapPath;
    config.levelTestPath = levelPath;

    // load tileset 
    tmx::Map mapForTileSize;
    if (!mapForTileSize.load(mapPath)){
        std::cerr << "ERROR: Could not load map to get tile size\n";
        config.loaded = false;
        return config;
    }

    const auto tileSize = mapForTileSize.getTileSize();
    if (tileSize.x == 0 || tileSize.y == 0){
        std::cerr << "ERROR: Invalid tile size\n";
        config.loaded = false;
        return config;
    }

	// load tile set image automatically
    const bool tilesetLoaded = LoadTilesetPath(config.tmxPath, config.tilesetPath);

	// load furniture from level.tmx
    const bool furnitureLoaded = LoadFurnitureObjects(config.levelTestPath, static_cast<int>(tileSize.x), config.furnitures);

	// load doors from map.tmx
    const bool doorsLoaded = LoadDoorObjects( config.tmxPath, config.houseStartCol, config.houseStartRow, config.gridCols, config.gridRows, config.gridScale, config.specialCells);

    config.loaded = tilesetLoaded && furnitureLoaded && doorsLoaded;

    // DEBUG
    std::cout
        << "\n========== Level Config Summary ==========\n"
        << "Map Path: " << config.tmxPath << '\n'
        << "Level Path: " << config.levelTestPath << '\n'
        << "Tileset Path: " << config.tilesetPath << '\n'
        << "Tile Size: " << tileSize.x << "x" << tileSize.y << '\n'
        << "Furniture Count: " << config.furnitures.size() << '\n'
        << "Special Cells: " << config.specialCells.size() << '\n'
        << "Tileset Loaded: " << (tilesetLoaded ? "YES" : "NO") << '\n'
        << "Furniture Loaded: " << (furnitureLoaded ? "YES" : "NO") << '\n'
        << "Doors Loaded: " << (doorsLoaded ? "YES" : "NO") << '\n'
        << "Config Loaded: " << (config.loaded ? "YES" : "NO") << '\n'
        << "==========================================\n\n";

    return config;
}

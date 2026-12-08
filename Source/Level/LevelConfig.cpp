#include "LevelConfig.h"
#include <tmxlite/Map.hpp>
#include <tmxlite/ObjectGroup.hpp>
#include <tmxlite/Property.hpp>
#include <tmxlite/Tileset.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>



namespace
{
	// property search
    const tmx::Property* FindProperty(
        const std::vector<tmx::Property>& properties,
        const std::string& name)
    {
        for (const auto& property : properties)
        {
            if (property.getName() == name)
                return &property;

            if (property.getType() == tmx::Property::Type::Class)
            {
                if (const auto* result =
                    FindProperty(property.getClassValue(), name))
                {
                    return result;
                }
            }
        }

        return nullptr;
    }

    const tmx::Property* FindProperty(
        const std::vector<tmx::Property>& objectProperties,
        const std::vector<tmx::Property>& tileProperties,
        const std::string& name)
    {
        // Object properties have priority.
        if (const auto* property = FindProperty(objectProperties, name))
            return property;

        // If not found, use tile properties.
        return FindProperty(tileProperties, name);
    }


	// property conversion

    std::string GetStringProperty(
        const std::vector<tmx::Property>& objectProperties,
        const std::vector<tmx::Property>& tileProperties,
        const std::string& name,
        const std::string& fallback = "")
    {
        const auto* property = FindProperty(objectProperties, tileProperties, name);

        if (!property)
            return fallback;

        std::string result;

        switch (property->getType())
        {
        case tmx::Property::Type::String:
            result = property->getStringValue();
            break;

        case tmx::Property::Type::Int:
            result = std::to_string(property->getIntValue());
            break;

        case tmx::Property::Type::Float:
            result = std::to_string(property->getFloatValue());
            break;

        default:
            return fallback;
        }

        // Empty Tiled strings use the default value.
        if (result.empty())
            return fallback;

        return result;
    }

    int GetIntProperty(
        const std::vector<tmx::Property>& objectProperties,
        const std::vector<tmx::Property>& tileProperties,
        const std::string& name,
        int fallback)
    {
        const auto* property = FindProperty(objectProperties, tileProperties, name);

        if (!property)
            return fallback;

        switch (property->getType())
        {
        case tmx::Property::Type::Int:
            return property->getIntValue();

        case tmx::Property::Type::Float:
            return static_cast<int>(property->getFloatValue());

        case tmx::Property::Type::String:
            try
            {
                return std::stoi(property->getStringValue());
            }
            catch (...)
            {
                return fallback;
            }

        default:
            return fallback;
        }
    }

    float GetFloatProperty(
        const std::vector<tmx::Property>& objectProperties,
        const std::vector<tmx::Property>& tileProperties,
        const std::string& name,
        float fallback)
    {
        const auto* property = FindProperty(objectProperties, tileProperties, name);

        if (!property)
            return fallback;

        switch (property->getType())
        {
        case tmx::Property::Type::Float:
            return property->getFloatValue();

        case tmx::Property::Type::Int:
            return static_cast<float>(property->getIntValue());

        case tmx::Property::Type::String:
            try
            {
                return std::stof(property->getStringValue());
            }
            catch (...)
            {
                return fallback;
            }

        default:
            return fallback;
        }
    }

    // 0 = None
    // 1 = Wood
    // 2 = Fire
    // 3 = Earth
    // 4 = Metal
    // 5 = Water
   

    FengShuiElement ParseElement(int value)
    {
        switch (value)
        {
        case 1:
            return FengShuiElement::Wood;

        case 2:
            return FengShuiElement::Fire;

        case 3:
            return FengShuiElement::Earth;

        case 4:
            return FengShuiElement::Metal;

        case 5:
            return FengShuiElement::Water;

        default:
            return FengShuiElement::None;
        }
    }

    FengShuiElement ParseElement(const std::string& value)
    {
        if (value == "Wood" || value == "wood")
            return FengShuiElement::Wood;

        if (value == "Fire" || value == "fire")
            return FengShuiElement::Fire;

        if (value == "Earth" || value == "earth")
            return FengShuiElement::Earth;

        if (value == "Metal" || value == "metal")
            return FengShuiElement::Metal;

        if (value == "Water" || value == "water")
            return FengShuiElement::Water;

        return FengShuiElement::None;
    }

    // 0 = Rest
    // 1 = Storage
    // 2 = Plant
    // 3 = Electric
 

    Category ParseCategory(int value)
    {
        switch (value)
        {
        case 1:
            return Storage;

        case 2:
            return Plant;

        case 3:
            return Electric;

        default:
            return Rest;
        }
    }

    Category ParseCategory(const std::string& value)
    {
        if (value == "Rest" || value == "rest")
            return Rest;

        if (value == "Storage" || value == "storage")
            return Storage;

        if (value == "Plant" || value == "plant")
            return Plant;

        if (value == "Electric" || value == "electric")
            return Electric;

        return Rest;
    }

	// tileset search
 
    const tmx::Tileset* FindTileset( std::uint32_t globalID, const std::vector<tmx::Tileset>& tilesets)
    {
        for (const auto& tileset : tilesets)
        {
            if (tileset.hasTile(globalID))
                return &tileset;
        }

        return nullptr;
    }

	// load furniture objects

    bool LoadFurnitureObjects(const std::string& path,std::vector<FurnitureSpawnData>& output)
    {
        tmx::Map furnitureMap;

        if (!furnitureMap.load(path))
        {
            std::cerr << "Could not load furniture map: " << path << '\n';

            return false;
        }

        const auto& tilesets = furnitureMap.getTilesets();

        for (const auto& layer : furnitureMap.getLayers())
        {
            if (layer->getType() != tmx::Layer::Type::Object)
                continue;

            const auto* objectGroup =
                dynamic_cast<const tmx::ObjectGroup*>(layer.get());

            if (!objectGroup)
                continue;

            for (const auto& object : objectGroup->getObjects())
            {
                const std::uint32_t globalID = object.getTileID();

                if (globalID == 0)
                {
                    std::cerr
                        << "Skipping furniture without tile GID: "
                        << object.getName() << '\n';

                    continue;
                }

                const tmx::Tileset* tileset = FindTileset(globalID, tilesets);

                if (!tileset)
                {
                    std::cerr << "Could not find tileset for GID: " << globalID << '\n';

                    continue;
                }

                const tmx::Tileset::Tile* tile = tileset->getTile(globalID);

                if (!tile)
                {
                    std::cerr << "Could not find tile data for GID: " << globalID << '\n';
                    continue;
                }

                const auto& objectProperties = object.getProperties();
                const auto& tileProperties = tile->properties;

                FurnitureSpawnData furniture;

               // name 
                furniture.name = GetStringProperty(objectProperties,tileProperties,"Name","Furniture");

              
                // attribute 
                const auto* attributeProperty = FindProperty(objectProperties, tileProperties, "Attribute");

                if (attributeProperty)
                {
                    if (attributeProperty->getType() == tmx::Property::Type::Int)
                    {
                        furniture.element = ParseElement(attributeProperty->getIntValue());
                    }
                    else
                    {
                        furniture.element = ParseElement(GetStringProperty(objectProperties, tileProperties, "Attribute", "0" ));
                    }
                }
                else
                {
                    furniture.element = FengShuiElement::None; //default attribute if not specified
                }

                // category       
                const auto* categoryProperty = FindProperty( objectProperties, tileProperties, "Category");

                if (categoryProperty)
                {
                    if (categoryProperty->getType() == tmx::Property::Type::Int)
                    {
                        furniture.category = ParseCategory( categoryProperty->getIntValue());
                    }
                    else
                    {
                        furniture.category = ParseCategory(GetStringProperty(objectProperties, tileProperties, "Category", "0"));
                    }
                }
                else
                {
					furniture.category = Rest; //default category if not specified
                }

				// position 
                // this code might not be needed in the final version of the project
                const auto position = object.getPosition();

                furniture.tiledX = position.x;
                furniture.tiledY = position.y;

                // size
                // width and height from tiled override default
                const float width = GetFloatProperty(objectProperties, tileProperties, "Width", 1.0f);
                const float height = GetFloatProperty(objectProperties, tileProperties,"Height",1.0f);

                furniture.spanCols = std::max(1,static_cast<int>(std::ceil(width)));
                furniture.spanRows = std::max(1,static_cast<int>(std::ceil(height))
                );

           
                // tile ID           
                furniture.localTileID = globalID - tileset->getFirstGID();

                // image
                furniture.imagePath = tile->imagePath;
                if (furniture.imagePath.empty())
                {
                    std::cerr << "Invalid image for furniture: " << furniture.name << '\n';
                    continue;
                }
                
                // save furniture
                output.push_back(furniture);

                const int categoryIndex = static_cast<int>(furniture.category);

                const std::string categoryName = (categoryIndex >= 0 && categoryIndex < static_cast<int>(CategoryNames.size())) ? std::string(CategoryNames[categoryIndex]) : "Unknown";
                    std::cout<< "Loaded furniture: " << furniture.name
                    << " | Element: " << GetElementName(furniture.element)
                    << " | Category: " << categoryName
                    << " | Size: " << furniture.spanCols << "x" << furniture.spanRows
                    << " | Tile ID: " << furniture.localTileID
                    << " | Image: "<< furniture.imagePath << '\n';}
        }
        return true;
    }

 
    // load door objects
 

    bool LoadDoorObjects(const std::string& path, int houseStartCol,int houseStartRow, int gridCols, int gridRows, std::vector<SpecialCellData>& output)
    {
        tmx::Map map;

        if (!map.load(path))
        {
            std::cerr << "Could not load room map: " << path << '\n';
            return false;
        }

        const auto tileSize = map.getTileSize();

        if (tileSize.x == 0 || tileSize.y == 0)
            return false;

        const float roomStartX = static_cast<float>(houseStartCol * tileSize.x);
        const float roomStartY = static_cast<float>(houseStartRow * tileSize.y);
        bool foundDoorLayer = false;

        for (const auto& layer : map.getLayers())
        {
            if (layer->getType() != tmx::Layer::Type::Object)
                continue;

            if (layer->getName() != "Door")
                continue;

            const auto* objectGroup = dynamic_cast<const tmx::ObjectGroup*>(layer.get());

            if (!objectGroup)
                continue;

            foundDoorLayer = true;

            for (const auto& object : objectGroup->getObjects())
            {
                const auto bounds = object.getAABB();

                if (bounds.width <= 0 || bounds.height <= 0)
                    continue;

                const int firstCol = static_cast<int>(
                    std::floor((bounds.left - roomStartX) / tileSize.x)
                    );

                int firstRow = static_cast<int>(
                    std::floor((bounds.top - roomStartY) / tileSize.y)
                    );

                const int lastCol = static_cast<int>(
                    std::ceil((bounds.left + bounds.width - roomStartX) / tileSize.x)
                    ) - 1;

                int lastRow = static_cast<int>(
                    std::ceil((bounds.top + bounds.height - roomStartY) / tileSize.y)
                    ) - 1;

                // Door is on the bottom edge of the room.
                if (firstRow == gridRows && lastRow == gridRows)
                {
                    firstRow = gridRows - 1;
                    lastRow = gridRows - 1;
                }

                for (int row = firstRow; row <= lastRow; ++row)
                {
                    for (int col = firstCol; col <= lastCol; ++col)
                    {
                        if (col < 0 || row < 0 || col >= gridCols || row >= gridRows)
                        {
                            continue;
                        }

                        const bool alreadyExists = std::any_of( output.begin(), output.end(), [col, row](const SpecialCellData& cell){
                          return cell.col == col && cell.row == row && cell.type == CellType::Door;});

                        if (alreadyExists)
                            continue;

                        output.push_back({col, row, CellType::Door, FengShuiElement::None});
                    }
                }
            }
        }

        if (!foundDoorLayer)
        {
            std::cerr << "Warning: Object Layer 'Door' not found in " << path << '\n';}

        return foundDoorLayer;
    }
}

// level config


LevelConfig GetLevel1Config()
{
    LevelConfig config;

    config.tmxPath = "assets/maps/testmap.tmx";
    config.levelTestPath = "assets/maps/LevelTest.tmx";
    config.tilesetPath = "assets/maps/tileset.png";

    config.houseStartCol = 5;
    config.houseStartRow = 3;

    config.gridCols = 15;
    config.gridRows = 8;

    const bool furnitureLoaded = LoadFurnitureObjects(config.levelTestPath, config.furnitures);
    const bool doorsLoaded = LoadDoorObjects(config.tmxPath, config.houseStartCol, config.houseStartRow, config.gridCols, config.gridRows, config.specialCells);

    config.loaded = furnitureLoaded && doorsLoaded;

    std::cout
        << "\nLevelConfig loaded:"
        << "\nFurniture count: " << config.furnitures.size()
        << "\nSpecial cells: " << config.specialCells.size()<< "\n\n";

    return config;
}
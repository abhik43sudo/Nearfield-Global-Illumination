/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef TILE_MAP_H
#define TILE_MAP_H

// Tile specifies the position and size within a texture atlas.
struct Tile
{
    Tile():
    size(0.0f)
    { 
    }

    glm::vec2 position;
    float size;
};

// TileNode of a quad-tree that efficiently packs all tiles in a limited area.
struct TileNode
{
    TileNode():
        level(0),
        minLevel(0)
    {
        for(unsigned int i=0; i<4; i++)
        childIndices[i] = -1;
    }

    glm::vec2 position;
    int childIndices[4];
    unsigned int level;
    unsigned int minLevel;
};

float           gMapSize;
unsigned int    gLog2MapSize;
float           gMinAbsTileSize;
float           gMaxAbsTileSize;
unsigned int    gNumLevels;
TileNode       *gTileNodeList;
unsigned int    gNumNodes; 
unsigned int    gNodeIndex;
TileNode       *gFoundNode;

static unsigned int GetLog2(float x)
{
    return (unsigned int)(ceil(log(x)/log(2.0f)));
}

void TileMapRelease()
{
    SAFE_DELETE_ARRAY(gTileNodeList);
}

void TileMapBuildTree(TileNode &parentNode, unsigned int level)
{
    level++;
    if(level == gNumLevels)
        return;

    for(unsigned int i=0; i<4; i++)
    {
        parentNode.childIndices[i] = ++gNodeIndex;
        //assert(gNodeIndex < gNumNodes);
        TileNode &currentNode = gTileNodeList[parentNode.childIndices[i]];
        unsigned int denominator = 1 << level;
        const float size = 1.0f/((float)denominator);
        glm::vec2 offsets[4] = { glm::vec2(-size, size), glm::vec2(-size, -size),  glm::vec2(size, -size),  glm::vec2(size, size) };
        currentNode.position = parentNode.position+offsets[i]; 
        currentNode.level = level;
        currentNode.minLevel = 0;
        TileMapBuildTree(currentNode, level);
    }
}

void TileMapClear()
{
    for(unsigned int i=0; i<gNumNodes; i++)
        gTileNodeList[i].minLevel = 0;
}

void TileMapFindNode(TileNode &parentNode, unsigned int level)
{
    if(gFoundNode)
        return;

    for(unsigned int i=0; i<4; i++)
    {
        if(gFoundNode)
        return;

        int childIndex = parentNode.childIndices[i];
        if(childIndex < 0)
        return;

        TileNode &currentNode = gTileNodeList[childIndex];
        if(level < currentNode.minLevel)
        continue;
        
        if(level == currentNode.level)
        {
        parentNode.minLevel = level;
        currentNode.minLevel = gNumLevels;
        gFoundNode = &currentNode;
        return;
        }

        TileMapFindNode(currentNode, level);
    }
}

bool TileMapGetTile(float size, Tile &tile)
{
    CLAMP(size, gMinAbsTileSize, gMaxAbsTileSize);
    unsigned int requiredLevel = gLog2MapSize-GetLog2(size);

    gFoundNode = NULL;
    TileNode &rootNode = gTileNodeList[0];
    TileMapFindNode(rootNode, requiredLevel);
    if(!gFoundNode)
        return false;

    tile.position = gFoundNode->position;
    tile.size = size/gMapSize;

    return true;
}

bool TileMapInit(unsigned int mapSize, unsigned int maxAbsTileSize, unsigned int numLevels)
{
    if((!IS_POWEROF2(mapSize)) ||(numLevels < 1) || (maxAbsTileSize > mapSize) || (maxAbsTileSize < 16.0f))
        return false;

    gMapSize = (float)mapSize; 
    gLog2MapSize   = GetLog2(gMapSize);
    gMaxAbsTileSize = (float)maxAbsTileSize;
    gNumLevels = numLevels;

    gMinAbsTileSize = gMapSize;
    for(unsigned int i=0; i<(numLevels-1); i++)
        gMinAbsTileSize *= 0.5f;
    if((gMinAbsTileSize < 16.0f) || (gMinAbsTileSize > maxAbsTileSize))
        return false;

    gNumNodes = 1;
    unsigned int multiplier = 1;
    for(unsigned int i=1; i<numLevels; i++)
    {
        multiplier *= 4;
        gNumNodes += multiplier;
    }
    gTileNodeList = new TileNode[gNumNodes];
    if(!gTileNodeList)
        return false;

    TileNode &rootNode = gTileNodeList[gNodeIndex];
    //rootNode.position.SetZero(); 
    rootNode.position.x = 0;
    rootNode.position.y = 0;
    rootNode.level = 0;
    rootNode.minLevel = 0;
    TileMapBuildTree(rootNode, 0);

    return true;
}


#endif
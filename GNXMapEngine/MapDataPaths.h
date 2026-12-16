#pragma once

#include <filesystem>

struct MapDataPaths
{
    std::filesystem::path image;
    std::filesystem::path terrain;

    bool HasRootTiles() const;
};

MapDataPaths ResolveMapDataPaths();

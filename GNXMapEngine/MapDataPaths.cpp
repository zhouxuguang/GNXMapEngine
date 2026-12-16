#include "MapDataPaths.h"
#include "Runtime/BaseLib/include/SystemInfo.h"

#include <cstdlib>
#include <system_error>

namespace fs = std::filesystem;

namespace
{
bool IsFile(const fs::path& path)
{
    std::error_code error;
    return fs::is_regular_file(path, error);
}

fs::path ConfiguredPath(const char* variable)
{
    const char* value = std::getenv(variable);
    return value && *value ? fs::absolute(fs::path(value)).lexically_normal() : fs::path{};
}

MapDataPaths WithDefaultLayers(MapDataPaths paths, const fs::path& directory)
{
    if (paths.image.empty())
        paths.image = directory / "image";
    if (paths.terrain.empty())
        paths.terrain = directory / "terrain";
    return paths;
}

MapDataPaths FindInParents(const MapDataPaths& overrides, fs::path directory)
{
    while (!directory.empty())
    {
        MapDataPaths paths = WithDefaultLayers(overrides, directory / "map-data");
        if (paths.HasRootTiles())
            return paths;
        if (directory == directory.parent_path())
            break;
        directory = directory.parent_path();
    }
    return {};
}
}

bool MapDataPaths::HasRootTiles() const
{
    if (image.empty() || terrain.empty())
        return false;
    for (const char* hemisphere : {"0/0", "0/1"})
    {
        const fs::path imageRoot = image / hemisphere;
        if ((!IsFile(imageRoot / "0.jpg") && !IsFile(imageRoot / "0..jpg")) ||
            !IsFile(terrain / hemisphere / "0.terrain"))
        {
            return false;
        }
    }
    return true;
}

MapDataPaths ResolveMapDataPaths()
{
    const MapDataPaths overrides{ConfiguredPath("GNX_MAP_IMAGE_TILES"), ConfiguredPath("GNX_MAP_TERRAIN_TILES")};
    if (!overrides.image.empty() && !overrides.terrain.empty())
        return overrides;

    if (const fs::path configured = ConfiguredPath("GNX_MAP_DATA_DIR"); !configured.empty())
        return WithDefaultLayers(overrides, configured);

    std::error_code error;
    fs::path executable(baselib::GetExePath());
    if (!executable.empty() && !fs::is_directory(executable, error))
        executable = executable.parent_path();
    MapDataPaths paths = FindInParents(overrides, executable);
    if (paths.HasRootTiles())
        return paths;
    return FindInParents(overrides, fs::current_path(error));
}

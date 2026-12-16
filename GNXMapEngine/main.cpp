#include "MapApplication.h"
#include "Runtime/GNXEngine/include/GNXMain.h"

#include <cstdio>
#include <utility>

int main(int argc, char *argv[])
{
    MapDataPaths dataPaths = ResolveMapDataPaths();
    if (!dataPaths.HasRootTiles())
    {
        std::fprintf(stderr, "Map tiles missing. Run scripts/Download-MapData.ps1 or set GNX_MAP_DATA_DIR.\n");
        if (!dataPaths.image.empty() || !dataPaths.terrain.empty())
        {
            std::fprintf(stderr, "Image tiles: %s\nTerrain tiles: %s\n",
                         dataPaths.image.string().c_str(), dataPaths.terrain.string().c_str());
        }
        return 1;
    }
    std::printf("Image tiles: %s\nTerrain tiles: %s\n",
                dataPaths.image.string().c_str(), dataPaths.terrain.string().c_str());

    GNXEngine::WindowProps props("GNXMapEngine", 1280U, 720U);
    MapApplication app(props, std::move(dataPaths));
    app.RunLoop();
    // 自动化截图失败时返回非 0，便于批处理脚本判断
    return app.GetExitCode();
}

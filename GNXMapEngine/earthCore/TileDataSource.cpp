#include "TileDataSource.h"
#include "TiledImage.h"

#include <array>
#include <filesystem>
#include <fstream>

EARTH_CORE_NAMESPACE_BEGIN

TileDataSource::TileDataSource(const std::string& dataPath, const std::string& extName)
    : mDataPath(dataPath), mExtName(extName)
{
}

TileDataSource::~TileDataSource() = default;

ObjectBasePtr TileDataSource::ReadTile(const QuadTileID& tileID)
{
    const std::filesystem::path directory = std::filesystem::path(mDataPath) /
        std::to_string(tileID.level) / std::to_string(tileID.x);
    const std::string name = std::to_string(tileID.y);
    const std::filesystem::path path = directory / (name + "." + mExtName);

    if (mExtName == "terrain")
    {
        std::ifstream input(path, std::ios::binary);
        std::array<unsigned char, DEM_WIDTH * DEM_HEIGHT * 2> bytes;
        if (!input.read(reinterpret_cast<char*>(bytes.data()), bytes.size()))
            return nullptr;

        auto tile = std::make_shared<TiledImage>();
        for (size_t y = 0; y < DEM_HEIGHT; ++y)
        {
            const size_t sourceRow = DEM_HEIGHT - 1 - y;
            for (size_t x = 0; x < DEM_WIDTH; ++x)
            {
                const size_t offset = (sourceRow * DEM_WIDTH + x) * 2;
                const int encoded = bytes[offset] | (bytes[offset + 1] << 8);
                const int sample = encoded >= 0x8000 ? encoded - 0x10000 : encoded;
                tile->heightData[y * DEM_WIDTH + x] =
                    static_cast<float>(sample * DEM_SAMPLE_SCALE + DEM_SAMPLE_OFFSET);
            }
        }
        return tile;
    }

    auto tile = std::make_shared<TiledImage>();
    if (imagecodec::ImageDecoder::DecodeFile(path.string().c_str(), &tile->image))
        return tile;

    const auto legacyPath = directory / (name + ".." + mExtName);
    if (imagecodec::ImageDecoder::DecodeFile(legacyPath.string().c_str(), &tile->image))
        return tile;
    return nullptr;
}

EARTH_CORE_NAMESPACE_END

#include "scan.hpp"

#include <unordered_set>
#include <iostream>

namespace fs = std::filesystem;

// If we process symlinks, paths may repeat so we will store absolute paths that we've
// processed already in a set (there is std::filesystem::recursive_directory_iterator but
// it doesn't handle symlink loops either so we're just gonna do that ourselves)
using PathCache = std::unordered_set<fs::path>;

// Dunno if thats best way of doing it, but for proof of concept this will do
static std::unordered_set<fs::path> audio_extensions = {
    ".mp3",
    ".ogg",
    ".wav",
    // TODO - more extensions
};

static std::unordered_set<fs::path> video_extensions = {
    ".mp4",
    ".mpg",
    ".webm",
    // TODO - more extensions
};

static std::unordered_set<fs::path> image_extensions = {
    ".jpeg",
    ".png",
    ".jpg",
    // TODO - more extensions
};

// Check file type and add it into scan results (if it fits any category)
static void checkFile(const fs::path &path, ScanResults &results)
{
    fs::path extension = path.extension();

    if (image_extensions.count(extension) != 0)
        results.images.push_back(path);
    else if (audio_extensions.count(extension) != 0)
        results.audio.push_back(path);
    else if (video_extensions.count(extension) != 0)
        results.video.push_back(path);
}

static void doScanInternal(fs::path path, ScanResults &results, PathCache &cache)
{
    path = fs::canonical(path);

    // Checked this one already
    if (cache.count(path) != 0)
        return;

    cache.insert(path);

    for (auto &entry: fs::directory_iterator(path))
    {
        fs::path file_path = entry.path();

        // Resolve symlink if necessary
        if (fs::is_symlink(file_path))
            file_path = fs::read_symlink(file_path);

        if (fs::is_regular_file(file_path))
        {
            // If a file, classify and potentially add to results
            checkFile(file_path, results);
        }
        else if (fs::is_directory(file_path))
        {
            try
            {
                // If a directory, continue scanning recursively
                doScanInternal(file_path, results, cache);
            }
            catch (const fs::filesystem_error &err)
            {
                std::cerr<<"Error while scanning "<<path<<": "<<file_path<<": "<<err.what()<<std::endl;
            }
        }
    }
}

ScanResults doScan(const fs::path &path)
{
    ScanResults results {};
    PathCache cache {};

    doScanInternal(path, results, cache);

    return results;
}

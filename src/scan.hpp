#pragma once

#include <filesystem>
#include <list>

struct ScanResults
{
    std::list<std::filesystem::path> audio;
    std::list<std::filesystem::path> video;
    std::list<std::filesystem::path> images;
};

// Scan directory recursively for media files
ScanResults doScan(const std::filesystem::path &path);

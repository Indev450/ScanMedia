#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <thread>
#include <chrono>

#include "scan.hpp"

namespace fs = std::filesystem;

// Very basic option parsing
struct Options
{
    bool help = false;
    char *path = nullptr;
    std::chrono::duration<double> interval = std::chrono::seconds(60);
};

// Returns option index if it was given in arguments, otherwise returns -1
static int optionIndex(int argc, char *argv[], const char *name)
{
    for (int i = 1; i < argc; ++i)
    {
        if (strcmp(argv[i], name) == 0)
        {
            return i;
        }
    }

    return -1;
}

// Returns argument value for given key, or null if argument wasn't specified
static char *option(int argc, char *argv[], const char *name)
{
    int i = optionIndex(argc, argv, name);

    if (i != -1 && i < argc-1)
    {
        return argv[i+1];
    }

    return nullptr;
}

static Options parseOptions(int argc, char *argv[])
{
    Options options {};

    options.path = std::getenv("HOME");

    char *arg;

    if ((arg = option(argc, argv, "--path")) != nullptr)
    {
        // TODO - maybe check if directory exists?
        options.path = arg;
    }

    if ((arg = option(argc, argv, "--interval")) != nullptr)
    {
        // TODO - may need to check if interval is actually valid
        options.interval = std::chrono::seconds(std::atoi(arg));
    }

    if (optionIndex(argc, argv, "--help") != -1)
    {
        options.help = true;
    }

    return options;
}

// Write list of paths separated by comma
static void writeList(std::ostream &os, const std::list<fs::path> &paths)
{
    size_t i = 0;
    for (auto it = paths.cbegin(); it != paths.cend(); ++it, ++i)
    {
        os<<std::quoted(it->string());

        if (i != paths.size()-1)
            os<<", ";
    }
}

static void writeResult(std::ostream &os, ScanResults &results)
{
    os<<"{"<<std::endl;

    os<<"\t\"audio\": [";
    writeList(os, results.audio);
    os<<"],"<<std::endl;

    os<<"\t\"video\": [";
    writeList(os, results.video);
    os<<"],"<<std::endl;

    os<<"\t\"images\": [";
    writeList(os, results.images);
    os<<"]"<<std::endl;

    os<<"}"<<std::endl;
}

int main(int argc, char *argv[])
{
    Options options = parseOptions(argc, argv);

    if (options.help)
    {
        std::cout<<"Usage: "<<argv[0]<<" [options]"<<std::endl;
        std::cout<<"Options:"<<std::endl;
        std::cout<<"\t--help - print this message"<<std::endl;
        std::cout<<"\t--path <directory> - path to directory for scanning"<<std::endl;
        std::cout<<"\t--interval <seconds> - interval between scans"<<std::endl;
        return EXIT_FAILURE;
    }

    if (!options.path)
    {
        std::cout<<"Please specify a path"<<std::endl;
        return EXIT_FAILURE;
    }

    std::cout<<"Scanning "<<options.path<<" every "<<options.interval.count()<<" seconds"<<std::endl;

    while (true)
    {
        ScanResults results = doScan(options.path);

        std::ofstream file(fs::path(options.path) / ".media_files");

        writeResult(file, results);

        file.close();

        std::this_thread::sleep_for(options.interval);
    }

    return EXIT_SUCCESS;
}

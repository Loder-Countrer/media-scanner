#include <cstdlib>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

int main()
{
    const char* homePath = std::getenv("HOME");

    if (homePath == nullptr)
    {
        std::cerr << "Error: HOME variable not found" << std::endl;
        return 1;
    }

    std::cout << "Scanning directory: " << homePath << std::endl;

    try
    {
        for (const auto& entry : fs::recursive_directory_iterator(
                 homePath,
                 fs::directory_options::skip_permission_denied))
        {
            if (entry.is_regular_file())
            {
                std::cout << entry.path() << std::endl;
            }
        }
    }
    catch (const fs::filesystem_error& error)
    {
        std::cerr << "Filesystem error: "
                  << error.what() << std::endl;
    }

    return 0;
}

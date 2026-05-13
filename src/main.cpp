#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>

namespace fs = std::filesystem;

std::string toLower(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return text;
}

bool hasExtension(const std::string& extension,
                  const std::unordered_set<std::string>& extensions)
{
    return extensions.find(extension) != extensions.end();
}

std::string jsonEscape(const std::string& text)
{
    std::string result;

    for (char c : text)
    {
        if (c == '\\')
        {
            result += "\\\\";
        }
        else if (c == '"')
        {
            result += "\\\"";
        }
        else
        {
            result += c;
        }
    }

    return result;
}

void writeJsonArray(std::ofstream& file,
                    const std::string& name,
                    const std::vector<std::string>& values,
                    bool addComma)
{
    file << "  \"" << name << "\": [";

    for (size_t i = 0; i < values.size(); ++i)
    {
        file << "\"" << jsonEscape(values[i]) << "\"";

        if (i + 1 < values.size())
        {
            file << ", ";
        }
    }

    file << "]";

    if (addComma)
    {
        file << ",";
    }

    file << "\n";
}

int main()
{
    const int scanIntervalSeconds = 30;

    const char* homePath = std::getenv("HOME");

    if (homePath == nullptr)
    {
        std::cerr << "Error: HOME environment variable is not set" << std::endl;
        return 1;
    }

    const std::unordered_set<std::string> audioExtensions = {
        ".mp3", ".wav", ".flac", ".ogg", ".aac", ".m4a"
    };

    const std::unordered_set<std::string> videoExtensions = {
        ".mp4", ".mkv", ".avi", ".mpg", ".mpeg", ".mov", ".webm"
    };

    const std::unordered_set<std::string> imageExtensions = {
        ".jpg", ".jpeg", ".png", ".bmp", ".gif", ".webp"
    };

    while (true)
    {
        std::vector<std::string> audioFiles;
        std::vector<std::string> videoFiles;
        std::vector<std::string> imageFiles;

        std::cout << "Scanning home directory: " << homePath << std::endl;

        try
        {
            for (const auto& entry : fs::recursive_directory_iterator(
                     homePath,
                     fs::directory_options::skip_permission_denied))
            {
                try
                {
                    if (!entry.is_regular_file())
                    {
                        continue;
                    }

                    std::string extension =
                        toLower(entry.path().extension().string());

                    std::string relativePath =
                        fs::relative(entry.path(), homePath).string();

                    if (hasExtension(extension, audioExtensions))
                    {
                        audioFiles.push_back(relativePath);
                    }
                    else if (hasExtension(extension, videoExtensions))
                    {
                        videoFiles.push_back(relativePath);
                    }
                    else if (hasExtension(extension, imageExtensions))
                    {
                        imageFiles.push_back(relativePath);
                    }
                }
                catch (const fs::filesystem_error& error)
                {
                    std::cerr << "Skip file error: "
                              << error.what() << std::endl;
                }
            }
        }
        catch (const fs::filesystem_error& error)
        {
            std::cerr << "Directory scan error: "
                      << error.what() << std::endl;
        }

        fs::path outputPath = fs::path(homePath) / ".media_files";

        std::ofstream outputFile(outputPath);

        if (!outputFile.is_open())
        {
            std::cerr << "Error: cannot open output file: "
                      << outputPath << std::endl;
            return 1;
        }

        outputFile << "{\n";
        writeJsonArray(outputFile, "audio", audioFiles, true);
        writeJsonArray(outputFile, "video", videoFiles, true);
        writeJsonArray(outputFile, "images", imageFiles, false);
        outputFile << "}\n";

        outputFile.close();

        std::cout << "Scan completed." << std::endl;
        std::cout << "Audio files: " << audioFiles.size() << std::endl;
        std::cout << "Video files: " << videoFiles.size() << std::endl;
        std::cout << "Image files: " << imageFiles.size() << std::endl;
        std::cout << "Result saved to: " << outputPath << std::endl;

        std::cout << "Waiting "
                  << scanIntervalSeconds
                  << " seconds before next scan..."
                  << std::endl;

        std::this_thread::sleep_for(
            std::chrono::seconds(scanIntervalSeconds));
    }

    return 0;
}

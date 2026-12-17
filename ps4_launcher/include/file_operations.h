#pragma once

#include <string>
#include <vector>

namespace ps4launcher {

class FileOperations {
public:
    FileOperations();
    ~FileOperations();

    bool copyDirectory(const std::string& src, const std::string& dst);
    bool copyFile(const std::string& src, const std::string& dst);
    bool createDirectory(const std::string& path);
    bool removeDirectory(const std::string& path);
    bool fileExists(const std::string& path);
    bool directoryExists(const std::string& path);
    size_t getFileSize(const std::string& path);
    std::vector<std::string> listDirectory(const std::string& path);
    std::string getExtension(const std::string& path);
    std::string getFileName(const std::string& path);
    std::string getDirectoryName(const std::string& path);
    bool isDirectory(const std::string& path);

    // PS4 specific
    bool mountUSB();
    bool unmountUSB();
    std::vector<std::string> getMountedDevices();

    // Progress callback
    using ProgressCallback = std::function<void(float progress, const std::string& current_file)>;
    void setProgressCallback(ProgressCallback callback);

private:
    ProgressCallback progress_callback_;
    void reportProgress(float progress, const std::string& current_file);
    bool copyRecursive(const std::string& src, const std::string& dst);
};

} // namespace ps4launcher
#include "file_operations.h"

#include <orbisFile.h>
#include <debugnet.h>

#include <cstdio>
#include <cstring>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>

namespace ps4launcher {

FileOperations::FileOperations() {
}

FileOperations::~FileOperations() {
}

bool FileOperations::copyDirectory(const std::string& src, const std::string& dst) {
    debugNetPrintf(INFO, "[FileOps] Copying directory: %s -> %s\n", src.c_str(), dst.c_str());

    if (!createDirectory(dst)) {
        debugNetPrintf(ERROR, "[FileOps] Failed to create destination directory: %s\n", dst.c_str());
        return false;
    }

    return copyRecursive(src, dst);
}

bool FileOperations::copyRecursive(const std::string& src, const std::string& dst) {
    DIR* dir = opendir(src.c_str());
    if (!dir) {
        debugNetPrintf(ERROR, "[FileOps] Failed to open directory: %s\n", src.c_str());
        return false;
    }

    struct dirent* entry;
    size_t total_files = 0;
    size_t copied_files = 0;

    // First pass: count files
    DIR* count_dir = opendir(src.c_str());
    if (count_dir) {
        struct dirent* count_entry;
        while ((count_entry = readdir(count_dir)) != nullptr) {
            std::string name = count_entry->d_name;
            if (name != "." && name != "..") {
                total_files++;
            }
        }
        closedir(count_dir);
    }

    // Second pass: copy files
    while ((entry = readdir(dir)) != nullptr) {
        std::string name = entry->d_name;
        if (name == "." || name == "..") continue;

        std::string src_path = src + "/" + name;
        std::string dst_path = dst + "/" + name;

        struct stat st;
        if (stat(src_path.c_str(), &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                if (!copyRecursive(src_path, dst_path)) {
                    closedir(dir);
                    return false;
                }
            } else {
                if (!copyFile(src_path, dst_path)) {
                    closedir(dir);
                    return false;
                }
                copied_files++;
                reportProgress(static_cast<float>(copied_files) / total_files, name);
            }
        }
    }

    closedir(dir);
    return true;
}

bool FileOperations::copyFile(const std::string& src, const std::string& dst) {
    FILE* src_file = fopen(src.c_str(), "rb");
    if (!src_file) {
        debugNetPrintf(ERROR, "[FileOps] Failed to open source file: %s\n", src.c_str());
        return false;
    }

    FILE* dst_file = fopen(dst.c_str(), "wb");
    if (!dst_file) {
        fclose(src_file);
        debugNetPrintf(ERROR, "[FileOps] Failed to open destination file: %s\n", dst.c_str());
        return false;
    }

    constexpr size_t BUFFER_SIZE = 64 * 1024;
    char buffer[BUFFER_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, src_file)) > 0) {
        size_t bytes_written = fwrite(buffer, 1, bytes_read, dst_file);
        if (bytes_written != bytes_read) {
            debugNetPrintf(ERROR, "[FileOps] Write error copying %s\n", src.c_str());
            fclose(src_file);
            fclose(dst_file);
            return false;
        }
    }

    fclose(src_file);
    fclose(dst_file);
    return true;
}

bool FileOperations::createDirectory(const std::string& path) {
    // Create directory with full permissions
    int result = mkdir(path.c_str(), 0777);
    if (result == 0) {
        return true;
    }

    // Check if it already exists
    if (errno == EEXIST) {
        return directoryExists(path);
    }

    debugNetPrintf(ERROR, "[FileOps] Failed to create directory: %s (errno: %d)\n", path.c_str(), errno);
    return false;
}

bool FileOperations::removeDirectory(const std::string& path) {
    DIR* dir = opendir(path.c_str());
    if (!dir) {
        return false;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string name = entry->d_name;
        if (name == "." || name == "..") continue;

        std::string full_path = path + "/" + name;

        struct stat st;
        if (stat(full_path.c_str(), &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                removeDirectory(full_path);
            } else {
                unlink(full_path.c_str());
            }
        }
    }

    closedir(dir);
    return rmdir(path.c_str()) == 0;
}

bool FileOperations::fileExists(const std::string& path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}

bool FileOperations::directoryExists(const std::string& path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

size_t FileOperations::getFileSize(const std::string& path) {
    struct stat st;
    if (stat(path.c_str(), &st) == 0) {
        return st.st_size;
    }
    return 0;
}

std::vector<std::string> FileOperations::listDirectory(const std::string& path) {
    std::vector<std::string> entries;

    DIR* dir = opendir(path.c_str());
    if (!dir) {
        return entries;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string name = entry->d_name;
        if (name != "." && name != "..") {
            entries.push_back(name);
        }
    }

    closedir(dir);
    return entries;
}

std::string FileOperations::getExtension(const std::string& path) {
    size_t pos = path.find_last_of('.');
    if (pos != std::string::npos) {
        return path.substr(pos + 1);
    }
    return "";
}

std::string FileOperations::getFileName(const std::string& path) {
    size_t pos = path.find_last_of('/');
    if (pos != std::string::npos) {
        return path.substr(pos + 1);
    }
    return path;
}

std::string FileOperations::getDirectoryName(const std::string& path) {
    size_t pos = path.find_last_of('/');
    if (pos != std::string::npos) {
        return path.substr(0, pos);
    }
    return "";
}

bool FileOperations::isDirectory(const std::string& path) {
    return directoryExists(path);
}

bool FileOperations::mountUSB() {
    // PS4 USB mounting is typically handled by the system
    // This is a placeholder for any custom mount logic
    return directoryExists("/mnt/usb0") || directoryExists("/mnt/usb1");
}

bool FileOperations::unmountUSB() {
    // Typically not needed for homebrew
    return true;
}

std::vector<std::string> FileOperations::getMountedDevices() {
    std::vector<std::string> devices;

    // Check common mount points
    std::vector<std::string> mount_points = {
        "/mnt/usb0", "/mnt/usb1", "/mnt/usb2", "/mnt/usb3",
        "/mnt/sd0", "/mnt/sd1",
        "/data", "/user"
    };

    for (const auto& mp : mount_points) {
        if (directoryExists(mp)) {
            devices.push_back(mp);
        }
    }

    return devices;
}

void FileOperations::setProgressCallback(ProgressCallback callback) {
    progress_callback_ = callback;
}

void FileOperations::reportProgress(float progress, const std::string& current_file) {
    if (progress_callback_) {
        progress_callback_(progress, current_file);
    }
}

} // namespace ps4launcher
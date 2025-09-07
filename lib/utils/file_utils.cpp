#include "file_utils.h"
#include <filesystem>
#include <QDebug>
#include <algorithm>

std::vector<QString> getFilesWithExtensions(const QString& directoryPath, const std::vector<QString>& extensions) {
    std::vector<QString> foundFiles;
    try {
        for (const auto& entry : std::filesystem::recursive_directory_iterator(directoryPath.toStdString())) {
            if (entry.is_regular_file()) {
                QString ext = QString::fromStdString(entry.path().extension().string());
                if (std::find(extensions.begin(), extensions.end(), ext) != extensions.end()) {
                    foundFiles.push_back(QString::fromStdString(entry.path().string()));
                }
            }
        }
    } catch (const std::filesystem::filesystem_error& e) {
        qWarning("Filesystem error: %s", e.what());
    }
    return foundFiles;
}

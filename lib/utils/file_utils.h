#pragma once
#include <vector>
#include <QString>

// Utility function to recursively get files with a given extension
std::vector<QString> getFilesWithExtensions(const QString& directoryPath, const std::vector<QString>& extensions);

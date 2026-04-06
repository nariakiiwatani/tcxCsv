#include "tcxCsvReader.h"
#include <fstream>

namespace tcx::csv {

const string CsvReader::empty_;

bool CsvReader::load(const string& path) {
    string fullPath = getDataPath(path);
    std::ifstream file(fullPath);
    if (!file.is_open()) {
        logError() << "tcxCsv: Failed to open " << path;
        return false;
    }

    headers_.clear();
    rows_.clear();
    columnMap_.clear();

    string line;

    // Read header
    if (!std::getline(file, line)) return false;
    headers_ = splitString(line, ",");
    for (int i = 0; i < static_cast<int>(headers_.size()); i++) {
        columnMap_[headers_[i]] = i;
    }

    // Read rows
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        rows_.push_back(splitString(line, ","));
    }

    logNotice() << "tcxCsv: Loaded " << path << " (" << numRows() << " rows, " << numCols() << " cols)";
    return true;
}

int CsvReader::columnIndex(const string& name) const {
    auto it = columnMap_.find(name);
    return (it != columnMap_.end()) ? it->second : -1;
}

const string& CsvReader::get(int row, const string& column) const {
    int col = columnIndex(column);
    if (col < 0 || row < 0 || row >= numRows()) return empty_;
    return rows_[row][col];
}

float CsvReader::getFloat(int row, const string& column) const {
    const string& v = get(row, column);
    return v.empty() ? 0.0f : toFloat(v);
}

int CsvReader::getInt(int row, const string& column) const {
    const string& v = get(row, column);
    return v.empty() ? 0 : toInt(v);
}

} // namespace tcx::csv

#include "tcxCsvReader.h"
#include <fstream>

namespace tcx::csv {

const string CsvReader::empty_;

bool CsvReader::load(const string& path, const LoadSettings& settings) {
    string fullPath = getDataPath(path);
    std::ifstream file(fullPath);
    if (!file.is_open()) {
        logError() << "tcxCsv: Failed to open " << path;
        return false;
    }

    colNames_.clear();
    rowNames_.clear();
    rows_.clear();
    colMap_.clear();
    rowMap_.clear();

    string line;

    // Read column names from first row, or generate numeric names
    if (settings.firstRowAsName) {
        if (!std::getline(file, line)) return false;
        colNames_ = splitString(line, settings.separator);
    }

    // Read rows
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        auto fields = splitString(line, settings.separator);

        if (!settings.firstRowAsName && colNames_.empty()) {
            for (int i = 0; i < static_cast<int>(fields.size()); i++) {
                colNames_.push_back(std::to_string(i));
            }
        }

        rows_.push_back(fields);
    }

    // Extract first column as row names if requested
    if (settings.firstColAsName) {
        if (!colNames_.empty()) {
            colNames_.erase(colNames_.begin());
        }
        for (int i = 0; i < static_cast<int>(rows_.size()); i++) {
            auto& r = rows_[i];
            if (!r.empty()) {
                rowNames_.push_back(r[0]);
                rowMap_[r[0]] = i;
                r.erase(r.begin());
            }
        }
    }

    // Build column map
    for (int i = 0; i < static_cast<int>(colNames_.size()); i++) {
        colMap_[colNames_[i]] = i;
    }

    logNotice() << "tcxCsv: Loaded " << path << " (" << numRows() << " rows, " << numCols() << " cols)";
    return true;
}

int CsvReader::colIndex(const string& name) const {
    auto it = colMap_.find(name);
    return (it != colMap_.end()) ? it->second : -1;
}

int CsvReader::rowIndex(const string& name) const {
    auto it = rowMap_.find(name);
    return (it != rowMap_.end()) ? it->second : -1;
}

const string& CsvReader::get(int row, const string& col) const {
    int c = colIndex(col);
    if (c < 0 || row < 0 || row >= numRows()) return empty_;
    return rows_[row][c];
}

float CsvReader::getFloat(int row, const string& col) const {
    const string& v = get(row, col);
    return v.empty() ? 0.0f : toFloat(v);
}

int CsvReader::getInt(int row, const string& col) const {
    const string& v = get(row, col);
    return v.empty() ? 0 : toInt(v);
}

const string& CsvReader::get(const string& row, const string& col) const {
    int r = rowIndex(row);
    if (r < 0) return empty_;
    return get(r, col);
}

float CsvReader::getFloat(const string& row, const string& col) const {
    const string& v = get(row, col);
    return v.empty() ? 0.0f : toFloat(v);
}

int CsvReader::getInt(const string& row, const string& col) const {
    const string& v = get(row, col);
    return v.empty() ? 0 : toInt(v);
}

const string& CsvReader::get(const string& row, int col) const {
    int r = rowIndex(row);
    if (r < 0 || col < 0 || col >= numCols()) return empty_;
    return rows_[r][col];
}

float CsvReader::getFloat(const string& row, int col) const {
    const string& v = get(row, col);
    return v.empty() ? 0.0f : toFloat(v);
}

int CsvReader::getInt(const string& row, int col) const {
    const string& v = get(row, col);
    return v.empty() ? 0 : toInt(v);
}

} // namespace tcx::csv

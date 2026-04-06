#pragma once

#include <TrussC.h>
#include <string>
#include <vector>
#include <map>

namespace tcx::csv {

using namespace std;
using namespace tc;
using namespace trussc;

struct LoadSettings {
    bool firstRowAsName = true;
    bool firstColAsName = false;
    string separator = ",";
};

class CsvReader {
public:
    // Load CSV from data directory (resolves via getDataPath)
    bool load(const string& path, const LoadSettings& settings = LoadSettings{});

    // Access
    int numRows() const { return static_cast<int>(rows_.size()); }
    int numCols() const { return static_cast<int>(colNames_.size()); }
    const vector<string>& colNames() const { return colNames_; }
    const vector<string>& rowNames() const { return rowNames_; }
    const vector<string>& row(int index) const { return rows_[index]; }

    // Get field by row index and column name
    const string& get(int row, const string& col) const;
    float getFloat(int row, const string& col) const;
    int getInt(int row, const string& col) const;

    // Get field by row index and column index
    const string& get(int row, int col) const { return rows_[row][col]; }
    float getFloat(int row, int col) const { return toFloat(rows_[row][col]); }
    int getInt(int row, int col) const { return toInt(rows_[row][col]); }

    // Get field by row name and column name
    const string& get(const string& row, const string& col) const;
    float getFloat(const string& row, const string& col) const;
    int getInt(const string& row, const string& col) const;

    // Get field by row name and column index
    const string& get(const string& row, int col) const;
    float getFloat(const string& row, int col) const;
    int getInt(const string& row, int col) const;

    // Find column index by name (-1 if not found)
    int colIndex(const string& name) const;
    // Find row index by name (-1 if not found)
    int rowIndex(const string& name) const;

private:
    vector<string> colNames_;
    vector<string> rowNames_;
    vector<vector<string>> rows_;
    map<string, int> colMap_;
    map<string, int> rowMap_;

    static const string empty_;
};

} // namespace tcx::csv

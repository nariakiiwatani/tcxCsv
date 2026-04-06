#pragma once

#include <TrussC.h>
#include <string>
#include <vector>
#include <map>

namespace tcx::csv {

using namespace std;
using namespace tc;
using namespace trussc;

class CsvReader {
public:
    // Load CSV from data directory (resolves via getDataPath)
    bool load(const string& path);

    // Access
    int numRows() const { return static_cast<int>(rows_.size()); }
    int numCols() const { return static_cast<int>(headers_.size()); }
    const vector<string>& headers() const { return headers_; }
    const vector<string>& row(int index) const { return rows_[index]; }

    // Get field by row index and column name
    const string& get(int row, const string& column) const;
    float getFloat(int row, const string& column) const;
    int getInt(int row, const string& column) const;

    // Get field by row index and column index
    const string& get(int row, int col) const { return rows_[row][col]; }
    float getFloat(int row, int col) const { return toFloat(rows_[row][col]); }
    int getInt(int row, int col) const { return toInt(rows_[row][col]); }

    // Find column index by name (-1 if not found)
    int columnIndex(const string& name) const;

private:
    vector<string> headers_;
    vector<vector<string>> rows_;
    map<string, int> columnMap_;

    static const string empty_;
};

} // namespace tcx::csv

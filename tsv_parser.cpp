#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

vector<string> split(const string& line, char delim) {
    vector<string> result;
    string item;
    stringstream ss(line);

    while (getline(ss, item, delim))
        result.push_back(item);

    return result;
}

int main() {
    try {
        //ifstream file("test1_ok.tsv");
        //ifstream file("test2_ok.csv"); 
        //ifstream file("test3_bad_columns.txt");
        ifstream file("test4_bad_number.txt");
        if (!file)
            throw runtime_error("Couldn't open the file");

        string line;

        if (!getline(file, line))
            throw runtime_error("Empty file");

        char delim = (line.find('\t') != string::npos) ? '\t' : ',';
        vector<string> headers = split(line, delim);

        vector<vector<double>> data;
        size_t line_number = 1;

        while (getline(file, line)) {
            ++line_number;
            vector<string> tokens = split(line, delim);
            if (tokens.size() != headers.size()) {
                throw runtime_error(
                    "Invalid number of columns in line " +
                    to_string(line_number) +
                    " (expected " + to_string(headers.size()) +
                    ", got " + to_string(tokens.size()) + ")"
                );
            }

            vector<double> row;
            for (size_t i = 0; i < tokens.size(); ++i) {
                try {
                    row.push_back(stod(tokens[i]));
                }
                catch (const exception&) {
                    throw runtime_error(
                        "Invalid data type in line " +
                        to_string(line_number) +
                        ", column '" + headers[i] +
                        "', value '" + tokens[i] + "'"
                    );
                }
            }

            data.push_back(row);
        }

        // вывод
        for (const auto& h : headers)
            cout << h << "\t";
        cout << "\n";

        for (const auto& row : data) {
            for (double v : row)
                cout << v << "\t";
            cout << "\n";
        }
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}

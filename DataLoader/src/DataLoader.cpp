#include "../include/DataLoader.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <cerrno>
#include <string>
#include <climits>
#include <cmath>
using namespace std;

static unordered_map<string, string> config;
static vector<vector<string>> table;
static int tableCollumCount = 0 ;


static string Trim(const string s){
    size_t first = 0;
    while (first < s.size() && isspace(static_cast<unsigned char>(s[first]))){
        first++;
    }
    size_t last = s.size();
    while (last>first && isspace(static_cast<unsigned char>(s[last]))){
        last--;
    }

    return s.substr(first, last-first);
}

static bool IsComment(string& line){
    string newLine = Trim(line);
    if (newLine.empty()){
        return true;
    }else if(newLine.front()=='#' || newLine.front()==';'){
        return true;
    }
    return false;
}

static bool IsInt(const char* value, int& result){
    if (value==nullptr)
    {
       return false;
    }

    string newValue = Trim(value);
    if (newValue.empty())
    {
        return false;
    }

    errno = 0;
    char* last = nullptr;
    long number = strtol(newValue.c_str(), &last, 10);
    if (last == newValue.c_str() || *last != '\0' ||
        errno == ERANGE )
    {
        return false;
    }
    
    result = static_cast<int>(number);
    return true;

}

static bool IsDoulbe(const char* value, double& result){
    if(value==nullptr){
        return false;
    }
    string newValue = Trim(value);
    if (newValue.empty())
    {
        return false;
    }
    errno=0;
    char* last = nullptr;
    double number = strtod(newValue.c_str(), &last);
    if (newValue.c_str()==last || *last != '\0' || errno == ERANGE)
    {
        return false;
    }
    result = static_cast<double>(number);
    return true;
    
}
int DL_LoadConfig(const char* path){
    if (path==nullptr)
    {
        return 0;
    }
    ifstream file(path);
    if(file.is_open()==false){
        return 0;
    }
    //dung bien tam de tranh mat du lieu neu file bi loi
    unordered_map<string,string> tempConfig;
    string line;
    while (getline(file, line)) {
        if (IsComment(line)){
            continue;
        }

        size_t pos = line.find('=');

        string key = Trim(line.substr(0, pos));
        string value = Trim(line.substr(pos + 1, line.size()-(pos+1)));

        //kiem tra key
        if (key.empty()){
            return 0;
        }

        tempConfig[key] = value;
    }

    if (file.bad()) {
        return 0;
    }
    config.swap(tempConfig);
    return 1;
    
}

//gia tri kieu chuoi
const char* DL_getValueString(const char* key, const char* defaultValue){
    if (key==nullptr)
    {
        return defaultValue;
    }
    auto it = config.find(key);
    if (it==config.end())
    {
        return defaultValue;
    }
    return it->second.c_str();
    
}
int DL_getValueInt(const char* key, int defaultValue){
    if (key==nullptr)
    {
        return defaultValue;
    }
    auto it = config.find(key);
    if (it==config.end())
    {
        return defaultValue;
    }

    int result;
    bool checkInt = IsInt(it->second.c_str(), result);
    if (checkInt==false)
    {
        return defaultValue;
    }
    
    return result;
    
}

double DL_getValueDouble(const char* key, double defaultValue){
    if (key==nullptr)
    {
        return defaultValue;
    }
    auto it = config.find(key);
    if (it==config.end())
    {
       return defaultValue;
    }

    double result;
    bool checkDou = IsDoulbe(it->second.c_str(),result);
    if (checkDou==false)
    {
        return defaultValue;
    }
    return result;
    
}

//Read file -> Table
//Tach 1 dong thanh cot dua tren ki tu
static vector<string> SplitLine(const string& line, char character){
    vector<string> field;

    size_t first = 0;

    while (true) {
        size_t position = line.find(character, first);

        if (position == string::npos) {
            field.push_back(Trim(line.substr(first)));
            break;
        }

        field.push_back(Trim(line.substr(first, position - first)));

        first = position + 1;
    }

    return field;
}

//load file txt table
int DL_LoadTable(const char* path, char character){
    if (path == nullptr){
        return 0;
    }
    if (character == '\0'){
        return 0;
    }

    ifstream file(path);

    if (!file.is_open()){
        return 0;
    }

    vector<vector<string>> tempTable;

    string line;

    int expectedColumnCount = 0;
    bool headerFound = false;

    while (getline(file, line)){
        if (IsComment(line)) {
            continue;
        }

        vector<string> fields = SplitLine(line, character);

        //dong dau tien hop le la header
        if (!headerFound){
            expectedColumnCount = static_cast<int>(fields.size());

            if (expectedColumnCount == 0) {
                return 0;
            }

            headerFound = true;

            //bo qua header, khong luu vao tableData
            continue;
        }

        //kiem tra so cot cua cac dong
        if (static_cast<int>(fields.size()) != expectedColumnCount){
            return 0;
        }

        tempTable.push_back(fields);
    }

    if (file.bad() || !headerFound){
        return 0;
    }

    // Cap nhat table khi doc thanh cong
    table.swap(tempTable);

    tableCollumCount = expectedColumnCount;

    return 1;
}

//lay gia tri chuoi theo row va column
const char* DL_getFieldString(int row, int column){
    if (row < 0 || row >= static_cast<int>(table.size())){
        return nullptr;
    }

    if (column < 0 ||
        column >= static_cast<int>(table[row].size())){
        return nullptr;
    }

    return table[row][column].c_str();
}


//lay gia tri int theo row va column
int DL_getFieldint(int row, int column, int defaultValue){
    const char* value = DL_getFieldString(row, column);
    int result;

    if (!IsInt(value, result)){
        return defaultValue;
    }
    return result;
}


//lay gia tri double theo row va column
double DL_getFieldDouble(int row, int column, double defaultValue){
    const char* value = DL_getFieldString(row, column);
    double result;

    if (!IsDoulbe(value, result)) {
        return defaultValue;
    }

    return result;
}


int DL_getCountRow() {
    return static_cast<int>(table.size());
}

int DL_getCountColumn() {
    return tableCollumCount;
}

void DL_DeleteConfig() {
    config.clear();
}

void DL_DeleteTable() {
    table.clear();
    tableCollumCount = 0;
}

void DL_DeleteAll() {
    DL_DeleteConfig();
    DL_DeleteTable();
}
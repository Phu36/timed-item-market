#include <DataLoader.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <cerrno>
using namespace std;

static unordered_map<string, string> config;
static vector<vector<string>> table;
static int tableCollumCount = 0 ;

int DL_LoadConfig(char* path){

}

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

static bool IsInt(char* value, int& result){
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

static bool IsDoulbe(char* value, int& result){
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

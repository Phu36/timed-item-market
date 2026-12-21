#include <DataLoader.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>
using namespace std;

static unordered_map<string, string> config;
static vector<vector<string>> table;
static int tableCollumCount = 0 ;

int DL_LoadConfig(char* path){

}

static string trim(const string s){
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

static bool isComment(string& line){
    string newLine = trim(line);
    if (newLine.empty()){
        return true;
    }else if(newLine.front()=='#' || newLine.front()==';'){
        return true;
    }
    return false;
}

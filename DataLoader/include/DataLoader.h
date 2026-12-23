
#pragma once

#ifdef DL_STATIC_TEST
    #define DL_API
#elif defined(_WIN32)
    #ifdef DL_EXPORT
        #define DL_API __declspec(dllexport)
    #else
        #define DL_API __declspec(dllimport)
    #endif
#else
    #define DL_API
#endif

#ifdef __cplusplus
    extern "C"{
#endif

//load file txt
DL_API int DL_LoadConfig(const char* path);
DL_API int DL_getValueInt(const char* key, int defaultValue);
DL_API const char* DL_getValueString(const char* key, const char* defaultValue);
DL_API double DL_getValueDouble(const char* key, double defaultValue);

//load table
DL_API int DL_LoadTable(const char* path, char character);
DL_API int DL_getCountColumn();
DL_API int DL_getCountRow();
DL_API const char* DL_getFieldString(int row, int column);
DL_API int DL_getFieldint(int row, int column, int defaultValue);
DL_API double DL_getFieldDouble(int row, int column, double defaultValue);

//delete
DL_API void DL_DeleteConfig();
DL_API void DL_DeleteTable();
DL_API void DL_DeleteAll();

#ifdef __cplusplus
    }
#endif
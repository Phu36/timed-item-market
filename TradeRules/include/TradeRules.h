#pragma once

#ifdef TR_STATIC_TEST
    #define TR_API
#elif defined(_WIN32)
    #ifdef TR_EXPORT
        #define TR_API __declspec(dllexport)
    #else
        #define TR_API __declspec(dllimport)
    #endif
#else
    #define TR_API
#endif

#ifdef __cplusplus
    extern "C" {
#endif

TR_API double TR_BuyPrice(double price, int quantity, double discount);
TR_API double TR_SellPrice(double price, int quantity, double reSale);

#ifdef __cplusplus
    }
#endif


#pragma once

#if defined(A_SHARED_BUILD)
    #if defined(A_EXPORTS)
        #define A_API __declspec(dllexport)
    #else
        #define A_API __declspec(dllimport)
    #endif
#else
    #define A_API
#endif

extern "C" A_API int A_Calculate(int a, int b);

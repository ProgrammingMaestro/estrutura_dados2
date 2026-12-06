#ifndef MULTI_OS_SLEEP_H
#define MULTI_OS_SLEEP_H

#ifdef _WIN32
    #include <windows.h>
#else
    #if !defined(_POSIX_C_SOURCE) || _POSIX_C_SOURCE < 199309L
        #undef _POSIX_C_SOURCE
        #define _POSIX_C_SOURCE 199309L
    #endif
    #include <time.h>
    #include <unistd.h>
#endif

static inline void sleep_ms(unsigned int milliseconds) {
#ifdef _WIN32
    Sleep(milliseconds);
#elif _POSIX_C_SOURCE >= 199309L
    struct timespec ts;
    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (milliseconds % 1000) * 1000000L;
    nanosleep(&ts, NULL);
#else
    sleep(milliseconds / 1000);
    usleep((milliseconds % 1000) * 1000);
#endif
}
#endif //MULTI_OS_SLEEP_H
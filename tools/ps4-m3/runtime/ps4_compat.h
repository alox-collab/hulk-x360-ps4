/* Force-included first (-include) when building for the PS4 with OpenOrbis:
   - its libc++ <cmath> expects ::abs(int) in the global namespace
   - its libc++ <__threading_support> names nanosleep, which its libc headers do not declare
   Redeclaring is harmless if they exist already. */
#ifdef __cplusplus
#include <stdlib.h>
#include <math.h>
#include <time.h>
extern "C" int abs(int);
extern "C" int nanosleep(const struct timespec*, struct timespec*);
#endif

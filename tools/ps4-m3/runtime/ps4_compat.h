/* Force-included first (-include) when building for the PS4 with OpenOrbis:
   its libc++ <cmath> expects ::abs(int) in the global namespace. Redeclare it (harmless if already there). */
#ifdef __cplusplus
#include <stdlib.h>
#include <math.h>
extern "C" int abs(int);
#endif

#include "ppc_recomp_shared.h"

PPCFuncMapping PPCFuncMappings[] = {
	{ 0x82010000, _xstart },
	{ 0x82010060, sub_82010060 },
	{ 0, nullptr }
};

#include "ppc_recomp_shared.h"

__attribute__((alias("__imp___xstart"))) PPC_WEAK_FUNC(_xstart);
PPC_FUNC_IMPL(__imp___xstart) {
	PPC_FUNC_PROLOGUE();
	// mflr r30
	ctx.r30.u64 = ctx.lr;
	// li r5,0
	ctx.r5.s64 = 0;
	// mtctr r3
	ctx.ctr.u64 = ctx.r3.u64;
	// li r6,0
	ctx.r6.s64 = 0;
loc_82010010:
	// addi r6,r6,1
	ctx.r6.s64 = ctx.r6.s64 + 1;
	// add r5,r5,r6
	ctx.r5.u64 = ctx.r5.u64 + ctx.r6.u64;
	// bdnz 0x82010010
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82010010;
	// stw r5,0(r4)
	PPC_STORE_U32(ctx.r4.u32 + 0, ctx.r5.u32);
	// mr r3,r5
	ctx.r3.u64 = ctx.r5.u64;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,96
	ctx.r12.u64 = ctx.r12.u64 | 96;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x82010034;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,4(r4)
	PPC_STORE_U32(ctx.r4.u32 + 4, ctx.r3.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x82010060
	ctx.lr = 0x82010040;
	sub_82010060(ctx, base);
	// stw r3,8(r4)
	PPC_STORE_U32(ctx.r4.u32 + 8, ctx.r3.u32);
	// lwz r7,0(r4)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// lwz r9,8(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 8);
	// add r3,r7,r8
	ctx.r3.u64 = ctx.r7.u64 + ctx.r8.u64;
	// add r3,r3,r9
	ctx.r3.u64 = ctx.r3.u64 + ctx.r9.u64;
	// mtlr r30
	ctx.lr = ctx.r30.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_82010060"))) PPC_WEAK_FUNC(sub_82010060);
PPC_FUNC_IMPL(__imp__sub_82010060) {
	PPC_FUNC_PROLOGUE();
	// cmpwi r3,0
	ctx.cr0.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// bne 0x82010070
	if (!ctx.cr0.eq) goto loc_82010070;
	// li r3,4660
	ctx.r3.s64 = 4660;
	// blr 
	return;
loc_82010070:
	// mulli r3,r3,3
	ctx.r3.s64 = ctx.r3.s64 * 3;
	// xori r3,r3,85
	ctx.r3.u64 = ctx.r3.u64 ^ 85;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// blr 
	return;
}


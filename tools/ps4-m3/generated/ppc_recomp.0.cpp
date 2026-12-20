#include "ppc_recomp_shared.h"

__attribute__((alias("__imp___xstart"))) PPC_WEAK_FUNC(_xstart);
PPC_FUNC_IMPL(__imp___xstart) {
	PPC_FUNC_PROLOGUE();
	// mflr r30
	ctx.r30.u64 = ctx.lr;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1024
	ctx.r12.u64 = ctx.r12.u64 | 1024;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x82010018;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r3.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,16(r31)
	PPC_STORE_U32(ctx.r31.u32 + 16, ctx.r10.u32);
	// li r10,8192
	ctx.r10.s64 = 8192;
	// stw r10,20(r31)
	PPC_STORE_U32(ctx.r31.u32 + 20, ctx.r10.u32);
	// addi r3,r31,16
	ctx.r3.s64 = ctx.r31.s64 + 16;
	// addi r4,r31,20
	ctx.r4.s64 = ctx.r31.s64 + 20;
	// li r5,12288
	ctx.r5.s64 = 12288;
	// li r6,4
	ctx.r6.s64 = 4;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1028
	ctx.r12.u64 = ctx.r12.u64 | 1028;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x8201004C;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,8(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8, ctx.r3.u32);
	// lwz r9,16(r31)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r31.u32 + 16);
	// li r10,4660
	ctx.r10.s64 = 4660;
	// stw r10,256(r9)
	PPC_STORE_U32(ctx.r9.u32 + 256, ctx.r10.u32);
	// lwz r11,256(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 256);
	// stw r11,12(r31)
	PPC_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// addi r3,r31,64
	ctx.r3.s64 = ctx.r31.s64 + 64;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1032
	ctx.r12.u64 = ctx.r12.u64 | 1032;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x82010078;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r3,r31,64
	ctx.r3.s64 = ctx.r31.s64 + 64;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1036
	ctx.r12.u64 = ctx.r12.u64 | 1036;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x8201008C;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r3,r31,64
	ctx.r3.s64 = ctx.r31.s64 + 64;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1036
	ctx.r12.u64 = ctx.r12.u64 | 1036;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x820100A0;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,72(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 72);
	// stw r11,36(r31)
	PPC_STORE_U32(ctx.r31.u32 + 36, ctx.r11.u32);
	// addi r3,r31,64
	ctx.r3.s64 = ctx.r31.s64 + 64;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1040
	ctx.r12.u64 = ctx.r12.u64 | 1040;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x820100BC;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r3,r31,64
	ctx.r3.s64 = ctx.r31.s64 + 64;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1040
	ctx.r12.u64 = ctx.r12.u64 | 1040;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x820100D0;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,72(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 72);
	// stw r11,24(r31)
	PPC_STORE_U32(ctx.r31.u32 + 24, ctx.r11.u32);
	// addi r3,r31,80
	ctx.r3.s64 = ctx.r31.s64 + 80;
	// li r4,0
	ctx.r4.s64 = 0;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1044
	ctx.r12.u64 = ctx.r12.u64 | 1044;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x820100F8;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,40(r31)
	PPC_STORE_U32(ctx.r31.u32 + 40, ctx.r3.u32);
	// lwz r3,80(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 80);
	// li r4,0
	ctx.r4.s64 = 0;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1048
	ctx.r12.u64 = ctx.r12.u64 | 1048;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x82010114;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,80(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 80);
	// li r4,1
	ctx.r4.s64 = 1;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1052
	ctx.r12.u64 = ctx.r12.u64 | 1052;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x82010134;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,28(r31)
	PPC_STORE_U32(ctx.r31.u32 + 28, ctx.r3.u32);
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1056
	ctx.r12.u64 = ctx.r12.u64 | 1056;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x82010148;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,32(r31)
	PPC_STORE_U32(ctx.r31.u32 + 32, ctx.r3.u32);
	// li r3,24589
	ctx.r3.s64 = 24589;
	// mtlr r30
	ctx.lr = ctx.r30.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_82010158"))) PPC_WEAK_FUNC(sub_82010158);
PPC_FUNC_IMPL(__imp__sub_82010158) {
	PPC_FUNC_PROLOGUE();
	// mflr r30
	ctx.r30.u64 = ctx.lr;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
loc_82010160:
	// lis r12,-32255
	ctx.r12.s64 = -2113863680;
	// ori r12,r12,1024
	ctx.r12.u64 = ctx.r12.u64 | 1024;
	// mtctr r12
	ctx.ctr.u64 = ctx.r12.u64;
	// bctrl 
	ctx.lr = 0x82010170;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// cmpwi r29,0
	ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
	// bne 0x82010160
	if (!ctx.cr0.eq) goto loc_82010160;
	// mtlr r30
	ctx.lr = ctx.r30.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_82010184"))) PPC_WEAK_FUNC(sub_82010184);
PPC_FUNC_IMPL(__imp__sub_82010184) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010188"))) PPC_WEAK_FUNC(sub_82010188);
PPC_FUNC_IMPL(__imp__sub_82010188) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201018C"))) PPC_WEAK_FUNC(sub_8201018C);
PPC_FUNC_IMPL(__imp__sub_8201018C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010190"))) PPC_WEAK_FUNC(sub_82010190);
PPC_FUNC_IMPL(__imp__sub_82010190) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010194"))) PPC_WEAK_FUNC(sub_82010194);
PPC_FUNC_IMPL(__imp__sub_82010194) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010198"))) PPC_WEAK_FUNC(sub_82010198);
PPC_FUNC_IMPL(__imp__sub_82010198) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201019C"))) PPC_WEAK_FUNC(sub_8201019C);
PPC_FUNC_IMPL(__imp__sub_8201019C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101A0"))) PPC_WEAK_FUNC(sub_820101A0);
PPC_FUNC_IMPL(__imp__sub_820101A0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101A4"))) PPC_WEAK_FUNC(sub_820101A4);
PPC_FUNC_IMPL(__imp__sub_820101A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101A8"))) PPC_WEAK_FUNC(sub_820101A8);
PPC_FUNC_IMPL(__imp__sub_820101A8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101AC"))) PPC_WEAK_FUNC(sub_820101AC);
PPC_FUNC_IMPL(__imp__sub_820101AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101B0"))) PPC_WEAK_FUNC(sub_820101B0);
PPC_FUNC_IMPL(__imp__sub_820101B0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101B4"))) PPC_WEAK_FUNC(sub_820101B4);
PPC_FUNC_IMPL(__imp__sub_820101B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101B8"))) PPC_WEAK_FUNC(sub_820101B8);
PPC_FUNC_IMPL(__imp__sub_820101B8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101BC"))) PPC_WEAK_FUNC(sub_820101BC);
PPC_FUNC_IMPL(__imp__sub_820101BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101C0"))) PPC_WEAK_FUNC(sub_820101C0);
PPC_FUNC_IMPL(__imp__sub_820101C0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101C4"))) PPC_WEAK_FUNC(sub_820101C4);
PPC_FUNC_IMPL(__imp__sub_820101C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101C8"))) PPC_WEAK_FUNC(sub_820101C8);
PPC_FUNC_IMPL(__imp__sub_820101C8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101CC"))) PPC_WEAK_FUNC(sub_820101CC);
PPC_FUNC_IMPL(__imp__sub_820101CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101D0"))) PPC_WEAK_FUNC(sub_820101D0);
PPC_FUNC_IMPL(__imp__sub_820101D0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101D4"))) PPC_WEAK_FUNC(sub_820101D4);
PPC_FUNC_IMPL(__imp__sub_820101D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101D8"))) PPC_WEAK_FUNC(sub_820101D8);
PPC_FUNC_IMPL(__imp__sub_820101D8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101DC"))) PPC_WEAK_FUNC(sub_820101DC);
PPC_FUNC_IMPL(__imp__sub_820101DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101E0"))) PPC_WEAK_FUNC(sub_820101E0);
PPC_FUNC_IMPL(__imp__sub_820101E0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101E4"))) PPC_WEAK_FUNC(sub_820101E4);
PPC_FUNC_IMPL(__imp__sub_820101E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101E8"))) PPC_WEAK_FUNC(sub_820101E8);
PPC_FUNC_IMPL(__imp__sub_820101E8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101EC"))) PPC_WEAK_FUNC(sub_820101EC);
PPC_FUNC_IMPL(__imp__sub_820101EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101F0"))) PPC_WEAK_FUNC(sub_820101F0);
PPC_FUNC_IMPL(__imp__sub_820101F0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101F4"))) PPC_WEAK_FUNC(sub_820101F4);
PPC_FUNC_IMPL(__imp__sub_820101F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101F8"))) PPC_WEAK_FUNC(sub_820101F8);
PPC_FUNC_IMPL(__imp__sub_820101F8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820101FC"))) PPC_WEAK_FUNC(sub_820101FC);
PPC_FUNC_IMPL(__imp__sub_820101FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010200"))) PPC_WEAK_FUNC(sub_82010200);
PPC_FUNC_IMPL(__imp__sub_82010200) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010204"))) PPC_WEAK_FUNC(sub_82010204);
PPC_FUNC_IMPL(__imp__sub_82010204) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010208"))) PPC_WEAK_FUNC(sub_82010208);
PPC_FUNC_IMPL(__imp__sub_82010208) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201020C"))) PPC_WEAK_FUNC(sub_8201020C);
PPC_FUNC_IMPL(__imp__sub_8201020C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010210"))) PPC_WEAK_FUNC(sub_82010210);
PPC_FUNC_IMPL(__imp__sub_82010210) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010214"))) PPC_WEAK_FUNC(sub_82010214);
PPC_FUNC_IMPL(__imp__sub_82010214) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010218"))) PPC_WEAK_FUNC(sub_82010218);
PPC_FUNC_IMPL(__imp__sub_82010218) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201021C"))) PPC_WEAK_FUNC(sub_8201021C);
PPC_FUNC_IMPL(__imp__sub_8201021C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010220"))) PPC_WEAK_FUNC(sub_82010220);
PPC_FUNC_IMPL(__imp__sub_82010220) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010224"))) PPC_WEAK_FUNC(sub_82010224);
PPC_FUNC_IMPL(__imp__sub_82010224) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010228"))) PPC_WEAK_FUNC(sub_82010228);
PPC_FUNC_IMPL(__imp__sub_82010228) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201022C"))) PPC_WEAK_FUNC(sub_8201022C);
PPC_FUNC_IMPL(__imp__sub_8201022C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010230"))) PPC_WEAK_FUNC(sub_82010230);
PPC_FUNC_IMPL(__imp__sub_82010230) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010234"))) PPC_WEAK_FUNC(sub_82010234);
PPC_FUNC_IMPL(__imp__sub_82010234) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010238"))) PPC_WEAK_FUNC(sub_82010238);
PPC_FUNC_IMPL(__imp__sub_82010238) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201023C"))) PPC_WEAK_FUNC(sub_8201023C);
PPC_FUNC_IMPL(__imp__sub_8201023C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010240"))) PPC_WEAK_FUNC(sub_82010240);
PPC_FUNC_IMPL(__imp__sub_82010240) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010244"))) PPC_WEAK_FUNC(sub_82010244);
PPC_FUNC_IMPL(__imp__sub_82010244) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010248"))) PPC_WEAK_FUNC(sub_82010248);
PPC_FUNC_IMPL(__imp__sub_82010248) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201024C"))) PPC_WEAK_FUNC(sub_8201024C);
PPC_FUNC_IMPL(__imp__sub_8201024C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010250"))) PPC_WEAK_FUNC(sub_82010250);
PPC_FUNC_IMPL(__imp__sub_82010250) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010254"))) PPC_WEAK_FUNC(sub_82010254);
PPC_FUNC_IMPL(__imp__sub_82010254) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010258"))) PPC_WEAK_FUNC(sub_82010258);
PPC_FUNC_IMPL(__imp__sub_82010258) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201025C"))) PPC_WEAK_FUNC(sub_8201025C);
PPC_FUNC_IMPL(__imp__sub_8201025C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010260"))) PPC_WEAK_FUNC(sub_82010260);
PPC_FUNC_IMPL(__imp__sub_82010260) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010264"))) PPC_WEAK_FUNC(sub_82010264);
PPC_FUNC_IMPL(__imp__sub_82010264) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010268"))) PPC_WEAK_FUNC(sub_82010268);
PPC_FUNC_IMPL(__imp__sub_82010268) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201026C"))) PPC_WEAK_FUNC(sub_8201026C);
PPC_FUNC_IMPL(__imp__sub_8201026C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010270"))) PPC_WEAK_FUNC(sub_82010270);
PPC_FUNC_IMPL(__imp__sub_82010270) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010274"))) PPC_WEAK_FUNC(sub_82010274);
PPC_FUNC_IMPL(__imp__sub_82010274) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010278"))) PPC_WEAK_FUNC(sub_82010278);
PPC_FUNC_IMPL(__imp__sub_82010278) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201027C"))) PPC_WEAK_FUNC(sub_8201027C);
PPC_FUNC_IMPL(__imp__sub_8201027C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010280"))) PPC_WEAK_FUNC(sub_82010280);
PPC_FUNC_IMPL(__imp__sub_82010280) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010284"))) PPC_WEAK_FUNC(sub_82010284);
PPC_FUNC_IMPL(__imp__sub_82010284) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010288"))) PPC_WEAK_FUNC(sub_82010288);
PPC_FUNC_IMPL(__imp__sub_82010288) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201028C"))) PPC_WEAK_FUNC(sub_8201028C);
PPC_FUNC_IMPL(__imp__sub_8201028C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010290"))) PPC_WEAK_FUNC(sub_82010290);
PPC_FUNC_IMPL(__imp__sub_82010290) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010294"))) PPC_WEAK_FUNC(sub_82010294);
PPC_FUNC_IMPL(__imp__sub_82010294) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010298"))) PPC_WEAK_FUNC(sub_82010298);
PPC_FUNC_IMPL(__imp__sub_82010298) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201029C"))) PPC_WEAK_FUNC(sub_8201029C);
PPC_FUNC_IMPL(__imp__sub_8201029C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102A0"))) PPC_WEAK_FUNC(sub_820102A0);
PPC_FUNC_IMPL(__imp__sub_820102A0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102A4"))) PPC_WEAK_FUNC(sub_820102A4);
PPC_FUNC_IMPL(__imp__sub_820102A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102A8"))) PPC_WEAK_FUNC(sub_820102A8);
PPC_FUNC_IMPL(__imp__sub_820102A8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102AC"))) PPC_WEAK_FUNC(sub_820102AC);
PPC_FUNC_IMPL(__imp__sub_820102AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102B0"))) PPC_WEAK_FUNC(sub_820102B0);
PPC_FUNC_IMPL(__imp__sub_820102B0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102B4"))) PPC_WEAK_FUNC(sub_820102B4);
PPC_FUNC_IMPL(__imp__sub_820102B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102B8"))) PPC_WEAK_FUNC(sub_820102B8);
PPC_FUNC_IMPL(__imp__sub_820102B8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102BC"))) PPC_WEAK_FUNC(sub_820102BC);
PPC_FUNC_IMPL(__imp__sub_820102BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102C0"))) PPC_WEAK_FUNC(sub_820102C0);
PPC_FUNC_IMPL(__imp__sub_820102C0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102C4"))) PPC_WEAK_FUNC(sub_820102C4);
PPC_FUNC_IMPL(__imp__sub_820102C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102C8"))) PPC_WEAK_FUNC(sub_820102C8);
PPC_FUNC_IMPL(__imp__sub_820102C8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102CC"))) PPC_WEAK_FUNC(sub_820102CC);
PPC_FUNC_IMPL(__imp__sub_820102CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102D0"))) PPC_WEAK_FUNC(sub_820102D0);
PPC_FUNC_IMPL(__imp__sub_820102D0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102D4"))) PPC_WEAK_FUNC(sub_820102D4);
PPC_FUNC_IMPL(__imp__sub_820102D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102D8"))) PPC_WEAK_FUNC(sub_820102D8);
PPC_FUNC_IMPL(__imp__sub_820102D8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102DC"))) PPC_WEAK_FUNC(sub_820102DC);
PPC_FUNC_IMPL(__imp__sub_820102DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102E0"))) PPC_WEAK_FUNC(sub_820102E0);
PPC_FUNC_IMPL(__imp__sub_820102E0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102E4"))) PPC_WEAK_FUNC(sub_820102E4);
PPC_FUNC_IMPL(__imp__sub_820102E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102E8"))) PPC_WEAK_FUNC(sub_820102E8);
PPC_FUNC_IMPL(__imp__sub_820102E8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102EC"))) PPC_WEAK_FUNC(sub_820102EC);
PPC_FUNC_IMPL(__imp__sub_820102EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102F0"))) PPC_WEAK_FUNC(sub_820102F0);
PPC_FUNC_IMPL(__imp__sub_820102F0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102F4"))) PPC_WEAK_FUNC(sub_820102F4);
PPC_FUNC_IMPL(__imp__sub_820102F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102F8"))) PPC_WEAK_FUNC(sub_820102F8);
PPC_FUNC_IMPL(__imp__sub_820102F8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820102FC"))) PPC_WEAK_FUNC(sub_820102FC);
PPC_FUNC_IMPL(__imp__sub_820102FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010300"))) PPC_WEAK_FUNC(sub_82010300);
PPC_FUNC_IMPL(__imp__sub_82010300) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010304"))) PPC_WEAK_FUNC(sub_82010304);
PPC_FUNC_IMPL(__imp__sub_82010304) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010308"))) PPC_WEAK_FUNC(sub_82010308);
PPC_FUNC_IMPL(__imp__sub_82010308) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201030C"))) PPC_WEAK_FUNC(sub_8201030C);
PPC_FUNC_IMPL(__imp__sub_8201030C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010310"))) PPC_WEAK_FUNC(sub_82010310);
PPC_FUNC_IMPL(__imp__sub_82010310) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010314"))) PPC_WEAK_FUNC(sub_82010314);
PPC_FUNC_IMPL(__imp__sub_82010314) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010318"))) PPC_WEAK_FUNC(sub_82010318);
PPC_FUNC_IMPL(__imp__sub_82010318) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201031C"))) PPC_WEAK_FUNC(sub_8201031C);
PPC_FUNC_IMPL(__imp__sub_8201031C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010320"))) PPC_WEAK_FUNC(sub_82010320);
PPC_FUNC_IMPL(__imp__sub_82010320) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010324"))) PPC_WEAK_FUNC(sub_82010324);
PPC_FUNC_IMPL(__imp__sub_82010324) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010328"))) PPC_WEAK_FUNC(sub_82010328);
PPC_FUNC_IMPL(__imp__sub_82010328) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201032C"))) PPC_WEAK_FUNC(sub_8201032C);
PPC_FUNC_IMPL(__imp__sub_8201032C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010330"))) PPC_WEAK_FUNC(sub_82010330);
PPC_FUNC_IMPL(__imp__sub_82010330) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010334"))) PPC_WEAK_FUNC(sub_82010334);
PPC_FUNC_IMPL(__imp__sub_82010334) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010338"))) PPC_WEAK_FUNC(sub_82010338);
PPC_FUNC_IMPL(__imp__sub_82010338) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201033C"))) PPC_WEAK_FUNC(sub_8201033C);
PPC_FUNC_IMPL(__imp__sub_8201033C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010340"))) PPC_WEAK_FUNC(sub_82010340);
PPC_FUNC_IMPL(__imp__sub_82010340) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010344"))) PPC_WEAK_FUNC(sub_82010344);
PPC_FUNC_IMPL(__imp__sub_82010344) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010348"))) PPC_WEAK_FUNC(sub_82010348);
PPC_FUNC_IMPL(__imp__sub_82010348) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201034C"))) PPC_WEAK_FUNC(sub_8201034C);
PPC_FUNC_IMPL(__imp__sub_8201034C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010350"))) PPC_WEAK_FUNC(sub_82010350);
PPC_FUNC_IMPL(__imp__sub_82010350) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010354"))) PPC_WEAK_FUNC(sub_82010354);
PPC_FUNC_IMPL(__imp__sub_82010354) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010358"))) PPC_WEAK_FUNC(sub_82010358);
PPC_FUNC_IMPL(__imp__sub_82010358) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201035C"))) PPC_WEAK_FUNC(sub_8201035C);
PPC_FUNC_IMPL(__imp__sub_8201035C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010360"))) PPC_WEAK_FUNC(sub_82010360);
PPC_FUNC_IMPL(__imp__sub_82010360) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010364"))) PPC_WEAK_FUNC(sub_82010364);
PPC_FUNC_IMPL(__imp__sub_82010364) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010368"))) PPC_WEAK_FUNC(sub_82010368);
PPC_FUNC_IMPL(__imp__sub_82010368) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201036C"))) PPC_WEAK_FUNC(sub_8201036C);
PPC_FUNC_IMPL(__imp__sub_8201036C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010370"))) PPC_WEAK_FUNC(sub_82010370);
PPC_FUNC_IMPL(__imp__sub_82010370) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010374"))) PPC_WEAK_FUNC(sub_82010374);
PPC_FUNC_IMPL(__imp__sub_82010374) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010378"))) PPC_WEAK_FUNC(sub_82010378);
PPC_FUNC_IMPL(__imp__sub_82010378) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201037C"))) PPC_WEAK_FUNC(sub_8201037C);
PPC_FUNC_IMPL(__imp__sub_8201037C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010380"))) PPC_WEAK_FUNC(sub_82010380);
PPC_FUNC_IMPL(__imp__sub_82010380) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010384"))) PPC_WEAK_FUNC(sub_82010384);
PPC_FUNC_IMPL(__imp__sub_82010384) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010388"))) PPC_WEAK_FUNC(sub_82010388);
PPC_FUNC_IMPL(__imp__sub_82010388) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201038C"))) PPC_WEAK_FUNC(sub_8201038C);
PPC_FUNC_IMPL(__imp__sub_8201038C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010390"))) PPC_WEAK_FUNC(sub_82010390);
PPC_FUNC_IMPL(__imp__sub_82010390) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010394"))) PPC_WEAK_FUNC(sub_82010394);
PPC_FUNC_IMPL(__imp__sub_82010394) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010398"))) PPC_WEAK_FUNC(sub_82010398);
PPC_FUNC_IMPL(__imp__sub_82010398) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8201039C"))) PPC_WEAK_FUNC(sub_8201039C);
PPC_FUNC_IMPL(__imp__sub_8201039C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103A0"))) PPC_WEAK_FUNC(sub_820103A0);
PPC_FUNC_IMPL(__imp__sub_820103A0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103A4"))) PPC_WEAK_FUNC(sub_820103A4);
PPC_FUNC_IMPL(__imp__sub_820103A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103A8"))) PPC_WEAK_FUNC(sub_820103A8);
PPC_FUNC_IMPL(__imp__sub_820103A8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103AC"))) PPC_WEAK_FUNC(sub_820103AC);
PPC_FUNC_IMPL(__imp__sub_820103AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103B0"))) PPC_WEAK_FUNC(sub_820103B0);
PPC_FUNC_IMPL(__imp__sub_820103B0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103B4"))) PPC_WEAK_FUNC(sub_820103B4);
PPC_FUNC_IMPL(__imp__sub_820103B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103B8"))) PPC_WEAK_FUNC(sub_820103B8);
PPC_FUNC_IMPL(__imp__sub_820103B8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103BC"))) PPC_WEAK_FUNC(sub_820103BC);
PPC_FUNC_IMPL(__imp__sub_820103BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103C0"))) PPC_WEAK_FUNC(sub_820103C0);
PPC_FUNC_IMPL(__imp__sub_820103C0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103C4"))) PPC_WEAK_FUNC(sub_820103C4);
PPC_FUNC_IMPL(__imp__sub_820103C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103C8"))) PPC_WEAK_FUNC(sub_820103C8);
PPC_FUNC_IMPL(__imp__sub_820103C8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103CC"))) PPC_WEAK_FUNC(sub_820103CC);
PPC_FUNC_IMPL(__imp__sub_820103CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103D0"))) PPC_WEAK_FUNC(sub_820103D0);
PPC_FUNC_IMPL(__imp__sub_820103D0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103D4"))) PPC_WEAK_FUNC(sub_820103D4);
PPC_FUNC_IMPL(__imp__sub_820103D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103D8"))) PPC_WEAK_FUNC(sub_820103D8);
PPC_FUNC_IMPL(__imp__sub_820103D8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103DC"))) PPC_WEAK_FUNC(sub_820103DC);
PPC_FUNC_IMPL(__imp__sub_820103DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103E0"))) PPC_WEAK_FUNC(sub_820103E0);
PPC_FUNC_IMPL(__imp__sub_820103E0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103E4"))) PPC_WEAK_FUNC(sub_820103E4);
PPC_FUNC_IMPL(__imp__sub_820103E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103E8"))) PPC_WEAK_FUNC(sub_820103E8);
PPC_FUNC_IMPL(__imp__sub_820103E8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103EC"))) PPC_WEAK_FUNC(sub_820103EC);
PPC_FUNC_IMPL(__imp__sub_820103EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103F0"))) PPC_WEAK_FUNC(sub_820103F0);
PPC_FUNC_IMPL(__imp__sub_820103F0) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103F4"))) PPC_WEAK_FUNC(sub_820103F4);
PPC_FUNC_IMPL(__imp__sub_820103F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103F8"))) PPC_WEAK_FUNC(sub_820103F8);
PPC_FUNC_IMPL(__imp__sub_820103F8) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_820103FC"))) PPC_WEAK_FUNC(sub_820103FC);
PPC_FUNC_IMPL(__imp__sub_820103FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_82010400"))) PPC_WEAK_FUNC(sub_82010400);
PPC_FUNC_IMPL(__imp__sub_82010400) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_82010404"))) PPC_WEAK_FUNC(sub_82010404);
PPC_FUNC_IMPL(__imp__sub_82010404) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_82010408"))) PPC_WEAK_FUNC(sub_82010408);
PPC_FUNC_IMPL(__imp__sub_82010408) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8201040C"))) PPC_WEAK_FUNC(sub_8201040C);
PPC_FUNC_IMPL(__imp__sub_8201040C) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_82010410"))) PPC_WEAK_FUNC(sub_82010410);
PPC_FUNC_IMPL(__imp__sub_82010410) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_82010414"))) PPC_WEAK_FUNC(sub_82010414);
PPC_FUNC_IMPL(__imp__sub_82010414) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_82010418"))) PPC_WEAK_FUNC(sub_82010418);
PPC_FUNC_IMPL(__imp__sub_82010418) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8201041C"))) PPC_WEAK_FUNC(sub_8201041C);
PPC_FUNC_IMPL(__imp__sub_8201041C) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_82010420"))) PPC_WEAK_FUNC(sub_82010420);
PPC_FUNC_IMPL(__imp__sub_82010420) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}


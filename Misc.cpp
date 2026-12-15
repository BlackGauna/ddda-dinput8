// taken from CheatEngine table by Cielos
// http://forum.cheatengine.org/viewtopic.php?p=5641841#5641841

#include "stdafx.h"
#include "Misc.h"
#include "dinput8.h"
#include "InGameUI.h"

namespace
{

LPBYTE pCharCustomization, oCharCustomization;
void __declspec(naked) HCharCustomization()
{
	asm("cmpl	$10,0x284(%ebx)");
	asm("jne	1f");
	asm("movl	$2,0x284(%ebx)");

	asm("\n1:");
	asm("jmp	*%0" : : "m"(oCharCustomization));
}

const float plus = 89.9f, minus = -89.9f;
LPBYTE pExtendVerticalCam1, pExtendVerticalCam2, pExtendVerticalBow1, pExtendVerticalBow2;
LPVOID oExtendVerticalCam1, oExtendVerticalCam2, oExtendVerticalBow1, oExtendVerticalBow2;
void __declspec(naked) HExtendVerticalCam1()
{
	asm("movss	%0,%%xmm0" : : "m"(plus));
	asm("jmp	*%0" : : "m"(oExtendVerticalCam1));
}

void __declspec(naked) HExtendVerticalCam2()
{
	asm("movss	%0,%%xmm0" : : "m"(minus));
	asm("jmp	*%0" : : "m"(oExtendVerticalCam2));
}

void __declspec(naked) HExtendVerticalBow1()
{
	asm("movss	%0,%%xmm0" : : "m"(plus));
	asm("jmp	*%0" : : "m"(oExtendVerticalBow1));
}

void __declspec(naked) HExtendVerticalBow2()
{
	asm("movss	%0,%%xmm0" : : "m"(minus));
	asm("jmp	*%0" : : "m"(oExtendVerticalBow2));
}

LPBYTE pAutoCamV, pAutoCamH, oAutoCamV, oAutoCamH;
void __declspec(naked) HAutoCamV()
{
	asm("cmp	$0,%esi");
	asm("jmp	*%0" : : "m"(oAutoCamV));
}

void __declspec(naked) HAutoCamH()
{
	asm("cmp	$0,%edx");
	asm("jmp	*%0" : : "m"(oAutoCamH));
}

LPVOID oWeather;
void __declspec(naked) HWeather()
{
	asm("cmpb	$0,0xB33A8(%ecx)");
	asm("je 	1f");
	asm("cmpw	$0xDC,0x34(%ecx)");
	asm("jmp	*%0" : : "m"(oWeather));

	asm("\n1:");
	asm("cmpw	$0xE6,0x34(%ecx)");
	asm("je 	2f");
	asm("cmp	%ecx,%ecx");
	asm("jmp	*%0" : : "m"(oWeather));

	asm("\n2:");
	asm("cmp	$0,%ecx");
	asm("jmp	*%0" : : "m"(oWeather));
}

bool jumpMod;
float jumpMods[6] = { 0.0f, 19.00f, 13.95f, -2.00f, 0.30f, 4.25f };
float jumpModsRun[6] = { 0.0f, 15.25f, 22.90f, -1.25f, 0.30f, 4.25f };
LPBYTE pJumpMod1, pJumpMod2, oJumpMod1, oJumpMod2;
void __declspec(naked) HJumpMod1()
{
	asm("mov	%ecx,%edx");
	asm("jmp	*%0" : : "m"(oJumpMod1));
}

void __declspec(naked) HJumpMod2()
{
	asm("mov	0x3DEC(%edi),%ecx");
	asm("mov	8(%ecx),%ecx");
	asm("test	%ecx,%ecx");
	asm("jnz	3f");

	asm("cmp	$9,%edx");
	asm("jl 	1f");
	asm("cmp	$18,%edx");
	asm("jl		2f");
	asm("jmp	3f");

	asm("\n1:");
	asm("lea	%0,%%esi" : : "m"(jumpMods));
	asm("jmp	3f");

	asm("\n2:");
	asm("lea	%0,%%esi" : : "m"(jumpModsRun));

	asm("\n3:");
	asm("jmp	*%0" : : "m"(oJumpMod2));
}

float fallHeight;
LPBYTE pFallHeight, oFallHeight;
void __declspec(naked) HFallHeight()
{
	asm("mov	0x3DEC(%esi),%ecx");
	asm("test	%ecx,%ecx");
	asm("jz 	1f");

	asm("mov	8(%ecx),%ecx");
	asm("cmp	$-1,%ecx");
	asm("je 	1f");

	asm("fstp	%st(0)");
	asm("flds	%0" : : "m"(fallHeight));

	asm("\n1:");
	asm("jmp	*%0" : : "m"(oFallHeight));
}

bool movementSpeedDebug = false;
// Arisen action IDs as seen by the movement hook. The ID is the index into the game's player action
// table; names in [brackets] are the game's cPlAct class and are unverified guesses.
const pair<int, LPCSTR> movementAnimNames[] =
{
	{ 0x00, "idle [Wait]" },
	{ 0x01, "walk" },
	{ 0x02, "run" },
	{ 0x03, "stop from sprint" },
	{ 0x05, "sprint" },
	{ 0x06, "jump start (standing)" },
	{ 0x07, "jump start (walking)" },
	{ 0x08, "jump airborne (standing)" },
	{ 0x09, "jump airborne (walking)" },
	{ 0x0A, "jump start (running)" },
	{ 0x0B, "jump falling (running)" },
	{ 0x0C, "landing roll (running jump)" },
	{ 0x0D, "fall [Fall]" },
	{ 0x0E, "landing (standing/walking jump)" },
	{ 0x0F, "dodge [Evasion]" },
	{ 0x10, "petrified death [DmgStoneDead]" },
	{ 0x11, "hit [DmgNormal]" },
	{ 0x12, "hit (air) [DmgAirNormal]" },
	{ 0x13, "hit B [DmgNormalB]" },
	{ 0x14, "hit B (air) [DmgAirNormalB]" },
	{ 0x17, "blown away [DmgBlow]" },
	{ 0x18, "blown away (air) [DmgAirBlow]" },
	{ 0x19, "knocked down [DmgGround]" },
	{ 0x1A, "knocked down (air) [DmgAirGround]" },
	{ 0x1B, "launched up [DmgUpper]" },
	{ 0x1C, "launched up (air) [DmgAirUpper]" },
	{ 0x1D, "stand up after damage [DmgStandUp]" },
	{ 0x1E, "crumble death [DmgCrumbleDead]" },
	{ 0x1F, "flipped (small) [DmgFlippedS]" },
	{ 0x20, "flipped (small, air) [DmgAirFlippedS]" },
	{ 0x21, "flipped (large) [DmgFlippedL]" },
	{ 0x22, "flipped (large, air) [DmgAirFlippedL]" },
	{ 0x23, "damaged while down [DmgDownDamage]" },
	{ 0x24, "stumble [DmgStumble]" },
	{ 0x25, "fall damage [DmgFallHeight]" },
	{ 0x26, "dead [Dead]" },
	{ 0x27, "draw weapon (standing)" },
	{ 0x28, "sheathe weapon (standing)" },
	{ 0x29, "draw weapon (walking)" },
	{ 0x2A, "sheathe weapon (walking)" },
	{ 0x33, "revive pawn [ReviveCMC]" },
	{ 0x34, "grab ledge [CliffHangBegin]" },
	{ 0x35, "hang from ledge [CliffHang]" },
	{ 0x36, "climb up ledge [CliffHangClimb]" },
	{ 0x38, "teeter at edge [Ottoto]" },
	{ 0x39, "grab object" },
	{ 0x3A, "grab object (air) [GrabStartAir]" },
	{ 0x3B, "pick up object [carry A, LiftGeneric]" },
	{ 0x3C, "begin carrying in air [carry A, LiftBeginAir]" },
	{ 0x3D, "standing while carrying [carry A, LiftGeneric]" },
	{ 0x3F, "throw carried object [carry A, LiftGeneric]" },
	{ 0x40, "put down carried object [carry A, LiftGeneric]" },
	{ 0x41, "walk while carrying [carry A, LiftWalk]" },
	{ 0x42, "run while carrying [carry A, LiftRun]" },
	{ 0x43, "jump start (standing, carrying) [carry A, LiftGeneric]" },
	{ 0x44, "jump airborne (standing, carrying) [carry A, LiftJump]" },
	{ 0x45, "landing (standing jump, carrying) [carry A, LiftGeneric]" },
	{ 0x46, "jump start (walking, carrying) [carry A, LiftGeneric]" },
	{ 0x47, "jump airborne (walking, carrying) [carry A, LiftJump]" },
	{ 0x48, "landing (walking jump, carrying) [carry A, LiftGeneric]" },
	{ 0x4A, "throw while jumping [carry A, LiftThrow]" },
	{ 0x4B, "let go of object in the air [carry A, LiftThrow]" },
	{ 0x4C, "fall while carrying [carry A, LiftFall]" },
	{ 0x4D, "pick up object [carry B]" },
	{ 0x4E, "begin carrying in air [carry B, LiftBeginAir]" },
	{ 0x4F, "standing while carrying [carry B]" },
	{ 0x51, "throw carried object [carry B]" },
	{ 0x52, "put down carried object [carry B]" },
	{ 0x53, "walk while carrying [carry B]" },
	{ 0x54, "run while carrying [carry B]" },
	{ 0x55, "jump start (standing, carrying) [carry B]" },
	{ 0x56, "jump airborne (standing, carrying) [carry B]" },
	{ 0x57, "landing (standing jump, carrying) [carry B]" },
	{ 0x58, "jump start (walking, carrying) [carry B]" },
	{ 0x59, "jump airborne (walking, carrying) [carry B]" },
	{ 0x5A, "landing (walking jump, carrying) [carry B]" },
	{ 0x5C, "throw while jumping [carry B]" },
	{ 0x5D, "let go of object in the air [carry B]" },
	{ 0x5E, "fall while carrying [carry B, LiftFall]" },
	{ 0x5F, "pick up object [carry C, LiftBeginSmall]" },
	{ 0x60, "begin carrying in air [carry C, LiftBeginAir]" },
	{ 0x61, "standing while carrying [carry C, LiftGeneric]" },
	{ 0x63, "throw carried object [carry C, LiftGeneric]" },
	{ 0x64, "put down carried object [carry C, LiftGeneric]" },
	{ 0x65, "walk while carrying [carry C, LiftWalk]" },
	{ 0x66, "run while carrying [carry C, LiftRun]" },
	{ 0x67, "jump start (standing, carrying) [carry C, LiftGeneric]" },
	{ 0x68, "jump airborne (standing, carrying) [carry C, LiftJump]" },
	{ 0x69, "landing (standing jump, carrying) [carry C, LiftGeneric]" },
	{ 0x6A, "jump start (walking, carrying) [carry C, LiftGeneric]" },
	{ 0x6B, "jump airborne (walking, carrying) [carry C, LiftJump]" },
	{ 0x6C, "landing (walking jump, carrying) [carry C, LiftGeneric]" },
	{ 0x6E, "throw while jumping [carry C, LiftThrow]" },
	{ 0x6F, "let go of object in the air [carry C, LiftThrow]" },
	{ 0x70, "fall while carrying [carry C, LiftFall]" },
	{ 0x71, "climb onto enemy [EnemyClimbBegin]" },
	{ 0x72, "let go of enemy [EnemyClimbEnd]" },
	{ 0x73, "climbing enemy [EnemyClimb]" },
	{ 0x74, "climbing enemy [EnemyClimb]" },
	{ 0x75, "climbing enemy [EnemyClimb]" },
	{ 0x76, "climbing enemy [EnemyClimb]" },
	{ 0x77, "climbing enemy [EnemyClimb]" },
	{ 0x78, "attack while climbing enemy (sword) [EnemyClimbAttackSwordB]" },
	{ 0x79, "attack while climbing enemy (staff) [EnemyClimbAttackWandB]" },
	{ 0x7A, "attack while climbing enemy (greatsword) [EnemyClimbAttackGSwordB]" },
	{ 0x7B, "jump off enemy [EnemyClimbJump]" },
	{ 0x7C, "land after enemy climb [EnemyClimbLand]" },
	{ 0x7D, "sprint start" },
	{ 0x7E, "open door [OpenDoor]" },
	{ 0x7F, "greeting [Greeting]" },
	{ 0x80, "near death [CmcNeardeath]" },
	{ 0x81, "pawn return [CmcReturn]" },
	{ 0x82, "dead (pawn command) [CmcDead]" },
	{ 0x83, "launchboard jump [CatapultJump]" },
	{ 0x84, "turn at wall [WallTurn]" },
	{ 0x85, "turn at wall [WallTurn]" },
	{ 0x86, "turn at wall [WallTurn]" },
	{ 0x87, "get on ladder (from below)" },
	{ 0x88, "climb up ladder" },
	{ 0x89, "idle on ladder" },
	{ 0x8A, "get off ladder (at top)" },
	{ 0x8B, "get on ladder (from above)" },
	{ 0x8C, "climb down ladder" },
	{ 0x8D, "get off ladder (at bottom)" },
	{ 0x8E, "slide down ladder" },
	{ 0x8F, "jump off ladder (end of slide)" },
	{ 0x90, "mining [Pickel]" },
	{ 0x91, "gathering [Gather]" },
	{ 0x92, "pick up loot" },
	{ 0x93, "dip in water [DipWater]" },
	{ 0x94, "sit in chair [SitInChair]" },
	{ 0x95, "sit in chair [SitInChair]" },
	{ 0x96, "sit in chair [SitInChair]" },
	{ 0x97, "light lamp [TurnOnLight]" },
	{ 0x98, "put out lamp [TurnOffLight]" },
	{ 0x99, "use lantern [UseLantern]" },
	{ 0x9A, "put away lantern [PutAwayLantern]" },
	{ 0x9B, "unlock [Unlock]" },
	{ 0x9F, "Ridill [Ridill]" },
	{ 0xA0, "Ridill [Ridill]" },
	{ 0xA1, "slide down slope [SlopeSlide]" },
	{ 0xA2, "end of slope slide [SlopeSlideEnd]" },
	{ 0xA3, "open chest [OpenTreasureBox]" },
	{ 0xA4, "being carried [Lifted]" },
	{ 0xA5, "break free from being carried [LiftedLeave]" },
	{ 0xA6, "hit while being carried [LiftedDmg]" },
	{ 0xA7, "hit while being carried [LiftedDmg]" },
	{ 0xA8, "put down after being carried [LiftedEnd]" },
	{ 0xA9, "grab enemy from behind [Hagaijime]" },
	{ 0xAA, "hit while grabbing [DmgHagaijime]" },
	{ 0xAB, "grab ended by damage [DmgHagaijimeEnd]" },
	{ 0xAC, "kicked off while grabbing [DmgHagaijimeKick]" },
	{ 0xAD, "hit (medium) [DmgMiddle]" },
	{ 0xAE, "hit (medium) B [DmgMiddleB]" },
	{ 0xAF, "hit (medium, air) [DmgAirMiddle]" },
	{ 0xB0, "blown down [DmgBlowDown]" },
	{ 0xB1, "stunned (large) [DmgStormL]" },
	{ 0xB2, "stunned by explosion" },
	{ 0xB3, "pawn command [CMCOrder]" },
	{ 0xB4, "tired (out of stamina) [Tired]" },
	{ 0xB5, "recover status [StatusRecover]" },
	{ 0xB6, "refresh status [StatusRefresh]" },
	{ 0xB7, "asleep [DmgSleep]" },
	{ 0xB8, "wake up [DmgSleepEnd]" },
	{ 0xBA, "throw up item [ThrowUpItem]" },
	{ 0xBB, "slip at edge [RimSuberi]" },
	{ 0xBC, "dazzled [RimMabushigari]" },
	{ 0xBD, "generic action (old) [CmcGenericActionOld]" },
	{ 0xBE, "generic action (old) [CmcGenericActionOld]" },
	{ 0xBF, "generic action (old) [CmcGenericActionOld]" },
	{ 0xC0, "generic action (old) [CmcGenericActionOld]" },
	{ 0xC1, "generic action (old) [CmcGenericActionOld]" },
	{ 0xC2, "generic action (old) [CmcGenericActionOld]" },
	{ 0xC3, "generic action (old) [CmcGenericActionOld]" },
	{ 0xC4, "generic action (old) [CmcGenericActionOld]" },
	{ 0xC5, "generic action (old) [CmcGenericActionOld]" },
	{ 0xC6, "generic action (old) [CmcGenericActionOld]" },
	{ 0xC7, "generic action (old) [CmcGenericActionOld]" },
	{ 0xC8, "generic action (old) [CmcGenericActionOld]" },
	{ 0xC9, "generic action (old) [CmcGenericActionOld]" },
	{ 0xCA, "generic action (old) [CmcGenericActionOld]" },
	{ 0xCB, "generic action (old) [CmcGenericActionOld]" },
	{ 0xCC, "generic action (old) [CmcGenericActionOld]" },
	{ 0xCD, "generic action (old) [CmcGenericActionOld]" },
	{ 0xCE, "generic action (old) [CmcGenericActionOld]" },
	{ 0xCF, "generic action (old) [CmcGenericActionOld]" },
	{ 0xD0, "generic action (old) [CmcGenericActionOld]" },
	{ 0xD1, "generic action (old) [CmcGenericActionOld]" },
	{ 0xD2, "receive item [ReceiveItem]" },
	{ 0xD3, "discard item [DiscardItem]" },
	{ 0xD4, "talk to pawn [CmcTalk]" },
	{ 0xD5, "forced wait [ForceWait]" },
	{ 0xD6, "invisible death [DmgInvisibleDead]" },
	{ 0xD8, "Grigori fight start wait [DragonSeq3StartWait]" },
	{ 0xD9, "Grigori fight death [DragonSeq3Death]" },
	{ 0xDA, "climbing enemy [EnemyClimb]" },
	{ 0xDB, "pick up small item [LiftBeginSmallItem]" },
	{ 0xDC, "climbing enemy [EnemyClimb]" },
	{ 0xDD, "climbing enemy [EnemyClimb]" },
	{ 0xDE, "climbing enemy [EnemyClimb]" },
	{ 0xDF, "climbing enemy [EnemyClimb]" },
	{ 0xE0, "climbing enemy [EnemyClimb]" },
	{ 0xE1, "climbing enemy [EnemyClimb]" },
	{ 0xE2, "climbing enemy [EnemyClimb]" },
	{ 0xE3, "grab four-legged enemy [Hagaijime4Feet]" },
	{ 0xE4, "crushed death [DmgHugebleDead]" },
	{ 0xE5, "put down small item [LiftEndSmallItem]" },
	{ 0xE7, "mount ballista [BallistaRideOn]" },
	{ 0xE8, "use ballista [BallistaCtrl]" },
	{ 0xE9, "generic action (old) [CmcGenericActionOld]" },
	{ 0xEA, "use anchor [UseAnchor]" },
	{ 0xEB, "pick up anchor [PickUpAnchor]" },
	{ 0xEC, "dead while down [DmgDownDead]" },
	{ 0xED, "cow run [CowRun]" },
	{ 0xEE, "knocked down [DmgDown]" },
	{ 0xEF, "knocked down loop [DmgUpDownLoop]" },
	{ 0xF0, "dead (knocked up) [DmgUpDead]" },
	{ 0xF1, "stand up (knocked up) [DmgUpStandUp]" },
	{ 0xF2, "generic action [CmcGenericAction]" },
	{ 0xF3, "fall (enemy 5800 sequence) [cEm5800Seq3FallPL]" },
	{ 0xF4, "moved by enemy 0600 [cEm0600ActPlayerMove]" },
	{ 0xF5, "fall (enemy 0600) [cEm0600ActPlayerFall]" },
	{ 0xF6, "climbing enemy [EnemyClimb]" },
	{ 0xF7, "fall from stamina loss [StaminaOutFall]" },
	{ 0xF8, "use magic item [MagicItem]" },
	{ 0xF9, "restrained [DmgRestraint]" },
	{ 0xFA, "restrained [DmgRestraint]" },
	{ 0xFB, "restrained [DmgRestraint]" },
	{ 0xFC, "restrained [DmgRestraint]" },
	{ 0xFD, "restrained [DmgRestraint]" },
	{ 0xFE, "door won't open [DontOpenDoor]" },
	{ 0xFF, "generic action [CmcGenericAction]" },
	{ 0x100, "fall damage [DmgFallHeight]" },
	{ 0x101, "frozen [DmgIce]" },
	{ 0x102, "put down carcass [PutCarcass]" },
};

static LPCSTR movementAnimName(int animId)
{
	for (const auto &anim : movementAnimNames)
		if (anim.first == animId)
			return anim.second;
	return "?? unknown";
}

// Logs "start" when the Arisen's animation ID changes and "end" with the number of
// hook calls (frames) it lasted when it is replaced or logging is turned off
static int movementLogAnim = -1, movementLogFrames;
static void movementLogEnd()
{
	if (movementLogAnim >= 0)
		LOG("movement end:   %02X %s x%d\n", movementLogAnim, movementAnimName(movementLogAnim), movementLogFrames);
	movementLogAnim = -1;
}
void __stdcall HMovementSpeedDebug(int animId)
{
	if (animId == movementLogAnim)
	{
		movementLogFrames++;
		return;
	}
	movementLogEnd();
	LOG("movement start: %02X %s\n", animId, movementAnimName(animId));
	movementLogAnim = animId;
	movementLogFrames = 1;
}

// movementSpeed applies always, or only while the weapon is sheathed if movementSpeedSeparate
// is set, in which case movementSpeedDrawn applies while it is drawn.
// Negative values mean vanilla speed for that state; the hook is off when no value applies.
float movementSpeed, movementSpeedDrawn;
bool movementSpeedSeparate;
// Multiplier actually applied by the hook: [0] = sheathed, [1] = drawn
float movementSpeedMul[2] asm("ddda_movementSpeedMul") __attribute__((used)) = { 1.0f, 1.0f };
// Arisen + 3 pawns: set by the draw animations (0x27 standing, 0x29 walking),
// cleared by the sheathe animations (0x28 standing, 0x2A walking)
char weaponDrawn[4] asm("ddda_weaponDrawn") __attribute__((used));

// Action IDs whose movement speed gets multiplied (see movementAnimNames for the names)
const WORD movementSpeedIdList[] =
{
	0x01, 0x02, 0x03, 0x05, 0x7D,	// walk, run, stop from sprint, sprint, sprint start
	0x34, 0x35, 0x36,	// grab ledge, hang from ledge, climb up ledge
	0x84, 0x85, 0x86,	// turn at wall
	0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F,	// ladder
	0x41, 0x42, 0x53, 0x54, 0x65, 0x66,	// walk/run while carrying (groups A, B, C)
};
// Lookup table built from movementSpeedIdList at startup, indexed by action ID
char movementSpeedIds[0x200] asm("ddda_movementSpeedIds") __attribute__((used));
LPBYTE pMovementSpeed, oMovementSpeed;

static bool movementSpeedEnabled() { return movementSpeed >= 0 || (movementSpeedSeparate && movementSpeedDrawn >= 0); }
static void updateMovementSpeedMul()
{
	float drawn = movementSpeedSeparate ? movementSpeedDrawn : movementSpeed;
	movementSpeedMul[0] = movementSpeed >= 0 ? movementSpeed : 1.0f;
	movementSpeedMul[1] = drawn >= 0 ? drawn : 1.0f;
}

void __declspec(naked) HMovementSpeed()
{
	asm("mov	0x3DEC(%edi),%esi");
	asm("mov	8(%esi),%esi");
	asm("cmp	$0,%esi");
	asm("jl 	3f");

	asm("mov	0x2DD4(%edi),%esi");
	asm("cmp	$0,%esi");
	asm("jle	3f");

	asm("cmpb	$1,%0" : : "m"(movementSpeedDebug));
	asm("jne	1f");

	asm("push	%esi");
	asm("mov	0x3DEC(%edi),%esi");
	asm("mov	8(%esi),%esi");
	asm("cmp	$0,%esi");
	asm("pop	%esi");
	asm("jne	1f");

	asm("pusha");
	asm("sub	$0x80,%esp");
	asm("movdqu	%xmm0,(%esp)");
	asm("movdqu	%xmm1,0x10(%esp)");
	asm("movdqu	%xmm2,0x20(%esp)");
	asm("movdqu	%xmm3,0x30(%esp)");
	asm("movdqu	%xmm4,0x40(%esp)");
	asm("movdqu	%xmm5,0x50(%esp)");
	asm("movdqu	%xmm6,0x60(%esp)");
	asm("movdqu	%xmm7,0x70(%esp)");

	asm("push	%esi");
	asm("call	%0" : : "m"(HMovementSpeedDebug));

	asm("movdqu	0x70(%esp),%xmm7");
	asm("movdqu	0x60(%esp),%xmm6");
	asm("movdqu	0x50(%esp),%xmm5");
	asm("movdqu	0x40(%esp),%xmm4");
	asm("movdqu	0x30(%esp),%xmm3");
	asm("movdqu	0x20(%esp),%xmm2");
	asm("movdqu	0x10(%esp),%xmm1");
	asm("movdqu	(%esp),%xmm0");
	asm("add	$0x80,%esp");
	asm("popa");

	asm("\n1:");
	// ebx = party index, then drawn state (0/1) of that party member
	asm("push	%ebx");
	asm("mov	0x3DEC(%edi),%ebx");
	asm("mov	8(%ebx),%ebx");
	asm("cmp	$4,%ebx");
	asm("jae	6f");
	asm("cmp	$0x27,%esi");//draw weapon (standing)
	asm("je 	4f");
	asm("cmp	$0x29,%esi");//draw weapon (walking)
	asm("jne	8f");
	asm("\n4:");
	asm("movb	$1,ddda_weaponDrawn(%ebx)");
	asm("\n8:");
	asm("cmp	$0x28,%esi");//sheathe weapon (standing)
	asm("je 	9f");
	asm("cmp	$0x2A,%esi");//sheathe weapon (walking)
	asm("jne	5f");
	asm("\n9:");
	asm("movb	$0,ddda_weaponDrawn(%ebx)");
	asm("\n5:");
	asm("movzbl	ddda_weaponDrawn(%ebx),%ebx");
	asm("jmp	7f");
	asm("\n6:");
	asm("xor	%ebx,%ebx");

	asm("\n7:");
	asm("cmp	$0x1FF,%esi");
	asm("ja 	10f");
	asm("cmpb	$0,ddda_movementSpeedIds(%esi)");
	asm("jne	2f");
	asm("\n10:");
	asm("pop	%ebx");
	asm("jmp	3f");

	asm("\n2:");
	asm("mulss	ddda_movementSpeedMul(,%ebx,4),%xmm0");
	asm("pop	%ebx");

	asm("\n3:");
	asm("jmp	*%0" : : "m"(oMovementSpeed));
}

float gatheringSpeed;
bool charCustomization, extendVerticalCam, disableAutoCam;
void renderMiscUI()
{
	if (ImGui::CollapsingHeader("Main"))
	{
		static bool borderlessFullscreen = config.getBool("main", "borderlessFullscreen", false);
		if (ImGui::Checkbox("Borderless fullscreen", &borderlessFullscreen))
			config.setBool("main", "borderlessFullscreen", borderlessFullscreen);
		if (ImGui::IsItemHovered())
			ImGui::SetTooltip("requires game restart");

		if (ImGui::Checkbox("Char customization", &charCustomization))
		{
			config.setBool("main", "charCustomization", charCustomization);
			Hooks::SwitchHook("CharCustomization", pCharCustomization, charCustomization);
		}

		if (ImGui::Checkbox("Camera - extend vertical", &extendVerticalCam))
		{
			config.setBool("main", "extendVerticalCam", extendVerticalCam);
			Hooks::SwitchHook("ExtendVerticalCam1", pExtendVerticalCam1, extendVerticalCam);
			Hooks::SwitchHook("ExtendVerticalCam2", pExtendVerticalCam2, extendVerticalCam);
			Hooks::SwitchHook("ExtendVerticalCamBow1", pExtendVerticalBow1, extendVerticalCam);
			Hooks::SwitchHook("ExtendVerticalCamBow2", pExtendVerticalBow2, extendVerticalCam);
		}

		if (ImGui::Checkbox("Camera - disable autocorrection", &disableAutoCam))
		{
			config.setBool("main", "disableAutoCam", disableAutoCam);
			Hooks::SwitchHook("DisableAutoCamV", pAutoCamV, disableAutoCam);
			Hooks::SwitchHook("DisableAutoCamH", pAutoCamH, disableAutoCam);
		}

		pair<int, const char*> weather[]{ { 0, "Clear sky" }, { 1, "Cloudy" }, { 2, "Foggy" }, { 3, "Vulcanic" } };
		ImGui::RadioButtons(GetBasePtr(0xB8780), weather);
		ImGui::Checkbox("Weather - post game", GetBasePtr<bool>(0xB33A8));

		ImGui::PushItemWidth(150.0f);
		if (ImGui::InputFloatEx("Gathering/Mining/Pickup speed", &gatheringSpeed, 0.1f, 1.0f, 100.0f, 1))
			config.setFloat("main", "gatheringSpeed", gatheringSpeed);

		bool prevState = fallHeight < 0;
		if (ImGui::InputFloatEx("Fall height", &fallHeight, 10.0f, -FLT_MAX, 0.0f))
		{
			config.setFloat("main", "fallHeight", fallHeight);
			if (prevState != (fallHeight < 0))
				Hooks::SwitchHook("FallHeight", pFallHeight, fallHeight < 0);
		}

		prevState = movementSpeedEnabled();
		bool speedChanged = false;
		if (ImGui::InputFloatEx("Movement speed", &movementSpeed, 0.1f, -1.0f))
		{
			config.setFloat("main", "movementSpeed", movementSpeed);
			speedChanged = true;
		}
		if (ImGui::IsItemHovered())
			ImGui::SetTooltip(movementSpeedSeparate ? "weapon sheathed, negative = vanilla" : "negative = vanilla");
		ImGui::SameLine();
		if (ImGui::Checkbox("Log", &movementSpeedDebug) && !movementSpeedDebug)
			movementLogEnd();
		if (ImGui::Checkbox("Separate movement speed in combat", &movementSpeedSeparate))
		{
			config.setBool("main", "movementSpeedSeparate", movementSpeedSeparate);
			speedChanged = true;
		}
		if (ImGui::IsItemHovered())
			ImGui::SetTooltip("use a different speed while the weapon is drawn");
		if (movementSpeedSeparate)
		{
			if (ImGui::InputFloatEx("Movement speed (drawn)", &movementSpeedDrawn, 0.1f, -1.0f))
			{
				config.setFloat("main", "movementSpeedDrawn", movementSpeedDrawn);
				speedChanged = true;
			}
			if (ImGui::IsItemHovered())
				ImGui::SetTooltip("weapon drawn, 1.0 or negative = vanilla");
		}
		if (speedChanged)
		{
			updateMovementSpeedMul();
			if (prevState != movementSpeedEnabled())
				Hooks::SwitchHook("MovementSpeed", pMovementSpeed, movementSpeedEnabled());
		}
		ImGui::PopItemWidth();
		if (movementSpeedDebug)
			ImGui::Text("Weapon drawn: Arisen %d, pawns %d %d %d",
				weaponDrawn[0], weaponDrawn[1], weaponDrawn[2], weaponDrawn[3]);

		if (ImGui::TreeNode("Jump mod"))
		{
			if (ImGui::Checkbox("Enabled", &jumpMod))
			{
				config.setBool("main", "jumpMod", jumpMod);
				Hooks::SwitchHook("JumpMod", pJumpMod1, jumpMod);
				Hooks::SwitchHook("JumpMod", pJumpMod2, jumpMod);
			}

			ImGui::TextUnformatted("Walking Jump");
			ImGui::TextUnformatted("Running Jump", 190.0f);
			ImGui::PushItemWidth(150.0f);
			static const char *labels1[5] = { "##Height", "##Length", "##Gravity", "##Damping", "##MoveSpeed" };
			static const char *labels2[5] = { "Height", "Length", "Gravity", "Damping", "MoveSpeed" };
			for (int i = 0; i < 5; i++)
			{
				if (ImGui::InputFloatEx(labels1[i], jumpMods + 1 + i, 0.1f))
					config.setFloats("main", "jumpMods", vector<float>(jumpMods + 1, jumpMods + 6));
				ImGui::SameLine();
				if (ImGui::InputFloatEx(labels2[i], jumpModsRun + 1 + i, 0.1f))
					config.setFloats("main", "jumpModsRun", vector<float>(jumpModsRun + 1, jumpModsRun + 6));
			}
			ImGui::PopItemWidth();
			ImGui::TreePop();
		}
	}
}

}

void Hooks::Misc()
{
	BYTE sigChar[] = { 0x83, 0xBB, 0x84, 0x02, 0x00, 0x00, 0x0B };	//cmp	dword ptr [ebx+284h], 0Bh
	if (FindSignature("CharCustomization", sigChar, &pCharCustomization))
	{
		charCustomization = config.getBool("main", "charCustomization", false);
		CreateHook("CharCustomization", pCharCustomization, (LPVOID)HCharCustomization, &oCharCustomization, charCustomization);
	}

	BYTE sigCam[] = { 0xF3, 0x0F, 0x10, 0x80, 0x8C, 0x00, 0x00, 0x00,	//movss	xmm0, dword ptr [eax+8Ch]
					0xF3, 0x0F, 0x10, 0x0D, 0xCC, 0xCC, 0xCC, 0xCC,		//movss	xmm1
					0xF3, 0x0F, 0x10, 0x11 };							//movss	xmm2, dword ptr [ecx]

	BYTE sigBow[] = { 0xF3, 0x0F, 0x10, 0x81, 0x8C, 0x00, 0x00, 0x00,	//movss	xmm0, dword ptr [ecx+8Ch]
					0xF3, 0x0F, 0x10, 0x0D, 0xCC, 0xCC, 0xCC, 0xCC,		//movss	xmm1
					0xF3, 0x0F, 0x10, 0x17 };							//movss	xmm2, dword ptr [edi]

	if (FindSignature("ExtendVerticalCam", sigCam, &pExtendVerticalCam1) &&
		FindSignature("ExtendVerticalCamBow", sigBow, &pExtendVerticalBow1))
	{
		pExtendVerticalCam1 += 8;
		pExtendVerticalCam2 = pExtendVerticalCam1 + 0x21;
		pExtendVerticalBow1 += 8;
		pExtendVerticalBow2 = pExtendVerticalBow1 + 0x27;

		extendVerticalCam = config.getBool("main", "extendVerticalCam", false);
		CreateHook("ExtendVerticalCam1", pExtendVerticalCam1, (LPVOID)HExtendVerticalCam1, &oExtendVerticalCam1, extendVerticalCam);
		CreateHook("ExtendVerticalCam2", pExtendVerticalCam2, (LPVOID)HExtendVerticalCam2, &oExtendVerticalCam2, extendVerticalCam);
		CreateHook("ExtendVerticalCamBow1", pExtendVerticalBow1, (LPVOID)HExtendVerticalBow1, &oExtendVerticalBow1, extendVerticalCam);
		CreateHook("ExtendVerticalCamBow2", pExtendVerticalBow2, (LPVOID)HExtendVerticalBow2, &oExtendVerticalBow2, extendVerticalCam);
	}

	BYTE sigV[] = { 0x80, 0xBE, 0xF0, 0x02, 0x00, 0x00, 0x00,	//cmp	byte ptr [esi+2F0h], 0
					0x0F, 0x85, 0xCC, 0xCC, 0x00, 0x00 };		//jnz
	BYTE sigH[] = { 0x80, 0xBA, 0xF1, 0x02, 0x00, 0x00, 0x00,	//cmp	byte ptr [edx+2F1h], 0
					0x0F, 0x85, 0xCC, 0xCC, 0x00, 0x00 };		//jnz
	if (FindSignature("DisableAutoCamV", sigV, &pAutoCamV) &&
		FindSignature("DisableAutoCamH", sigH, &pAutoCamH))
	{
		disableAutoCam = config.getBool("main", "disableAutoCam", false);
		CreateHook("DisableAutoCamV", pAutoCamV, (LPVOID)HAutoCamV, nullptr, disableAutoCam);
		CreateHook("DisableAutoCamH", pAutoCamH, (LPVOID)HAutoCamH, nullptr, disableAutoCam);
		oAutoCamV = pAutoCamV + 7;
		oAutoCamH = pAutoCamH + 7;
	}

	BYTE *pOffset;
	BYTE sigWeather[] = { 0x80, 0xB9, 0xA8, 0x33, 0x0B, 0x00, 0x00, 0x74, 0x15 };
	if (FindSignature("Weather", sigWeather, &pOffset))
	{
		CreateHook("Weather", pOffset, (LPVOID)HWeather, nullptr);
		oWeather = pOffset + 7;
	}

	gatheringSpeed = config.getFloat("main", "gatheringSpeed", 1.0f);
	BYTE sigGathering[] = { 0xBA, 0x68, 0x00, 0x00, 0x00, 0x8B, 0xCE, 0xE8, 0xCC, 0xCC, 0xCC, 0xCC, 0x84, 0xC0, 0x74 };
	if (FindSignature("Gathering", sigGathering, &pOffset))
	{
		pOffset += pOffset[sizeof sigGathering] + sizeof sigGathering + 5;
		Set<float*>((float**)pOffset, { &gatheringSpeed });
		for (int i = 0; i < 3; i++)
		{
			if (!Find("Gathering", pOffset, pOffset + 0x10000, sigGathering, &pOffset))
				break;
			pOffset += pOffset[sizeof sigGathering] + sizeof sigGathering + 5;
			Set<float*>((float**)pOffset, { &gatheringSpeed });
		}
	}

	// Loot pickup (cPlActPickUp) plays its motion (0xB6 high, 0xB5 low) with a constant 1.0 speed;
	// point those speed loads at gatheringSpeed too. Signatures start at "movss xmm0,[1.0]".
	BYTE sigPickUpHigh[] = { 0xF3, 0x0F, 0x10, 0x05, 0xCC, 0xCC, 0xCC, 0xCC, 0xF3, 0x0F, 0x11, 0x44, 0x24, 0x08, 0x0F, 0x57, 0xC0,
		0xF3, 0x0F, 0x11, 0x44, 0x24, 0x04, 0xF3, 0x0F, 0x10, 0x05, 0xCC, 0xCC, 0xCC, 0xCC, 0xF3, 0x0F, 0x11, 0x04, 0x24,
		0x6A, 0x00, 0x6A, 0x01, 0x68, 0xB6, 0x00, 0x00, 0x00 };
	BYTE sigPickUpLow[] = { 0xF3, 0x0F, 0x10, 0x05, 0xCC, 0xCC, 0xCC, 0xCC, 0xF3, 0x0F, 0x11, 0x44, 0x24, 0x08, 0x0F, 0x57, 0xC0,
		0xF3, 0x0F, 0x11, 0x44, 0x24, 0x04, 0xF3, 0x0F, 0x10, 0x05, 0xCC, 0xCC, 0xCC, 0xCC, 0xF3, 0x0F, 0x11, 0x04, 0x24,
		0x6A, 0x00, 0x6A, 0x01, 0x68, 0xB5, 0x00, 0x00, 0x00 };
	BYTE sigPickUpLow2[] = { 0xF3, 0x0F, 0x10, 0x05, 0xCC, 0xCC, 0xCC, 0xCC, 0x8B, 0x11, 0x8B, 0x82, 0x90, 0x00, 0x00, 0x00,
		0xF3, 0x0F, 0x11, 0x44, 0x24, 0x08, 0x0F, 0x57, 0xC0, 0xF3, 0x0F, 0x11, 0x44, 0x24, 0x04,
		0xF3, 0x0F, 0x10, 0x05, 0xCC, 0xCC, 0xCC, 0xCC, 0xF3, 0x0F, 0x11, 0x04, 0x24,
		0x6A, 0x00, 0x6A, 0x01, 0x68, 0xB5, 0x00, 0x00, 0x00 };
	if (FindSignature("PickUp (high)", sigPickUpHigh, &pOffset))
		Set<float*>((float**)(pOffset + 4), { &gatheringSpeed });
	if (FindSignature("PickUp (low)", sigPickUpLow, &pOffset))
		Set<float*>((float**)(pOffset + 4), { &gatheringSpeed });
	if (FindSignature("PickUp (low 2)", sigPickUpLow2, &pOffset))
		Set<float*>((float**)(pOffset + 4), { &gatheringSpeed });

	fallHeight = config.getFloat("main", "fallHeight", -1000.0f);
	BYTE sigFall[] = { 0xD9, 0x5C, 0x24, 0x0C, 0x80, 0xBE, 0xD0, 0x1E, 0x00, 0x00, 0x00 };
	if (FindSignature("FallHeight", sigFall, &pFallHeight))
		CreateHook("FallHeight", pFallHeight, (LPVOID)HFallHeight, &oFallHeight, fallHeight < 0);

	movementSpeed = config.getFloat("main", "movementSpeed", -1.0f);
	movementSpeedSeparate = config.getBool("main", "movementSpeedSeparate", false);
	movementSpeedDrawn = config.getFloat("main", "movementSpeedDrawn", 1.0f);
	updateMovementSpeedMul();
	for (WORD id : movementSpeedIdList)
		movementSpeedIds[id] = 1;
	BYTE sigMovement[] = { 0xF3, 0x0F, 0x11, 0x87, 0xE4, 0x0E, 0x00, 0x00, 0x5E, 0x0F, 0x28, 0xC1 };
	if (FindSignature("MovementSpeed", sigMovement, &pMovementSpeed))
		CreateHook("MovementSpeed", pMovementSpeed, (LPVOID)HMovementSpeed, &oMovementSpeed, movementSpeedEnabled());

	BYTE sigJump[] = { 0x8B, 0x40, 0x70, 0x56, 0x8B, 0x34, 0x88, 0x8B, 0x16, 0x8B, 0x42, 0x10 };
	if (FindSignature("JumpMod", sigJump, &pJumpMod1))
	{
		pJumpMod1 += sizeof sigJump;
		BYTE sigJump2[] = { 0xD9, 0x46, 0x04, 0xD9, 0x9F, 0xD8, 0x38, 0x00, 0x00 };
		if (Find("JumpMod", pJumpMod1, pJumpMod1 + 0x100, sigJump2, &pJumpMod2))
		{
			jumpMod = config.getBool("main", "jumpMod", false);
			auto mods = config.getFloats("main", "jumpMods");
			if (mods.size() == 5)
				copy(mods.begin(), mods.end(), jumpMods + 1);
			mods = config.getFloats("main", "jumpModsRun");
			if (mods.size() == 5)
				copy(mods.begin(), mods.end(), jumpModsRun + 1);
			CreateHook("JumpMod", pJumpMod1, (LPVOID)HJumpMod1, &oJumpMod1, jumpMod);
			CreateHook("JumpMod", pJumpMod2, (LPVOID)HJumpMod2, &oJumpMod2, jumpMod);
		}
	}

	InGameUIAdd(renderMiscUI);
}

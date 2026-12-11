#include <windows.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "orig.h"
#include "orig_auto.h"
#include "lifted_auto.h"
#include "imports_auto.h"
#include "globals_auto.h"

#include "hybrid/108_set_ptr.h"

/* 0x45c570 */
uint32_t SetPtr4c613c_GameStart_45c570(void)
{
    AM_TRACE(0x45c570);
    return SetPtr4c613c_GameStart_45c580();
}

/* 0x45c580 */
uint32_t SetPtr4c613c_GameStart_45c580(void)
{
    AM_TRACE(0x45c580);
    g_4c613c = g_4bd3c0;
    return g_4c613c;
}

/* 0x45c590 */
uint32_t SetPtr4c6154_PlayerVsComputer_45c590(void)
{
    AM_TRACE(0x45c590);
    return SetPtr4c6154_PlayerVsComputer_45c5a0();
}

/* 0x45c5a0 */
uint32_t SetPtr4c6154_PlayerVsComputer_45c5a0(void)
{
    AM_TRACE(0x45c5a0);
    g_4c6154 = g_4bd3c4;
    return g_4c6154;
}

/* 0x45c5b0 */
uint32_t SetPtr4c616c_PlayerCallsign_45c5b0(void)
{
    AM_TRACE(0x45c5b0);
    return SetPtr4c616c_PlayerCallsign_45c5c0();
}

/* 0x45c5c0 */
uint32_t SetPtr4c616c_PlayerCallsign_45c5c0(void)
{
    AM_TRACE(0x45c5c0);
    g_4c616c = g_4bd3c8;
    return g_4c616c;
}

/* 0x45c5d0 */
uint32_t SetPtr4c6184_CampaignSelect_45c5d0(void)
{
    AM_TRACE(0x45c5d0);
    return SetPtr4c6184_CampaignSelect_45c5e0();
}

/* 0x45c5e0 */
uint32_t SetPtr4c6184_CampaignSelect_45c5e0(void)
{
    AM_TRACE(0x45c5e0);
    g_4c6184 = g_4bd3cc;
    return g_4c6184;
}

/* 0x45c5f0 */
uint32_t SetPtr4c61b4_GameOptions_45c5f0(void)
{
    AM_TRACE(0x45c5f0);
    return SetPtr4c61b4_GameOptions_45c600();
}

/* 0x45c600 */
uint32_t SetPtr4c61b4_GameOptions_45c600(void)
{
    AM_TRACE(0x45c600);
    g_4c61b4 = g_4bd3d0;
    return g_4c61b4;
}

/* 0x45c610 */
uint32_t SetPtr4c61cc_ControlOptions_45c610(void)
{
    AM_TRACE(0x45c610);
    return SetPtr4c61cc_ControlOptions_45c620();
}

/* 0x45c620 */
uint32_t SetPtr4c61cc_ControlOptions_45c620(void)
{
    AM_TRACE(0x45c620);
    g_4c61cc = g_4bd3d4;
    return g_4c61cc;
}

/* 0x45c630 */
uint32_t SetPtr4c61e4_AudioOptions_45c630(void)
{
    AM_TRACE(0x45c630);
    return SetPtr4c61e4_AudioOptions_45c640();
}

/* 0x45c640 */
uint32_t SetPtr4c61e4_AudioOptions_45c640(void)
{
    AM_TRACE(0x45c640);
    g_4c61e4 = g_4bd3d8;
    return g_4c61e4;
}

/* 0x45c650 */
uint32_t SetPtr4c625c_SFXVolume_45c650(void)
{
    AM_TRACE(0x45c650);
    return SetPtr4c625c_SFXVolume_45c660();
}

/* 0x45c660 */
uint32_t SetPtr4c625c_SFXVolume_45c660(void)
{
    AM_TRACE(0x45c660);
    g_4c625c = g_4bd3dc;
    return g_4c625c;
}

/* 0x45c670 */
uint32_t SetPtr4c6274_MusicVolume_45c670(void)
{
    AM_TRACE(0x45c670);
    return SetPtr4c6274_MusicVolume_45c680();
}

/* 0x45c680 */
uint32_t SetPtr4c6274_MusicVolume_45c680(void)
{
    AM_TRACE(0x45c680);
    g_4c6274 = g_4bd3e0;
    return g_4c6274;
}

/* 0x45c690 */
uint32_t SetPtr4c628c_VoiceVolume_45c690(void)
{
    AM_TRACE(0x45c690);
    return SetPtr4c628c_VoiceVolume_45c6a0();
}

/* 0x45c6a0 */
uint32_t SetPtr4c628c_VoiceVolume_45c6a0(void)
{
    AM_TRACE(0x45c6a0);
    g_4c628c = g_4bd3e4;
    return g_4c628c;
}

/* 0x45c6b0 */
uint32_t SetPtr4c62a4_MissionComplete_45c6b0(void)
{
    AM_TRACE(0x45c6b0);
    return SetPtr4c62a4_MissionComplete_45c6c0();
}

/* 0x45c6c0 */
uint32_t SetPtr4c62a4_MissionComplete_45c6c0(void)
{
    AM_TRACE(0x45c6c0);
    g_4c62a4 = g_4bd4c4;
    return g_4c62a4;
}

/* 0x45c6d0 */
uint32_t SetPtr4c62bc_MissionWon_45c6d0(void)
{
    AM_TRACE(0x45c6d0);
    return SetPtr4c62bc_MissionWon_45c6e0();
}

/* 0x45c6e0 */
uint32_t SetPtr4c62bc_MissionWon_45c6e0(void)
{
    AM_TRACE(0x45c6e0);
    g_4c62bc = g_4bd4c8;
    return g_4c62bc;
}

/* 0x45c6f0 */
uint32_t SetPtr4c62d4_MissionFailedStr_45c6f0(void)
{
    AM_TRACE(0x45c6f0);
    return SetPtr4c62d4_MissionFailedStr_45c700();
}

/* 0x45c700 */
uint32_t SetPtr4c62d4_MissionFailedStr_45c700(void)
{
    AM_TRACE(0x45c700);
    g_4c62d4 = g_4bd4bc;
    return g_4c62d4;
}

/* 0x45c710 */
uint32_t SetPtr4c62ec_AnyKeyToContinue_45c710(void)
{
    AM_TRACE(0x45c710);
    return SetPtr4c62ec_AnyKeyToContinue_45c720();
}

/* 0x45c720 */
uint32_t SetPtr4c62ec_AnyKeyToContinue_45c720(void)
{
    AM_TRACE(0x45c720);
    g_4c62ec = g_4bd4c0;
    return g_4c62ec;
}

/* 0x45c730 */
uint32_t SetPtr4c631c_SargeActions_45c730(void)
{
    AM_TRACE(0x45c730);
    return SetPtr4c631c_SargeActions_45c740();
}

/* 0x45c740 */
uint32_t SetPtr4c631c_SargeActions_45c740(void)
{
    AM_TRACE(0x45c740);
    g_4c631c = g_4bd4cc;
    return g_4c631c;
}

/* 0x45c750 */
uint32_t SetPtr4c634c_BasicGameActions_45c750(void)
{
    AM_TRACE(0x45c750);
    return SetPtr4c634c_BasicGameActions_45c760();
}

/* 0x45c760 */
uint32_t SetPtr4c634c_BasicGameActions_45c760(void)
{
    AM_TRACE(0x45c760);
    g_4c634c = g_4bd4d0;
    return g_4c634c;
}

/* 0x45c770 */
uint32_t SetPtr4c6364_JoystickButtons_45c770(void)
{
    AM_TRACE(0x45c770);
    return SetPtr4c6364_JoystickButtons_45c780();
}

/* 0x45c780 */
uint32_t SetPtr4c6364_JoystickButtons_45c780(void)
{
    AM_TRACE(0x45c780);
    g_4c6364 = g_4bd4d4;
    return g_4c6364;
}

/* 0x45c790 */
uint32_t SetPtr4c637c_RotateRight_45c790(void)
{
    AM_TRACE(0x45c790);
    return SetPtr4c637c_RotateRight_45c7a0();
}

/* 0x45c7a0 */
uint32_t SetPtr4c637c_RotateRight_45c7a0(void)
{
    AM_TRACE(0x45c7a0);
    g_4c637c = g_4bd4d8;
    return 0;
}

/* 0x45c7b0 */
uint32_t SetPtr4c6394_RotateLeft_45c7b0(void)
{
    AM_TRACE(0x45c7b0);
    return SetPtr4c6394_RotateLeft_45c7c0();
}

/* 0x45c7c0 */
uint32_t SetPtr4c6394_RotateLeft_45c7c0(void)
{
    AM_TRACE(0x45c7c0);
    g_4c6394 = g_4bd4dc;
    return g_4c6394;
}

/* 0x45c7d0 */
uint32_t SetPtr4c63ac_RunForward_45c7d0(void)
{
    AM_TRACE(0x45c7d0);
    return SetPtr4c63ac_RunForward_45c7e0();
}

/* 0x45c7e0 */
uint32_t SetPtr4c63ac_RunForward_45c7e0(void)
{
    AM_TRACE(0x45c7e0);
    g_4c63ac = g_4bd4e0;
    return g_4c63ac;
}

/* 0x45c7f0 */
uint32_t SetPtr4c63c4_WalkForward_45c7f0(void)
{
    AM_TRACE(0x45c7f0);
    return SetPtr4c63c4_WalkForward_45c800();
}

/* 0x45c800 */
uint32_t SetPtr4c63c4_WalkForward_45c800(void)
{
    AM_TRACE(0x45c800);
    g_4c63c4 = g_4bd4e4;
    return g_4c63c4;
}

/* 0x45c810 */
uint32_t SetPtr4c63dc_WalkBackward_45c810(void)
{
    AM_TRACE(0x45c810);
    return SetPtr4c63dc_WalkBackward_45c820();
}

/* 0x45c820 */
uint32_t SetPtr4c63dc_WalkBackward_45c820(void)
{
    AM_TRACE(0x45c820);
    g_4c63dc = g_4bd4e8;
    return g_4c63dc;
}

/* 0x45c830 */
uint32_t SetPtr4c63f4_TurretRight_45c830(void)
{
    AM_TRACE(0x45c830);
    return SetPtr4c63f4_TurretRight_45c840();
}

/* 0x45c840 */
uint32_t SetPtr4c63f4_TurretRight_45c840(void)
{
    AM_TRACE(0x45c840);
    g_4c63f4 = g_4bd4ec;
    return g_4c63f4;
}

/* 0x45c850 */
uint32_t SetPtr4c640c_TurretLeft_45c850(void)
{
    AM_TRACE(0x45c850);
    return SetPtr4c640c_TurretLeft_45c860();
}

/* 0x45c860 */
uint32_t SetPtr4c640c_TurretLeft_45c860(void)
{
    AM_TRACE(0x45c860);
    g_4c640c = g_4bd4f0;
    return g_4c640c;
}

/* 0x45c870 */
uint32_t SetPtr4c6424_Fire_45c870(void)
{
    AM_TRACE(0x45c870);
    return SetPtr4c6424_Fire_45c880();
}

/* 0x45c880 */
uint32_t SetPtr4c6424_Fire_45c880(void)
{
    AM_TRACE(0x45c880);
    g_4c6424 = g_4bd4f4;
    return 0;
}

/* 0x45c890 */
uint32_t SetPtr4c643c_StopBrake_45c890(void)
{
    AM_TRACE(0x45c890);
    return SetPtr4c643c_StopBrake_45c8a0();
}

/* 0x45c8a0 */
uint32_t SetPtr4c643c_StopBrake_45c8a0(void)
{
    AM_TRACE(0x45c8a0);
    g_4c643c = g_4bd4f8;
    return g_4c643c;
}

/* 0x45c8b0 */
uint32_t SetPtr4c6454_Slow_45c8b0(void)
{
    AM_TRACE(0x45c8b0);
    return SetPtr4c6454_Slow_45c8c0();
}

/* 0x45c8c0 */
uint32_t SetPtr4c6454_Slow_45c8c0(void)
{
    AM_TRACE(0x45c8c0);
    g_4c6454 = g_4bd4fc;
    return g_4c6454;
}

/* 0x45c8d0 */
uint32_t SetPtr4c646c_MainWeapon_45c8d0(void)
{
    AM_TRACE(0x45c8d0);
    return SetPtr4c646c_MainWeapon_45c8e0();
}

/* 0x45c8e0 */
uint32_t SetPtr4c646c_MainWeapon_45c8e0(void)
{
    AM_TRACE(0x45c8e0);
    g_4c646c = g_4bd500;
    return g_4c646c;
}

/* 0x45c8f0 */
uint32_t SetPtr4c6484_HeavyWeapon_45c8f0(void)
{
    AM_TRACE(0x45c8f0);
    return SetPtr4c6484_HeavyWeapon_45c900();
}

/* 0x45c900 */
uint32_t SetPtr4c6484_HeavyWeapon_45c900(void)
{
    AM_TRACE(0x45c900);
    g_4c6484 = g_4bd504;
    return g_4c6484;
}

/* 0x45c910 */
uint32_t SetPtr4c649c_SpecialItem_45c910(void)
{
    AM_TRACE(0x45c910);
    return SetPtr4c649c_SpecialItem_45c920();
}

/* 0x45c920 */
uint32_t SetPtr4c649c_SpecialItem_45c920(void)
{
    AM_TRACE(0x45c920);
    g_4c649c = g_4bd508;
    return g_4c649c;
}

/* 0x45c930 */
uint32_t SetPtr4c64b4_Dive_45c930(void)
{
    AM_TRACE(0x45c930);
    return SetPtr4c64b4_Dive_45c940();
}

/* 0x45c940 */
uint32_t SetPtr4c64b4_Dive_45c940(void)
{
    AM_TRACE(0x45c940);
    g_4c64b4 = g_4bd50c;
    return 0;
}

/* 0x45c950 */
uint32_t SetPtr4c64cc_RollLeft_45c950(void)
{
    AM_TRACE(0x45c950);
    return SetPtr4c64cc_RollLeft_45c960();
}

/* 0x45c960 */
uint32_t SetPtr4c64cc_RollLeft_45c960(void)
{
    AM_TRACE(0x45c960);
    g_4c64cc = g_4bd510;
    return g_4c64cc;
}

/* 0x45c970 */
uint32_t SetPtr4c64e4_RollRight_45c970(void)
{
    AM_TRACE(0x45c970);
    return SetPtr4c64e4_RollRight_45c980();
}

/* 0x45c980 */
uint32_t SetPtr4c64e4_RollRight_45c980(void)
{
    AM_TRACE(0x45c980);
    g_4c64e4 = g_4bd514;
    return g_4c64e4;
}

/* 0x45c990 */
uint32_t SetPtr4c64fc_RaisePosition_45c990(void)
{
    AM_TRACE(0x45c990);
    return SetPtr4c64fc_RaisePosition_45c9a0();
}

/* 0x45c9a0 */
uint32_t SetPtr4c64fc_RaisePosition_45c9a0(void)
{
    AM_TRACE(0x45c9a0);
    g_4c64fc = g_4bd518;
    return 0;
}

/* 0x45c9b0 */
uint32_t SetPtr4c6514_LowerPosition_45c9b0(void)
{
    AM_TRACE(0x45c9b0);
    return SetPtr4c6514_LowerPosition_45c9c0();
}

/* 0x45c9c0 */
uint32_t SetPtr4c6514_LowerPosition_45c9c0(void)
{
    AM_TRACE(0x45c9c0);
    g_4c6514 = g_4bd51c;
    return g_4c6514;
}

/* 0x45c9d0 */
uint32_t SetPtr4c652c_Stand_45c9d0(void)
{
    AM_TRACE(0x45c9d0);
    return SetPtr4c652c_Stand_45c9e0();
}

/* 0x45c9e0 */
uint32_t SetPtr4c652c_Stand_45c9e0(void)
{
    AM_TRACE(0x45c9e0);
    g_4c652c = g_4bd520;
    return g_4c652c;
}

/* 0x45c9f0 */
uint32_t SetPtr4c6544_Kneel_45c9f0(void)
{
    AM_TRACE(0x45c9f0);
    return SetPtr4c6544_Kneel_45ca00();
}

/* 0x45ca00 */
uint32_t SetPtr4c6544_Kneel_45ca00(void)
{
    AM_TRACE(0x45ca00);
    g_4c6544 = g_4bd524;
    return g_4c6544;
}

/* 0x45ca10 */
uint32_t SetPtr4c655c_Prone_45ca10(void)
{
    AM_TRACE(0x45ca10);
    return SetPtr4c655c_Prone_45ca20();
}

/* 0x45ca20 */
uint32_t SetPtr4c655c_Prone_45ca20(void)
{
    AM_TRACE(0x45ca20);
    g_4c655c = g_4bd528;
    return g_4c655c;
}

/* 0x45ca30 */
uint32_t StoreEnterVehicleStringAtG4c6574_Thunk_45ca30(void)
{
    AM_TRACE(0x45ca30);
    return StoreEnterVehicleStringAtG4c6574_45ca40();
}

/* 0x45ca40 */
uint32_t StoreEnterVehicleStringAtG4c6574_45ca40(void)
{
    AM_TRACE(0x45ca40);
    g_4c6574 = g_4bd52c;
    return g_4c6574;
}

/* 0x45ca50 */
uint32_t SetPtr4c658c_DropItem_45ca50(void)
{
    AM_TRACE(0x45ca50);
    return SetPtr4c658c_DropItem_45ca60();
}

/* 0x45ca60 */
uint32_t SetPtr4c658c_DropItem_45ca60(void)
{
    AM_TRACE(0x45ca60);
    g_4c658c = g_4bd530;
    return g_4c658c;
}

/* 0x45ca70 */
uint32_t SetPtr4c65a4_Follow_45ca70(void)
{
    AM_TRACE(0x45ca70);
    return SetPtr4c65a4_Follow_45ca80();
}

/* 0x45ca80 */
uint32_t SetPtr4c65a4_Follow_45ca80(void)
{
    AM_TRACE(0x45ca80);
    g_4c65a4 = g_4bd534;
    return g_4c65a4;
}

/* 0x45ca90 */
uint32_t SetPtr4c65bc_Attack_45ca90(void)
{
    AM_TRACE(0x45ca90);
    return SetPtr4c65bc_Attack_45caa0();
}

/* 0x45caa0 */
uint32_t SetPtr4c65bc_Attack_45caa0(void)
{
    AM_TRACE(0x45caa0);
    g_4c65bc = g_4bd538;
    return g_4c65bc;
}

/* 0x45cab0 */
uint32_t SetPtr4c65d4_Defend_45cab0(void)
{
    AM_TRACE(0x45cab0);
    return SetPtr4c65d4_Defend_45cac0();
}

/* 0x45cac0 */
uint32_t SetPtr4c65d4_Defend_45cac0(void)
{
    AM_TRACE(0x45cac0);
    g_4c65d4 = g_4bd53c;
    return g_4c65d4;
}

/* 0x45cad0 */
uint32_t SetPtr4c65ec_AirStrike_45cad0(void)
{
    AM_TRACE(0x45cad0);
    return SetPtr4c65ec_AirStrike_45cae0();
}

/* 0x45cae0 */
uint32_t SetPtr4c65ec_AirStrike_45cae0(void)
{
    AM_TRACE(0x45cae0);
    g_4c65ec = g_4bd540;
    return g_4c65ec;
}

/* 0x45caf0 */
uint32_t SetPtr4c6604_AirDrop_45caf0(void)
{
    AM_TRACE(0x45caf0);
    return SetPtr4c6604_AirDrop_45cb00();
}

/* 0x45cb00 */
uint32_t SetPtr4c6604_AirDrop_45cb00(void)
{
    AM_TRACE(0x45cb00);
    g_4c6604 = g_4bd544;
    return g_4c6604;
}

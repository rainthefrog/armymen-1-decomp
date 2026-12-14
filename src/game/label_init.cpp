#include <windows.h>
#include <math.h>
#include "game.h"
#include "globals.h"
#include "imports.h"
#include "input.h"
#include "game_decls.h"
#include "game_decls_auto.h"
#include "lifted_decls.h"
#include "imports_auto.h"
#include "globals_auto.h"

/* 0x45c570 */
uint32_t Label_InitGameStartThunk(void)
{
    return Label_InitGameStart();
}

/* 0x45c580 */
uint32_t Label_InitGameStart(void)
{
    g_gameStartLabel = g_defaultGameStartLabel;
    return g_gameStartLabel;
}

/* 0x45c590 */
uint32_t Label_InitPlayerVsComputerThunk(void)
{
    return Label_InitPlayerVsComputer();
}

/* 0x45c5a0 */
uint32_t Label_InitPlayerVsComputer(void)
{
    g_playerVsComputerLabel = g_defaultPlayerVsComputerLabel;
    return g_playerVsComputerLabel;
}

/* 0x45c5b0 */
uint32_t Label_InitPlayerCallsignThunk(void)
{
    return Label_InitPlayerCallsign();
}

/* 0x45c5c0 */
uint32_t Label_InitPlayerCallsign(void)
{
    g_playerCallsignLabel = g_defaultPlayerCallsignLabel;
    return g_playerCallsignLabel;
}

/* 0x45c5d0 */
uint32_t Label_InitCampaignSelectThunk(void)
{
    return Label_InitCampaignSelect();
}

/* 0x45c5e0 */
uint32_t Label_InitCampaignSelect(void)
{
    g_campaignSelectLabel = g_defaultCampaignSelectLabel;
    return g_campaignSelectLabel;
}

/* 0x45c5f0 */
uint32_t Label_InitGameOptionsThunk(void)
{
    return Label_InitGameOptions();
}

/* 0x45c600 */
uint32_t Label_InitGameOptions(void)
{
    g_gameOptionsLabel = g_defaultGameOptionsLabel;
    return g_gameOptionsLabel;
}

/* 0x45c610 */
uint32_t Label_InitControlOptionsThunk(void)
{
    return Label_InitControlOptions();
}

/* 0x45c620 */
uint32_t Label_InitControlOptions(void)
{
    g_controlOptionsLabel = g_defaultControlOptionsLabel;
    return g_controlOptionsLabel;
}

/* 0x45c630 */
uint32_t Label_InitAudioOptionsThunk(void)
{
    return Label_InitAudioOptions();
}

/* 0x45c640 */
uint32_t Label_InitAudioOptions(void)
{
    g_audioOptionsLabel = g_defaultAudioOptionsLabel;
    return g_audioOptionsLabel;
}

/* 0x45c650 */
uint32_t Label_InitSfxVolumeThunk(void)
{
    return Label_InitSfxVolume();
}

/* 0x45c660 */
uint32_t Label_InitSfxVolume(void)
{
    g_sfxVolumeLabel = g_defaultSfxVolumeLabel;
    return g_sfxVolumeLabel;
}

/* 0x45c670 */
uint32_t Label_InitMusicVolumeThunk(void)
{
    return Label_InitMusicVolume();
}

/* 0x45c680 */
uint32_t Label_InitMusicVolume(void)
{
    g_musicVolumeLabel = g_defaultMusicVolumeLabel;
    return g_musicVolumeLabel;
}

/* 0x45c690 */
uint32_t Label_InitVoiceVolumeThunk(void)
{
    return Label_InitVoiceVolume();
}

/* 0x45c6a0 */
uint32_t Label_InitVoiceVolume(void)
{
    g_voiceVolumeLabel = g_defaultVoiceVolumeLabel;
    return g_voiceVolumeLabel;
}

/* 0x45c6b0 */
uint32_t Label_InitMissionCompleteThunk(void)
{
    return Label_InitMissionComplete();
}

/* 0x45c6c0 */
uint32_t Label_InitMissionComplete(void)
{
    g_missionCompleteLabel = g_defaultMissionCompleteLabel;
    return g_missionCompleteLabel;
}

/* 0x45c6d0 */
uint32_t Label_InitMissionWonThunk(void)
{
    return Label_InitMissionWon();
}

/* 0x45c6e0 */
uint32_t Label_InitMissionWon(void)
{
    g_missionWonLabel = g_defaultMissionWonLabel;
    return g_missionWonLabel;
}

/* 0x45c6f0 */
uint32_t Label_InitMissionFailedThunk(void)
{
    return Label_InitMissionFailed();
}

/* 0x45c700 */
uint32_t Label_InitMissionFailed(void)
{
    g_missionFailedLabel = g_defaultMissionFailedLabel;
    return g_missionFailedLabel;
}

/* 0x45c710 */
uint32_t Label_InitAnyKeyToContinueThunk(void)
{
    return Label_InitAnyKeyToContinue();
}

/* 0x45c720 */
uint32_t Label_InitAnyKeyToContinue(void)
{
    g_anyKeyToContinueLabel = g_defaultAnyKeyToContinueLabel;
    return g_anyKeyToContinueLabel;
}

/* 0x45c730 */
uint32_t Label_InitSargeActionsThunk(void)
{
    return Label_InitSargeActions();
}

/* 0x45c740 */
uint32_t Label_InitSargeActions(void)
{
    g_sargeActionsLabel = g_defaultSargeActionsLabel;
    return g_sargeActionsLabel;
}

/* 0x45c750 */
uint32_t Label_InitBasicGameActionsThunk(void)
{
    return Label_InitBasicGameActions();
}

/* 0x45c760 */
uint32_t Label_InitBasicGameActions(void)
{
    g_basicGameActionsLabel = g_defaultBasicGameActionsLabel;
    return g_basicGameActionsLabel;
}

/* 0x45c770 */
uint32_t Label_InitJoystickButtonsThunk(void)
{
    return Label_InitJoystickButtons();
}

/* 0x45c780 */
uint32_t Label_InitJoystickButtons(void)
{
    g_joystickButtonsLabel = g_defaultJoystickButtonsLabel;
    return g_joystickButtonsLabel;
}

/* 0x45c790 */
uint32_t Label_InitRotateRightThunk(void)
{
    return Label_InitRotateRight();
}

/* 0x45c7a0 */
uint32_t Label_InitRotateRight(void)
{
    g_rotateRightLabel = g_defaultRotateRightLabel;
    return 0;
}

/* 0x45c7b0 */
uint32_t Label_InitRotateLeftThunk(void)
{
    return Label_InitRotateLeft();
}

/* 0x45c7c0 */
uint32_t Label_InitRotateLeft(void)
{
    g_rotateLeftLabel = g_defaultRotateLeftLabel;
    return g_rotateLeftLabel;
}

/* 0x45c7d0 */
uint32_t Label_InitRunForwardThunk(void)
{
    return Label_InitRunForward();
}

/* 0x45c7e0 */
uint32_t Label_InitRunForward(void)
{
    g_runForwardLabel = g_defaultRunForwardLabel;
    return g_runForwardLabel;
}

/* 0x45c7f0 */
uint32_t Label_InitWalkForwardThunk(void)
{
    return Label_InitWalkForward();
}

/* 0x45c800 */
uint32_t Label_InitWalkForward(void)
{
    g_walkForwardLabel = g_defaultWalkForwardLabel;
    return g_walkForwardLabel;
}

/* 0x45c810 */
uint32_t Label_InitWalkBackwardThunk(void)
{
    return Label_InitWalkBackward();
}

/* 0x45c820 */
uint32_t Label_InitWalkBackward(void)
{
    g_walkBackwardLabel = g_defaultWalkBackwardLabel;
    return g_walkBackwardLabel;
}

/* 0x45c830 */
uint32_t Label_InitTurretRightThunk(void)
{
    return Label_InitTurretRight();
}

/* 0x45c840 */
uint32_t Label_InitTurretRight(void)
{
    g_turretRightLabel = g_defaultTurretRightLabel;
    return g_turretRightLabel;
}

/* 0x45c850 */
uint32_t Label_InitTurretLeftThunk(void)
{
    return Label_InitTurretLeft();
}

/* 0x45c860 */
uint32_t Label_InitTurretLeft(void)
{
    g_turretLeftLabel = g_defaultTurretLeftLabel;
    return g_turretLeftLabel;
}

/* 0x45c870 */
uint32_t Label_InitFireThunk(void)
{
    return Label_InitFire();
}

/* 0x45c880 */
uint32_t Label_InitFire(void)
{
    g_fireLabel = g_defaultFireLabel;
    return 0;
}

/* 0x45c890 */
uint32_t Label_InitStopBrakeThunk(void)
{
    return Label_InitStopBrake();
}

/* 0x45c8a0 */
uint32_t Label_InitStopBrake(void)
{
    g_stopBrakeLabel = g_defaultStopBrakeLabel;
    return g_stopBrakeLabel;
}

/* 0x45c8b0 */
uint32_t Label_InitSlowThunk(void)
{
    return Label_InitSlow();
}

/* 0x45c8c0 */
uint32_t Label_InitSlow(void)
{
    g_slowLabel = g_defaultSlowLabel;
    return g_slowLabel;
}

/* 0x45c8d0 */
uint32_t Label_InitMainWeaponThunk(void)
{
    return Label_InitMainWeapon();
}

/* 0x45c8e0 */
uint32_t Label_InitMainWeapon(void)
{
    g_mainWeaponLabel = g_defaultMainWeaponLabel;
    return g_mainWeaponLabel;
}

/* 0x45c8f0 */
uint32_t Label_InitHeavyWeaponThunk(void)
{
    return Label_InitHeavyWeapon();
}

/* 0x45c900 */
uint32_t Label_InitHeavyWeapon(void)
{
    g_heavyWeaponLabel = g_defaultHeavyWeaponLabel;
    return g_heavyWeaponLabel;
}

/* 0x45c910 */
uint32_t Label_InitSpecialItemThunk(void)
{
    return Label_InitSpecialItem();
}

/* 0x45c920 */
uint32_t Label_InitSpecialItem(void)
{
    g_specialItemLabel = g_defaultSpecialItemLabel;
    return g_specialItemLabel;
}

/* 0x45c930 */
uint32_t Label_InitDiveThunk(void)
{
    return Label_InitDive();
}

/* 0x45c940 */
uint32_t Label_InitDive(void)
{
    g_diveLabel = g_defaultDiveLabel;
    return 0;
}

/* 0x45c950 */
uint32_t Label_InitRollLeftThunk(void)
{
    return Label_InitRollLeft();
}

/* 0x45c960 */
uint32_t Label_InitRollLeft(void)
{
    g_rollLeftLabel = g_defaultRollLeftLabel;
    return g_rollLeftLabel;
}

/* 0x45c970 */
uint32_t Label_InitRollRightThunk(void)
{
    return Label_InitRollRight();
}

/* 0x45c980 */
uint32_t Label_InitRollRight(void)
{
    g_rollRightLabel = g_defaultRollRightLabel;
    return g_rollRightLabel;
}

/* 0x45c990 */
uint32_t Label_InitRaisePositionThunk(void)
{
    return Label_InitRaisePosition();
}

/* 0x45c9a0 */
uint32_t Label_InitRaisePosition(void)
{
    g_raisePositionLabel = g_defaultRaisePositionLabel;
    return 0;
}

/* 0x45c9b0 */
uint32_t Label_InitLowerPositionThunk(void)
{
    return Label_InitLowerPosition();
}

/* 0x45c9c0 */
uint32_t Label_InitLowerPosition(void)
{
    g_lowerPositionLabel = g_defaultLowerPositionLabel;
    return g_lowerPositionLabel;
}

/* 0x45c9d0 */
uint32_t Label_InitStandThunk(void)
{
    return Label_InitStand();
}

/* 0x45c9e0 */
uint32_t Label_InitStand(void)
{
    g_standLabel = g_defaultStandLabel;
    return g_standLabel;
}

/* 0x45c9f0 */
uint32_t Label_InitKneelThunk(void)
{
    return Label_InitKneel();
}

/* 0x45ca00 */
uint32_t Label_InitKneel(void)
{
    g_kneelLabel = g_defaultKneelLabel;
    return g_kneelLabel;
}

/* 0x45ca10 */
uint32_t Label_InitProneThunk(void)
{
    return Label_InitProne();
}

/* 0x45ca20 */
uint32_t Label_InitProne(void)
{
    g_proneLabel = g_defaultProneLabel;
    return g_proneLabel;
}

/* 0x45ca30 */
uint32_t Label_InitEnterVehicleThunk(void)
{
    return Label_InitEnterVehicle();
}

/* 0x45ca40 */
uint32_t Label_InitEnterVehicle(void)
{
    g_enterVehicleLabel = g_defaultEnterVehicleLabel;
    return g_enterVehicleLabel;
}

/* 0x45ca50 */
uint32_t Label_InitDropItemThunk(void)
{
    return Label_InitDropItem();
}

/* 0x45ca60 */
uint32_t Label_InitDropItem(void)
{
    g_dropItemLabel = g_defaultDropItemLabel;
    return g_dropItemLabel;
}

/* 0x45ca70 */
uint32_t Label_InitHkThunk(void)
{
    return Label_InitHk();
}

/* 0x45ca80 */
uint32_t Label_InitHk(void)
{
    g_hkLabel = g_defaultHkLabel;
    return g_hkLabel;
}

/* 0x45ca90 */
uint32_t Label_InitAttackThunk(void)
{
    return Label_InitAttack();
}

/* 0x45caa0 */
uint32_t Label_InitAttack(void)
{
    g_attackLabel = g_defaultAttackLabel;
    return g_attackLabel;
}

/* 0x45cab0 */
uint32_t Label_InitDefendThunk(void)
{
    return Label_InitDefend();
}

/* 0x45cac0 */
uint32_t Label_InitDefend(void)
{
    g_defendLabel = g_defaultDefendLabel;
    return g_defendLabel;
}

/* 0x45cad0 */
uint32_t Label_InitAirStrikeThunk(void)
{
    return Label_InitAirStrike();
}

/* 0x45cae0 */
uint32_t Label_InitAirStrike(void)
{
    g_airStrikeLabel = g_defaultAirStrikeLabel;
    return g_airStrikeLabel;
}

/* 0x45caf0 */
uint32_t Label_InitAirDropThunk(void)
{
    return Label_InitAirDrop();
}

/* 0x45cb00 */
uint32_t Label_InitAirDrop(void)
{
    g_airDropLabel = g_defaultAirDropLabel;
    return g_airDropLabel;
}

/* 0x45cb10 */
uint32_t Label_InitReconThunk(void)
{
    return Label_InitRecon();
}

/* 0x45cb20 */
uint32_t Label_InitRecon(void)
{
    g_reconLabel = g_defaultReconLabel;
    return g_reconLabel;
}

/* 0x45cb30 */
uint32_t Label_InitFastAttackThunk(void)
{
    return Label_InitFastAttack();
}

/* 0x45cb40 */
uint32_t Label_InitFastAttack(void)
{
    g_fastAttackLabel = g_defaultFastAttackLabel;
    return g_fastAttackLabel;
}

/* 0x45cb50 */
uint32_t Label_InitFastDefendThunk(void)
{
    return Label_InitFastDefend();
}

/* 0x45cb60 */
uint32_t Label_InitFastDefend(void)
{
    g_fastDefendLabel = g_defaultFastDefendLabel;
    return g_fastDefendLabel;
}

/* 0x45cb70 */
uint32_t Label_InitSendThunk(void)
{
    return Label_InitSend();
}

/* 0x45cb80 */
uint32_t Label_InitSend(void)
{
    g_sendLabel = g_defaultSendLabel;
    return g_sendLabel;
}

/* 0x45cb90 */
uint32_t Label_InitUnitScrollThunk(void)
{
    return Label_InitUnitScroll();
}

/* 0x45cba0 */
uint32_t Label_InitUnitScroll(void)
{
    g_unitScrollLabel = g_defaultUnitScrollLabel;
    return g_unitScrollLabel;
}

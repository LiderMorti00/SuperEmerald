#ifndef GUARD_SINNOH_SPECIALS_H
#define GUARD_SINNOH_SPECIALS_H

// Proyecto Sinnoh: specials propios para eventos de Platino
void SinnohRotomAppliance(void);
void SinnohPartyHasRotom(void);
void SinnohRandomFossil(void);
void SinnohLeadMonIsCute(void);
void SinnohNewsPressPick(void);
void SinnohPartyHasSpecies(void);

void SinnohTrophyGardenPick(void);
u16 SinnohTrophyGardenOverride(void);
void SinnohHoneyTreeMon(void);
void SinnohMarshBinoculars(void);
void SinnohHoneyState(void);
void SinnohHoneySlather(void);
void SinnohHoneyClear(void);
void SinnohHoneyAdvanceDay(void);
void SinnohDayOfWeek(void);
void SinnohBattlegroundSelect(void);
void SE_DojoSelectLeaders(void);
void SinnohBattlegroundMsgSet(void);
void SinnohMaidTarget(void);
void SinnohAddBattleTurns(void);
void SinnohRestaurantSetup(void);
void SinnohRestaurantCouple(void);
void SinnohRestaurantVariant(void);
void SinnohPartyMaxRibbons(void);
void SinnohSpaTreatment(void);
void SinnohUnownFormsCount(void);
void SinnohCountAllMons(void);

void SE_SetTransferredSpeciesFromBox(void);
u32 SeGetBattlegroundLeadersToday(u32 *seedPtr);
void SeGetDojoLeadersToday(u8 *leaders);
#endif // GUARD_SINNOH_SPECIALS_H

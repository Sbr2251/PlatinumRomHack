#ifndef POKEPLATINUM_MEGA_EVOLUTION_H
#define POKEPLATINUM_MEGA_EVOLUTION_H

#include "struct_decls/battle_system.h"

#include "battle/battle_context.h"

BOOL BattleSystem_CanMegaEvolve(BattleSystem *battleSys, BattleContext *battleCtx, int battler);
void BattleSystem_CheckMegaEvolutionTrigger(BattleSystem *battleSys, BattleContext *battleCtx, int battler);
void BattleSystem_MegaEvolve(BattleSystem *battleSys, BattleContext *battleCtx, int battler);
void BattleSystem_RevertMegaEvolution(BattleSystem *battleSys);

#endif // POKEPLATINUM_BATTLE_MEGA_EVOLUTION_H

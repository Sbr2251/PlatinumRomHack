#include "battle/mega_evolution.h"

#include "constants/battle.h"
#include "constants/forms.h"
#include "constants/heap.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "generated/species_data_params.h"

#include "battle/battle_context.h"
#include "battle/battle_system.h"
#include "battle/ov16_0223DF00.h"

#include "bag.h"
#include "nitro.h"
#include "pokemon.h"
#include "system.h"

BOOL BattleSystem_CanMegaEvolve(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    // Check if already Mega Evolved
    if (battleCtx->megaEvolveMask & (1 << battler)) {
        return FALSE;
    }

    // Check Key Item (Mega Ring) for Player
    if (Battler_Side(battleSys, battler) == BATTLE_SIDE_PLAYER) {
        Bag *bag = BattleSystem_Bag(battleSys);
        if (Bag_GetItemQuantity(bag, ITEM_MEGA_RING, HEAP_ID_BATTLE) == 0) {
            return FALSE;
        }
    }

    BattleMon *mon = &battleCtx->battleMons[battler];
    int heldItem = mon->heldItem;
    int species = mon->species;
    int form = mon->formNum;

    if (species == SPECIES_CHARIZARD) {
        if (heldItem == ITEM_CHARIZARDITE_X && form != CHARIZARD_FORM_MEGA_X) {
            return TRUE;
        }
        if (heldItem == ITEM_CHARIZARDITE_Y && form != CHARIZARD_FORM_MEGA_Y) {
            return TRUE;
        }
    } else if (species == SPECIES_LUCARIO) {
        if (heldItem == ITEM_LUCARIONITE && form != LUCARIO_FORM_MEGA) {
            return TRUE;
        }
    }

    return FALSE;
}

void BattleSystem_CheckMegaEvolutionTrigger(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    // Check if START is held (Basic Trigger Mechanism)
    if (gSystem.heldKeys & PAD_BUTTON_START) {
        if (BattleSystem_CanMegaEvolve(battleSys, battleCtx, battler)) {
            battleCtx->shouldMegaEvolveMask |= (1 << battler);
        }
    }
}

void BattleSystem_MegaEvolve(BattleSystem *battleSys, BattleContext *battleCtx, int battler)
{
    BattleMon *mon = &battleCtx->battleMons[battler];
    int heldItem = mon->heldItem;
    int species = mon->species;
    int newForm = 0;

    if (species == SPECIES_CHARIZARD) {
        if (heldItem == ITEM_CHARIZARDITE_X) {
            newForm = CHARIZARD_FORM_MEGA_X;
        } else if (heldItem == ITEM_CHARIZARDITE_Y) {
            newForm = CHARIZARD_FORM_MEGA_Y;
        }
    } else if (species == SPECIES_LUCARIO) {
        if (heldItem == ITEM_LUCARIONITE) {
            newForm = LUCARIO_FORM_MEGA;
        }
    }

    if (newForm == 0) {
        return;
    }

    // Update Party Pokemon
    Pokemon *pMon = BattleSystem_PartyPokemon(battleSys, battler, battleCtx->selectedPartySlot[battler]);
    Pokemon_SetValue(pMon, MON_DATA_FORM, &newForm);
    Pokemon_CalcStats(pMon);

    // Update BattleMon Form and Stats
    mon->formNum = newForm;
    mon->attack = Pokemon_GetValue(pMon, MON_DATA_ATK, NULL);
    mon->defense = Pokemon_GetValue(pMon, MON_DATA_DEF, NULL);
    mon->speed = Pokemon_GetValue(pMon, MON_DATA_SPEED, NULL);
    mon->spAttack = Pokemon_GetValue(pMon, MON_DATA_SP_ATK, NULL);
    mon->spDefense = Pokemon_GetValue(pMon, MON_DATA_SP_DEF, NULL);
    mon->type1 = Pokemon_GetValue(pMon, MON_DATA_TYPE_1, NULL);
    mon->type2 = Pokemon_GetValue(pMon, MON_DATA_TYPE_2, NULL);
    mon->ability = Pokemon_GetValue(pMon, MON_DATA_ABILITY, NULL);

    // Mark as Mega Evolved
    battleCtx->megaEvolveMask |= (1 << battler);
}

void BattleSystem_RevertMegaEvolution(BattleSystem *battleSys)
{
    // Revert Player Party (Slot 0 is always Player 1)
    Party *party = BattleSystem_Party(battleSys, BATTLER_PLAYER_1);
    int count = Party_GetCurrentCount(party);

    for (int i = 0; i < count; i++) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(party, i);
        int species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
        int form = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);
        int newForm = 0;

        if (species == SPECIES_CHARIZARD) {
            if (form == CHARIZARD_FORM_MEGA_X || form == CHARIZARD_FORM_MEGA_Y) {
                Pokemon_SetValue(mon, MON_DATA_FORM, &newForm);
                Pokemon_CalcStats(mon);
            }
        } else if (species == SPECIES_LUCARIO) {
            if (form == LUCARIO_FORM_MEGA) {
                Pokemon_SetValue(mon, MON_DATA_FORM, &newForm);
                Pokemon_CalcStats(mon);
            }
        }
    }
}

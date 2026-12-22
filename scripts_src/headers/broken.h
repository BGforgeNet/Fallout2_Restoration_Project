/*
	Copyright 1998-2003 Interplay Entertainment Corp.  All rights reserved.
*/

#ifndef BROKEN_H
#define BROKEN_H

 // Defines specific for Broken Hills

/* GVAR_BH_CHAD rises through Chad's case. CHAD_SUSPICIOUS .. CHAD_CONFIRMED_BROKENHILLS: open.
   CHAD_CONFIRMED and above: closed (the quest log completes there). */
#define chad_case_state                 global_var(GVAR_BH_CHAD)
#define chad_case_known                 (chad_case_state >= CHAD_SUSPICIOUS)
#define chad_case_open                  (chad_case_known and (chad_case_state < CHAD_CONFIRMED))
#define chad_case_closed                (chad_case_state >= CHAD_CONFIRMED)
/** Chad is alive and free: in town and leading caravans. */
#define chad_at_large \
   ((global_var(GVAR_CHAD_DEAD) == 0) and (chad_case_state != CHAD_ARRESTED) and (chad_case_state != CHAD_FLED))
/** Moves Chad's case forward only; a later state is never undone. */
#define advance_chad_case(new_state) \
   if (chad_case_state < (new_state)) then set_global_var(GVAR_BH_CHAD, new_state)

 // Comments

#define CARAVAN_FALSE                           0    //default value of mvar_caravan
#define CARAVAN_HOME                            1    //value of mvar_caravan if at home
#define CARAVAN_GOING_HOME                      2    //value of mvar_caravan if going home
#define CARAVAN_DEST_REACHED                    3    //value of mvar_caravan if dest reached

#endif // BROKEN_H

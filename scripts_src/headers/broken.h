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

/** @return Whether the jail state records the player's acceptance or refusal of Jacob's offer. */
#define bh_jail_offer_answered \
   ((global_var(GVAR_BH_JAIL) == JAIL_ENLISTED) or (global_var(GVAR_BH_JAIL) == JAIL_REJECTED))

/** @return Whether exposing the conspiracy recorded a hero or double-cross outcome. */
#define bh_conspiracy_exposed \
   ((global_var(GVAR_BH_CONSPIRACY) == CONSPIRACY_BROKEN_DOUBLECROSS) or \
    (global_var(GVAR_BH_CONSPIRACY) == CONSPIRACY_BROKEN_HERO))

/** @return Whether the jail or conspiracy outcome records an arrest. */
#define bh_conspirators_arrested \
   ((global_var(GVAR_BH_JAIL) == JAIL_DOUBLECROSS) or bh_conspiracy_exposed)

/** @return Whether a started breakout is still awaiting completion or arrest. */
#define bh_jailbreak_in_progress \
   (((global_var(GVAR_JAIL_BREAK) == JB_IN_PROGRESS) or (global_var(GVAR_JAIL_BREAK) == JB_FORCE_IN_PROGRESS)) and \
    (not bh_conspirators_arrested))

/**
 * Visiting the mine advances JB_SUCCESSFUL to JB_OVER. Both phases record the escape.
 * @return Whether the breakout completed with no arrest on record.
 */
#define bh_conspirators_at_large \
   (((global_var(GVAR_JAIL_BREAK) == JB_SUCCESSFUL) or (global_var(GVAR_JAIL_BREAK) == JB_OVER)) and \
    (not bh_conspirators_arrested))

/**
 * Older saves can retain or change the recruitment state after an incidental escape.
 * @return Whether to use the incidental route for an escape with no arrest on record.
 */
#define bh_jailbreak_incidental \
   (bh_conspirators_at_large and \
    ((global_var(GVAR_BH_JAIL) == JAIL_COINCIDENTAL) or \
     (global_var(GVAR_BH_JAIL) == JAIL_QUESTIONED) or bh_jail_offer_answered))

/** @return Whether the breakout is still unresolved and there is no arrest on record. */
#define bh_jailbreak_available ((not bh_conspirators_arrested) and (not bh_conspirators_at_large))

/** @return Whether the player accepted Jacob's offer and the breakout is still available. */
#define bh_jailbreak_enlisted ((global_var(GVAR_BH_JAIL) == JAIL_ENLISTED) and bh_jailbreak_available)

/** @return Whether a force attempt was recorded before the breakout completed. */
#define bh_jailbreak_force_pending \
   ((global_var(GVAR_JAIL_BREAK) == JB_FORCE_PENDING) or (global_var(GVAR_JAIL_BREAK) == JB_FORCE_IN_PROGRESS))

/** @return Whether the guard can offer access to the cells to an enlisted player. */
#define bh_guard_can_offer_jailbreak (bh_jailbreak_enlisted and (not bh_jailbreak_force_pending))

/** @return Whether Frank and Manson should use their dialogue about an expected rescue. */
#define bh_prisoners_expect_rescue \
   (bh_jailbreak_available and \
    ((global_var(GVAR_BH_JAIL) == JAIL_ENLISTED) or (global_var(GVAR_BH_JAIL) == JAIL_FORCE) or \
     (global_var(GVAR_BH_JAIL) == JAIL_CHARISMA) or bh_jailbreak_force_pending))

/** Records a force attempt while preserving the player's answer to Jacob. */
#define bh_record_jailbreak_force_attempt \
   if (bh_jail_offer_answered and (not bh_conspirators_arrested)) then \
      if (global_var(GVAR_JAIL_BREAK) == 0) then \
         set_global_var(GVAR_JAIL_BREAK, JB_FORCE_PENDING); \
      else if (global_var(GVAR_JAIL_BREAK) == JB_IN_PROGRESS) then \
         set_global_var(GVAR_JAIL_BREAK, JB_FORCE_IN_PROGRESS)

/** Discards the pending force attempt on arrest and preserves whether the breakout had started. */
#define bh_clear_jailbreak_force_attempt \
   if (global_var(GVAR_JAIL_BREAK) == JB_FORCE_PENDING) then \
      set_global_var(GVAR_JAIL_BREAK, 0); \
   else if (global_var(GVAR_JAIL_BREAK) == JB_FORCE_IN_PROGRESS) then \
      set_global_var(GVAR_JAIL_BREAK, JB_IN_PROGRESS)

/**
 * Recognizes a forced escape in an older save when a prisoner is within six tiles of the hideout destination.
 * @param hideout_tile The prisoner's intended hideout tile at ground level.
 */
#define bh_restore_legacy_forced_escape(hideout_tile) \
   if ((global_var(GVAR_BH_JAIL) == JAIL_FORCE) and (global_var(GVAR_JAIL_BREAK) == 0) and \
       (global_var(GVAR_BH_CONSPIRACY) != CONSPIRACY_SUCCESSFUL) and (not bh_conspirators_arrested) and \
       (self_elevation == 0) and (tile_distance(self_tile, (hideout_tile)) <= 6)) then \
      set_global_var(GVAR_JAIL_BREAK, JB_OVER)

/**
 * Records the escape route and grants the breakout reward when a surviving prisoner completes it.
 * @param message The successful-breakout message ID in the prisoner's dialogue file.
 */
#define bh_complete_jailbreak(message) \
   if (bh_jail_offer_answered) then begin \
      if (bh_jailbreak_force_pending) then \
         set_global_var(GVAR_BH_JAIL, JAIL_FORCE); \
      else \
         set_global_var(GVAR_BH_JAIL, JAIL_STEALTH); \
   end \
   else if ((global_var(GVAR_BH_JAIL) == 0) or (global_var(GVAR_BH_JAIL) == JAIL_QUESTIONED)) then \
      set_global_var(GVAR_BH_JAIL, JAIL_COINCIDENTAL); \
   set_global_var(GVAR_JAIL_BREAK, JB_SUCCESSFUL); \
   display_msg(mstr(message)); \
   give_xp(EXP_JAILBREAK_SUCCESS); \
   set_global_var(GVAR_TOWN_REP_BROKEN_HILLS, global_var(GVAR_TOWN_REP_BROKEN_HILLS) + REP_TOWN_JAILBREAK_SUCCESS); \
   inc_general_rep(REP_BONUS_JAILBREAK_SUCCEEDS)

#define CARAVAN_FALSE                           0    //default value of mvar_caravan
#define CARAVAN_HOME                            1    //value of mvar_caravan if at home
#define CARAVAN_GOING_HOME                      2    //value of mvar_caravan if going home
#define CARAVAN_DEST_REACHED                    3    //value of mvar_caravan if dest reached

#endif // BROKEN_H

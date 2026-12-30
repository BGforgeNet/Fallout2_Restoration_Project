/*
	Copyright 1998-2003 Interplay Entertainment Corp.  All rights reserved.
*/

#ifndef BROKEN1_H
#define BROKEN1_H

 // Map vars for Broken Hills Map

 // Comments

//MAP_GLOBAL_VARS:

//GLOBAL                                        NUMBER

// All Map Vars need to start w/ MVAR_

#define MVAR_Town_Rep                           (0)
#define MVAR_Round_Of_Drinks                    (1)
#define MVAR_Arm_Wrestle_Success                (2)
#define MVAR_Arm_Wrestle_Fail                   (3)
#define MVAR_Just_Had_Sex                       (4)
#define MVAR_Stealing                           (5)
#define MVAR_Caravan                            (6)
#define MVAR_Boss                               (7)
#define MVAR_Hench_Count                        (8)
#define MVAR_Female_Names_Used                  (9)
#define MVAR_Male_Names_Used                    (10)
#define MVAR_Hench_Killed                       (11)
#define MVAR_Rank_Killed                        (12)
#define MVAR_checked                            (13)
#define MVAR_Lockpick_Attempt                   (15)
#define MVAR_Count_Lockpick                     (16)

#define MVAR_Know_Liz_Guns                      (17)
#define MVAR_Stealing_From_Liz                  (18)
#define MVAR_Player_Tried_Basement              (19)
#define MVAR_Phil_Told_About_Guns               (20)
#define MVAR_Jacob_Told_About_Guns              (21)
#define MVAR_Basement_Permission                (22)
#define MVAR_Liz_Dead                           (23)
/** Records Aileen's death so the arrest scene skips her. */
#define MVAR_Aileen_Dead                        (24)
/** Records Jacob's death so the arrest scene skips him. */
#define MVAR_Jacob_Dead                         (25)
/** Records Manson's death so escape and arrest scenes skip his movement. */
#define MVAR_Manson_Dead                        (26)
/** Records Franc's death so Manson can finish the escape and the arrest scene skips Franc. */
#define MVAR_Frank_Dead                         (27)
#define MVAR_Phil_Dead                          (28)
#define MVAR_Female_Mutant_Dead                 (29)
#define MVAR_Dwarf_In_Well                      (30)

#define MVAR_Chad_Draw                          (31)

/** Frank's destination at the hideout on the ground level of Broken Hills. */
#define FRANK_HIDEOUT_TILE                      (29077)
/** Manson's destination at the hideout on the ground level of Broken Hills. */
#define MANSON_HIDEOUT_TILE                     (28879)

#endif // BROKEN1_H

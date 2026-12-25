#include "battle.h"
#include "battle_bg.h"

//from battle.h -
// player left = 0 B_POSITION_PLAYER_LEFT
// opponent left = 1 B_POSITION_OPPONENT_LEFT
// player right = 2 B_POSITION_PLAYER_RIGHT
// opponent right = 3 B_POSITION_OPPONENT_RIGHT

enum SpeedListPositions {
    SPEED_POSITION_ONE,
    SPEED_POSITION_TWO,
    SPEED_POSITION_THREE,
    SPEED_POSITION_FOUR,
    SPEED_POSITION_FIVE
};

// data needed to show in the speed list window in battle
struct SpeedPosition {
    enum BattlerPosition position;
    u8 actionValue;
    
};

//LEGENDS ARCEUS NOTES:
// speed stat corresponds with a base "action time" - higher speed means less base action time
// in battle, there is a default value which is subtracted from each pokemon's live action time at the same rate, and
// when a pokemon's real-time action time becomes zero, it takes its turn, and then its action time resets to its current
// action time value
// if multiple pokemon reach 0 at the same time, priority is determined in the following order:
// 1. the pokemon that has gone the longest without a turn
// 2. the highets speed stat
// 3. player's pokemon
// if a wild pokemon is caught "unaware" when entering a wild battle, the player's action value is set to 0, and the wild
// mon's is set to 1
// if a player flees a wild battle and then re-initaites a wild battle with the same pokemon, the wild mon gets set to 0 and
// the player is set to 1
// if a pokemon is knocked out, the next pokemon will inherit the elapsed action time (ie the amount of removed action time
// since that side's last turn), so unless speed is vastly different, turn order will generally be the same
// moves that affect speed do so by adding to / subtracting from the live base action time
// strong style moves always add to the user's next action time rotation
// agile style moves that target a foe add to the target's current live action time
// agile style moves that target the user (there are no double battles in legends arceus) subtract from the user's next
// base live action time
// in most circumstances, using an item just uses a turn as per usual, but using an item that buffs a pokemon adds 3
// to the next action time rotation

//HSR NOTES
// speed determins action value (action value = 10,000 / speed), higher speed = lower action value = faster
// at the beginning of battle, each unit's action value is set to their base action value
// then, enter-battle effects take place, moving from left to right across player units
// the unit with the lowest action value begins their turn, and all other units subtract that action value from their real-time
// action value
// once the current unit acts, their action value is reset to its current base action value
// speed modification changes the BASE action value, and the remaining time until the unit's next turn is prorated 
// according to the speed change (action value old = action value new x (speed old / speed new))
// action advancement/delay works by advancing/delaying by a percentage of a unit's full turn time 
// (action value new = max (0, action value old - base action value x (action advancement % - action delay %)))
// the max 0 part basically just says if the value from the formula is below 0, make it zero
// immediately take action effects forcefully sets the current action value of the target to 0
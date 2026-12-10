# TODO

## Sound

Sound effects are done: every sound is generated in code at startup
(`bonus/audio/synth_*.c`), so there are no sound files. Playback uses
[miniaudio](https://miniaud.io) (`libs/miniaudio`, public domain / MIT-0),
and `M` mutes.

To change how a sound feels, edit its generator: lengths are in seconds,
frequencies in Hz, and the last `normalize` value sets its loudness.
Each sound is triggered from the game code:

| Sound | Where |
|---|---|
| Pistol shot / knife swing / empty click | `try_shoot` in `bonus/utils/key_weapon.c` |
| Reload | `try_reload` in `bonus/utils/key_weapon.c` |
| Enemy hit / death | `damage_enemy` in `bonus/utils/combat.c` |
| Player hurt | `hurt_player` in `bonus/utils/combat.c` |
| Enemy alert growl / attack wind-up | `enemy_chase` in `bonus/utils/enemy_ai.c` |
| Pickups | `apply_pickup` in `bonus/utils/pickups.c` |
| Doors | `door_keys` in `bonus/utils/key_events.c` |
| Secret found | `hidden_door` in `bonus/utils/door_anim.c` |
| Stage clear / death jingle | `enter_end` in `bonus/utils/end_screen.c` |

Ideas for later:

- Background music (could also be generated: a slow bass loop per stage).
- Footsteps for the player and for nearby enemies.
- A volume setting instead of only mute.

# Vehicles

## Story levels

**The ship.** Between planets the hero uses his ship. `ship_update` runs the parked ship: it shows the prompt, and lets
the player choose a planet. The departure is game mode 6: `ship_sequence_update` plays the keys of the take-off or flies the
ship along a curve with the hero aboard, and then asks for the next level.

**Transports.** `transport_flight_update` is a troop ship that flies between up to four stops of a level with the hero and
his Rangers. It has a ramp, a barrier, seats and a camera of its own. Its parts are mobys of one group.

**Rides.** `hover_ride_update` carries the hero between stops along paths, with a gunner who shoots
(`hover_vehicle_gunner_update`). `ride_camera_update` has the camera and the enemies' shots of a ride.

**Driving.** In the Ranger missions the hero drives the Turboslider and the Hovership. `vehicle_drive_update` turns the
pad into speed, roll and pitch, `vehicle_move_and_collide` moves it, and `vehicle_drift_update` lets it roll out when he
has left.

## Multiplayer

A vehicle is a guber of type 3 and one of four kinds. `vehicle_update_all` runs all of them: the seats, the colour of the
team, the damage and the motion. The console of the driver works out the motion (`vehicle_update_motion`), the others
follow what they receive (`vehicle_update_remote`). `vehicle_pad_update` is the place where a player calls for one.

| Function | Vehicle |
|---|---|
| `hover_l39_vehicle_update` (class 4222) | the Hovership. `vehicle_update` runs the same class in the story levels |
| `vehicle_type0_update` (class 4220) | the Turboslider. `hover_vehicle_update` runs it in the story levels, as class 6679 |
| `vehicle_type2_update` (class 4290) | a manned gun that turns and stays in its place. Seven levels place 15 of them **(data)** |
| `vehicle_type3_update` (class 4223) | a tank that no level places **(data)**: see [cut content](cut-content.md#vehicles) |

## Weapons and damage

Shots of vehicles are mobys: `vehicle_shot_update`, `vehicle_missile_update` and `vehicle_bullet_spawn`.
`vehicle_update_damage` takes the hits, leaves out those of the riders' own team, and breaks the vehicle at the end.

## Code

`src/levels/shared/vehicles/`; see the [index](code/vehicles.md).

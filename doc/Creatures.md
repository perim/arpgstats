# Creature generation

We read in creature definition files and output groups of
creatures that we call `tribes`. Each tribe member has a
role (one of `leader`, `damage`, `tank`, or `support`). You
may add a `boss` role member yourself for special occasions.

## Data

Creature types are defined in `monsters.csv`, one row per type. The columns
describe the creature's stats (movement, damage, resistances, health, etc.)
and its spawn behavior (weighting, group size, abyss level range). Role
definitions are in `monster_roles.csv`.

## Accessors

* `read_creatures(path)` loads the creature types from a csv file.
* `get_creature_count()` - the number of creature types.
* `get_creature_index(name)` - a type index by name, or -1 if not found.
* `get_creature_name(index)` - the type name.
* `get_creature_stats(index)` - the parsed stats of the type (see
  `creature_stats_t` in creature.h), or null if the index is invalid.
* `get_creature_tags(index)` - the global tags of the type (see misc.h).
* `get_creature_role(index, role)` - the role definition of the type, or null
  if the role is not defined.

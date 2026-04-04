# ECS Notes

Phase 1 uses a deliberately small scene/entity store instead of a full ECS dependency so the engine remains easy to reason about.

If Colossus Engine outgrows this approach, this module is the migration point for either:

- a lightweight custom sparse-set registry
- EnTT-backed storage

# Show planner

Turns the prism keyframes from the Blender scene into `show_table.h` for the
total show in `TrivisionHWTest_v23`.

1. Dump keyframes from the .blend (see `docs/diagrams/blender-v20-choreography-keys.json`).
2. `python3 plan2.py <keys.json> <plan.json> <this folder>` fits every section under
   tick count 63 (5.95 RPM) with a 1.0 s eased run-up, printing each section's stretch.
3. The table writer that made `show_table.h` from `plan.json` is in the 2026-12-04
   session; rerun it the same way if the choreography changes.

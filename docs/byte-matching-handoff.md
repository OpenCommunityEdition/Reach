# Byte-matching handoff

This note covers the 13 unfinished translation units reviewed against `1a301069`. The [queue](../queue.json) holds one blocker for each. The published baseline has 918 clusters, 30,930 matching functions and 6,225,288 verified .text bytes. No partial unit contributes to that total.

## Where to resume

Start with the register difference in `scenario_zone_resources.cpp`. It is independent of the flag-write pattern shared by several other units. The next useful experiment is a source-level explanation for the order of compiler-generated flag temporaries. Repeating the same local-variable name sweeps is unlikely to resolve it.

| Ticket | Unit | Exact functions in isolation | Remaining obstacle |
|---:|---|---:|---|
| 6 | `crc.cpp` | 0 / 5 | All five CRC functions spill operands that the target keeps in registers. |
| 158 | `convex_hulls.cpp` | 32 / 35 | Two VMX helper extents are unmeasurable. The other gap is floating-point select scheduling. |
| 268 | `devices.cpp` | 61 / 81 | Flag updates, floating-point selection and unanchored floating-point save/restore calls. |
| 271 | `scenario_pvs_builder.cpp` | 81 / 83 | Two functions have the right length and relocations. Forty stack operands differ. |
| 281 | `structure_seams.cpp` | 89 / 92 | Save/restore relocations and temporary placement. Native alignment also drops one earlier match. |
| 296 | `scenario_zone_resources.cpp` | 187 / 188 | Four register operands in the destructor at `0x83264E70`. |
| 300 | `scenario_zone_resource_set.cpp` | 195 / 198 | Two wrapped-array conversions and the indexed flag setter. |
| 308 | `scenario_audibility_builder.cpp` | 322 / 324 | The audibility builder and the stock XDK tree lookup. The target copies a returned iterator. |
| 309 | `function_definitions.cpp` | 332 / 343 | Flag stores and floating-point operand order. See the spline derivative at `0x82E946D8`. |
| 310 | `scenario.cpp` | 356 / 357 | Five stack operands in the soft-ceiling update at `0x82D1E848`. |
| 311 | `weapons.cpp` | 335 / 382 | The runtime magazine getter, flag updates and unanchored floating-point helpers. |
| 313 | `cinematics_definitions.cpp` | 469 / 470 | Five stack operands in the global script writer at `0x833A22E0`. The local listener also fails source lint. |
| 314 | `scenario_definitions.cpp` | 607 / 612 | Five flag-writing functions. The private direct-member trial restored two special members. |

Each count comes from a separate full-unit XDK 9328 probe. These drafts have not passed integration as a set. They include private header and source trials. Consult [AGENTS.md](../AGENTS.md) before any integration.

## What the last probes established

### Designer-zone cleanup

The 132-byte destructor stores the profiling result at `84(r1)`. Its two reference-count destructor calls resolve correctly. At offsets `+0x5C`, `+0x60`, `+0x68` and `+0x6C`, the target uses r10 then r9. The compiler picks r11 then r10. Changing loop syntax, the sample declaration or the location of the destructor definition did not recover the target. The comparison at `0x82E8BA8C` uses the compiler’s usual r11 sequence. Check the lifetime of the original subobjects before trying any more declaration changes.

### Flag updates

In ordinary assignments the compiler can reread the destination after the write. Binding the updated value to a const reference in the private trials produced the required store before the destination write, but the compiler assigned the clear-branch temporary before the shared result. The target has those slots in the opposite order.

| Unit | Target result offset | Target clear-branch offset | Wrong instruction words in the diagnostic function |
|---|---:|---:|---:|
| Scenario zone resource set | 84 | 88 | 5 |
| Function definitions, clamped flag | 85 | 86 | 5 |
| Scenario, soft ceilings | 150 | 152 | 5 |
| Cinematic scripts | 104 | 108 | 5 |
| Scenario definitions, 2,000-bit flags | 84 | 88 | 5 |

For the PVS builder, changing the second update also moved a temporary in the first update. All 111 named CodeView parameter and local records remained unchanged. This supports checking temporary allocation independently of named stack slots.

### Layout and source checks

- The private permutation trial put the datum at offset 4 and the permutation at 88 in the 112-byte record. This restored the 60-byte constructor and 44-byte destructor. With only that header overlay, 933 functions in 14 published consumers retained their matches. The copy and cast sites still need a C++ object-lifetime review.
- The runtime weapon magazine record occupies 26 bytes. The tag record using the same name occupies 128 bytes. The getter signature accounts for 23 unresolved relocations in 22 otherwise exact callers. Verify the two types separately before considering any shared layout change.
- The scenario memory reporter needs the third virtual slot to match the target interface. Check the canonical declaration, the virtual call and both existing consumers together.
- The cinematic error listener needs a function-local type. The frozen linter rejects the direct definition, and moving the owner into an inline header leaves no caller in the unit to emit it. Leave the unit blocked until both code generation and lint pass.

## Release conditions

Use a fresh isolated worktree from the current published main. Check existing clusters and blocker ownership before starting. Keep the compiler flags and all verifier inputs frozen. Run the 22-unit audit, source lint and full verification again on the merged result. Verify every owned function and compare prior addresses, body hashes and sizes. Credit a unit only when every function is measurable and matches exactly, with no consumer regressions.

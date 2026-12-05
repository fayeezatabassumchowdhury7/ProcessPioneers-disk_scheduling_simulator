# AI Usage Log

**Team:** Process Pioneers (Team 8)  
**Members:** Fayeeza Tabassum Chowdhury (242-115-222), Tafhima Murshed Adri (242-115-230)


Tool used: Claude (Anthropic) in the chat interface.
Rule we follow: we do not submit code we cannot explain line by line. For every entry we write
what we understood and what we changed ourselves.

| Date | Part | What the AI did | What we checked / understood | What we changed ourselves |
|---|---|---|---|---|
| [date] | Project plan | Suggested the order of work and the file structure | [e.g. why dynamic arrivals need a simulation clock] | [ ] |
| [date] | `simulator.cpp` (clock) | Wrote the simulation loop and the pending-queue logic | [trace the loop on `examples/idle_gap.txt` by hand] | [ ] |
| [date] | `fcfs.cpp` ... `clook.cpp` | Wrote one move function per algorithm, verified with the textbook example | [explain each `case` with head 53] | [ ] |
| [date] | `metrics.cpp`, `report.cpp` | Wrote the fairness metrics and the tables | [explain the definition of "skipped"] | [ ] |
| [date] | `best_report.cpp` | Wrote the report generator | [explain why the text is computed, not typed] | [ ] |
| [date] | `input.cpp`, `main.cpp`, `generator.cpp`, `csv_export.cpp` | Wrote input validation, menu, generator, CSV | [ ] | [ ] |
| [date] | `test_sim.cpp`, `tests/TEST_REPORT.md` | Wrote the tests and the hand calculations | [recompute 3 tests by hand] | [ ] |
| [date] | Documentation | Drafted proposal, design, concepts, guide | [ ] | [rewrote in our own words] |

## Mistakes the AI made and how we found them

- [e.g. an early FCFS version served requests on the way and gave less than 640; found by the textbook test]
- [add your own]

## Our own work

- [list what each member wrote, tested, debugged or designed without AI]

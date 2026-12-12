# Checkpoint 3 Demo Script (5 minutes, Week 15 lab)

**Goal (from the handout):** show that the hash index is built over the same store as the linked list, that hash lookup and list traversal agree on sampled IDs, and that one forced collision is handled.

**Speakers:** Aarish leads the hash demo. Haseeb runs the laptop and the tests. Nouman, Khizar and Ahsan each get one short slot so everyone presents their own part.

## Before the lab (day before)

- [ ] Everyone's PRs are merged and `main` is up to date.
- [ ] Fresh clone works: `git clone`, then `make test` and `make` from the project root.
- [ ] `make asan` was run on Linux or WSL with no errors.
- [ ] `data/records.csv`, `data/edges.csv` and `data/expected.txt` match the dataset everyone agreed on.
- [ ] Terminal font is large, and the repo is open in one terminal window.
- [ ] One person has a phone hotspot ready in case the lab network fails.

## Timeline

| Time | Who | What to show | What to say |
|---|---|---|---|
| 0:00 to 0:30 | Haseeb | Run `make` then `./main` | "We load 40 papers from CSV, reject bad data, and rank by citations. This is our shared linked list." |
| 0:30 to 1:00 | Nouman | Point at `src/list.cpp` and the loader output line `Loaded 40 papers` | "The list stores every paper. The loader skips duplicate IDs, so the list never holds two papers with the same ID." |
| 1:00 to 2:00 | Aarish | Show `buildIndex` in `src/hash.cpp` | "The hash table does not copy papers. Each entry stores the ID and a pointer to the list node, so both structures share one store." |
| 2:00 to 3:00 | Aarish | Run the sampled-ID check (every 5th ID: hash result vs list search) | "For each sampled ID we look it up both ways and compare the title and citations. They match on all samples." |
| 3:00 to 4:00 | Aarish | Run the forced collision test (table size 10, IDs 5, 15, 25) | "Table size is 10, so these three IDs land in the same bucket. They chain together, and all three are still found. A missing ID like 99 returns null." |
| 4:00 to 4:30 | Khizar, Ahsan | Khizar: top-5 list. Ahsan: BFS from paper 26 (when the graph is merged) | One sentence each on what the component does and how it uses the shared store. |
| 4:30 to 5:00 | Haseeb | Run `make test` and `make asan` summary | "All unit, edge-case and integration tests pass, and the sanitizer build is clean." |

## Commands to have ready

```
make
./main
make test
make asan        (Linux, WSL or Codespace)
```

Run everything from the project root, because the data paths are relative.

## Expected results to check against

- Records loaded: **40**, invalid edges: **0**.
- Top 5 citations: **80000, 70000, 55000, 52000, 45000**.
- BFS from paper 26 reaches **9 papers**: 1, 2, 3, 5, 8, 9, 10, 15, 18.

## If something goes wrong

- **Build fails on the lab machine:** show the same commands on a teammate's laptop.
- **Sanitizer unavailable:** say so honestly and show the saved output from a previous run.
- **A part is not merged yet:** say so plainly, show what exists, and do not claim it works.
- **Questions you cannot answer:** say what you know and what you would check. The report also has to say what does not work.

## Questions each person should be ready for

- **Nouman:** Why a linked list? What is the cost of find, and what would a dynamic array change?
- **Aarish:** Why chaining? What happens to lookup time if every ID hashes to one bucket? Why pointers instead of copies?
- **Khizar:** Why a heap for top-k? Cost of building it versus sorting?
- **Ahsan:** How does the `visited` array stop BFS from looping on a cycle?
- **Haseeb:** How do the edge cases and the integration test prove the pieces work together?

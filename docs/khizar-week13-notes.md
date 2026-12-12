# Component C – Week 13 Notes

**What was done this week:**
- Implemented `loadRecords(filePath, list)` in `src/loader.cpp` / `src/loader.h`.
- Populated `data/records.csv` with 40 real CS papers (id, title, year, citations).
- Populated `data/edges.csv` with 47 directed citation edges (source, target, weight 1-10, no cycles).
- Wrote `data/expected.txt` with hand-computed top-5 by citations and BFS/DFS expected results.
- In `tests/test_feature.cpp`, added 3+ Week-13 tests:
  - `testLoadRecordsAndTopK`: loads the shared list from CSV, builds heap, verifies top-5 matches expected.txt.
  - `testRunFeatureDoesNotCrash`: calls `runFeature(list)` on the full dataset.
  - `testMergeSortOnLoadedList`: sorts the pointer array from the loaded list, verifies same top-5.
- Added `void runFeature(PaperList*)` in `feature.cpp` as the main-integration entry point (calls topK(list, 5)).

**All 61 tests pass.**

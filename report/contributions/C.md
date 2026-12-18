# Contribution Statement — Khizar (Role C: Smart Feature)

I was responsible for **Component 4 (Smart Feature — Citation Ranking)** on branch `c-feature`:
- Documented the domain and ranking track selection (`citation_count` Max-Heap primary track + Merge Sort verification track) in `docs/decisions.md`.
- Implemented the hand-built pointer-based Max-Heap (`PaperHeap`, `heapCreate`, `heapFree`, `heapInsert`, `extractMax`, `heapSize`, `buildHeapFromList`, `topK`, `runFeature`) and `mergeSort` in `src/feature.h` and `src/feature.cpp` operating directly over the shared `PaperList`.
- Wrote 61 unit test assertions in `tests/test_feature.cpp` covering hand-made records, real `PaperList` integration, edge cases, `topK`, `runFeature`, and `mergeSort`.
- Authored the Component 4 complexity analysis and Max-Heap vs. Merge Sort vs. AVL trade-off discussion in `report/complexity.md`.

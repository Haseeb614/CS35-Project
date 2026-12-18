# Contribution Statement — Nouman (Role A: Storage)

I was responsible for **Component 1 (Record Storage & Loader)** on branch `a-list`:
- Defined the shared `Paper` record struct in `src/record.h` (`id`, `title[256]`, `year`, `citation_count`) used by all four components.
- Implemented the hand-built singly linked list (`PaperNode`, `PaperList`) in `src/list.h` and `src/list.cpp` (`list_create`, `list_destroy`, `list_clear`, `list_insert_front`, `list_find`, `list_remove`, `list_size`, `list_head`, `list_foreach`, and `toPointerArray`), along with API documentation in `docs/paper-list-api.md`.
- Implemented the CSV record loader (`loadRecords` in `src/loader.h` and `src/loader.cpp`) integrating Role B's `isDuplicate` check to reject duplicate IDs on load.
- Built the synthetic dataset generator (`tools/gen_data.cpp`) for sizes 100 to 10,000, wrote unit tests in `tests/test_list.cpp`, and authored the Component 1 linked list vs. dynamic array complexity and trade-off analysis in `report/complexity.md`.

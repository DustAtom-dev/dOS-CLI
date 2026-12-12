# Memory allocator limits

## Current limitations

- Every `kmalloc` uses >= 4 KiB of RAM (granularity);
- O(free frames) linear bitmap scan;
- First-fit fragmentation;
- 16 MiB identity map;
- 1 GiB `LINEAR_MAP_LIMIT` (`paging.c`), because of `VMA = phys + 0xC0000000` being wrapped past that;
- No per-process address spaces;
- `kfree` could corrupt the bitmap;
- Changes needed if the kernel becomes bigger than `KERNEL_MAP_LIMIT`.

## Improvement path

1. Word-level scanning (makes the scan O(words));
2. Make the fragmentation best-fit;
3. Add a buddy allocator (on top) (O(log n) allocations);
4. Implement a real heap (slab/size-class), no more granularity;
5. Add per-process page directories for userland;
6. Remove identity map.

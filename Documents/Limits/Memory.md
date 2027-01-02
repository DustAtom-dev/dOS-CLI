# Memory allocator limits

## Current limitations

- Every `kmalloc` uses >= 4 KiB of RAM (granularity);
- O(free frames) linear bitmap scan;
- First-fit fragmentation;
- 16 MiB identity map;
- 1 GiB `LINEAR_MAP_LIMIT` (`paging.c`), because of `VMA = phys + 0xC0000000` being wrapped past that;
- Address spaces exist (`KernelLand/Kernel/addr_space.c`), but there is no process model;
- Changes needed if the kernel image grows past the 1 GiB of physical memory `boot.S` maps at `KERNEL_VIRT_BASE`.

## Improvement path

1. Word-level scanning (makes the scan O(words));
2. Make the fragmentation best-fit;
3. Add a buddy allocator (on top) (O(log n) allocations);
4. Implement a real heap (slab/size-class), no more granularity;
5. Give userland its own page directories per process (process model missing);
6. Remove identity map.

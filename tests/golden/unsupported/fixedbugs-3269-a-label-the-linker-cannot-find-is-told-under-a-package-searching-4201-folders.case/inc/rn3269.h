/* Defect 3269, 2026-12-12: the header's own declaration gives the bound
   function a linker name, by an `__asm__` label, that nothing defines. */
long long fixedbugs_3269_twice(long long x) __asm__("fixedbugs_3269_nowhere_twice");

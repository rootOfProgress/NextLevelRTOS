/*
 * Minimal libc functions for the g070 build (linked with -nostdlib).
 *
 * gcc may emit calls to memset/memcpy even in freestanding code, e.g. for
 * compound literals or struct copies. On Cortex-M0+ (no 64 bit / multiple
 * register stores in its cost model) this happens where the M4 build gets
 * inline stores.
 *
 * Note: must not be compiled with -O2 or higher without -fno-builtin /
 * -fno-tree-loop-distribute-patterns, gcc would turn the loops into calls to
 * themselves (arch Makefile uses -O0).
 */
typedef unsigned int size_t;

void* memset(void* dest, int c, size_t n)
{
  unsigned char* d = (unsigned char*) dest;
  while (n--)
  {
    *d++ = (unsigned char) c;
  }
  return dest;
}

void* memcpy(void* dest, const void* src, size_t n)
{
  unsigned char* d = (unsigned char*) dest;
  const unsigned char* s = (const unsigned char*) src;
  while (n--)
  {
    *d++ = *s++;
  }
  return dest;
}

void* memmove(void* dest, const void* src, size_t n)
{
  unsigned char* d = (unsigned char*) dest;
  const unsigned char* s = (const unsigned char*) src;
  if (d < s)
  {
    while (n--)
    {
      *d++ = *s++;
    }
  }
  else
  {
    d += n;
    s += n;
    while (n--)
    {
      *--d = *--s;
    }
  }
  return dest;
}

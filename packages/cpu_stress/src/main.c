#define SV_YIELD_TASK __asm volatile ("movs r6, #2\n" \
                                  "svc 0\n")

#define SV_PRINT __asm volatile ("movs r6, #1\n" \
                                  "svc 0\n")

int fibbonacci(int n) {
   if(n == 0){
      return 0;
   } else if(n == 1) {
      return 1;
   } else {
      return (fibbonacci(n-1) + fibbonacci(n-2));
   }
}

int __attribute((section(".main"))) __attribute__((__noipa__))  __attribute__((optimize("O0"))) main(void)
{
    while (1)
    {
      fibbonacci(10);
      SV_YIELD_TASK;
    }
    return 0;
}

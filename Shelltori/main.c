#include <stdio.h>
#include <sys/mman.h>

int main() {
  unsigned char *shellcode;
  setbuf(stdin, NULL);
  setbuf(stdout, NULL);
  setbuf(stderr, NULL);

  shellcode = mmap(NULL, 0x1000, PROT_READ|PROT_WRITE|PROT_EXEC,
                   MAP_ANONYMOUS|MAP_PRIVATE, -1, 0);
  if (shellcode == MAP_FAILED) {
    perror("mmap");
    return 1;
  }

  unsigned char prev = 0;
  for (size_t i = 0; i < 0x1000; i++) {
    if (scanf("%02hhx%*c", shellcode + i) != 1)
      break;
    
    
    if (shellcode[i] >> 4 != prev) {
      puts("[-] Invalid chain!");
      return 1;
    }

    prev = shellcode[i] & 0xf;
  }

  // prev 
  // 0..15



  asm(".intel_syntax noprefix;"
      "mov rsp, rax;"
      "xor r15d, r15d;"
      "xor r14d, r14d;"
      "xor r13d, r13d;"
      "xor r12d, r12d;"
      "xor r11d, r11d;"
      "xor r10d, r10d;"
      "xor eax, eax;"
      "xor ebx, ebx;"
      "xor ecx, ecx;"
      "xor edx, edx;"
      "xor edi, edi;"
      "xor esi, esi;"
      "xor r8d, r8d;"
      "xor r9d, r9d;"
      "xor ebp, ebp;"
      "jmp rsp;"
      ".att_syntax;"
      :
      : "a"(shellcode));
}

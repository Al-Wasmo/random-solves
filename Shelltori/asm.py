import itertools
from typing import Iterable, Generator, List



def valid_sequences_gen(n: int,start=0) -> Generator[bytes, None, None]:
    if n <= 0:
        return
    for lows in itertools.product(range(16), repeat=n):
        seq = bytearray(n)
        prev_high = start  # H_0 == 0
        for i, L in enumerate(lows):
            seq[i] = (prev_high << 4) | L
            prev_high = L
        yield bytes(seq)
def bytes_to_hex(b: bytes) -> str:
    return b.hex()


from pwn import *

elf = context.binary = ELF("shelltori")


for j in range(0,16):
    seqs = list(valid_sequences_gen(3,start=j))
    for i in seqs:
        print(i)
        print(disasm(i))
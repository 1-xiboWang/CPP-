"""2~36 进制互转。小数用有理数运算，精度不足时在末尾标省略号。"""
from fractions import Fraction
import sys

alphabet = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"

def convert(text, source, target, places=16):
    if not (2 <= source <= 36 and 2 <= target <= 36 and places >= 0):
        raise ValueError("进制或精度超出范围")
    text = text.strip().upper()
    negative = text.startswith("-")
    if text.startswith(("-", "+")):
        text = text[1:]
    whole, _, fraction = text.partition(".")
    if not (whole or fraction):
        raise ValueError("缺少数字")
    value = 0
    for ch in whole + fraction:
        digit = alphabet.find(ch)
        if not 0 <= digit < source:
            raise ValueError("无效数字 " + ch)
        value = value * source + digit
    q = Fraction(value, source ** len(fraction))
    integer, rem = divmod(q, 1)
    result = ""
    while integer:
        integer, digit = divmod(integer, target)
        result = alphabet[digit] + result
    result = ("-" if negative and q else "") + (result or "0")
    if rem and places:
        result += "."
    for _ in range(places):
        if not rem:
            break
        digit, rem = divmod(rem * target, 1)
        result += alphabet[digit]
    return result + ("..." if rem else "")

if __name__ == "__main__":
    if len(sys.argv) == 4:
        print(convert(sys.argv[1], int(sys.argv[2]), int(sys.argv[3])))
    else:
        print("-A.8 (base 16) =", convert("-A.8", 16, 2), "(base 2)")
        print("0.1 + 0.2 == 0.3:", 0.1 + 0.2 == 0.3)
        print("1e16 + 1 - 1e16:", 1e16 + 1 - 1e16)
        print("sum([0.1] * 10) via loop:", end=" ")
        total = 0.
        for _ in range(10):
            total += 0.1
        print(total)
        print("round(2.675, 2):", round(2.675, 2))
        print("1e-300 * 1e-300:", 1e-300 * 1e-300)
        print("ibuprofen (manual):", 13*12 + 18*1.00782503223 + 2*15.99491461957)

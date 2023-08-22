import sys
import os

from PIL import Image

im = Image.open(sys.argv[1])

# pass SERPENTINE=1 in env to get the matrix to "zigzag" where rows are connected at the ends
serpentine = os.environ.get("SERPENTINE") == "1"

pixels = list(im.getdata())

if serpentine:
    w = im.width
    h = im.height
    for row in range(1, h, 2):
        pixels[row * w : (row * w) + w] = pixels[
            ((row * w) + w) - 1 : (row * w) - 1 : -1
        ]

print("#include <FastLED.h>")
print(f"CRGB bitmap[{len(pixels)}] = {'{'}")
for i, c in enumerate(pixels):
    print(f"  CRGB({c[0]}, {c[1]}, {c[2]}){',' if i < len(pixels) - 1 else ''}")
print("};")
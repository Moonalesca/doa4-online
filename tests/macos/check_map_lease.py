#!/usr/bin/env python3
"""Exact active/padding partition under 560-pixel 1x guest pitch and 3x scaling."""
from collections import Counter
S=3; W=560*S; A=512*S; H=512*S
TW,TH=80*S,16*S; P=7
active=Counter();padding=Counter()
# Canonical ownership changes at tile granularity, but tile 6 of each row
# contains both active and untouched padding lanes. A pixel-domain compact
# RT cannot pretend the entire tile is canonical or entirely host-owned.
for y in range(H):
    for x in range(W):
        tile=1472+(y//TH)*P+(x//TW)
        (active if x<A else padding)[tile]+=1
mixed=set(active)&set(padding)
assert len(mixed)==32
assert set(padding)==mixed
assert all(active[t]==32*S*TH and padding[t]==48*S*TH for t in mixed)
assert sum(active.values())==A*H
assert sum(padding.values())==(W-A)*H
# Wide and cropped buffer-texture descriptors share the same row stride:
# the smaller view sees exactly the active prefix, independently of padding.
stride=((W*4+255)//256)*256
for y in range(H):
    crop_first=y*stride
    crop_end=crop_first+A*4
    pad_first=y*stride+A*4
    pad_end=y*stride+W*4
    assert crop_end==pad_first<pad_end<=stride*(y+1)
# COW rotation after full active clear preserves padding from old lease,
# not the obsolete active pixels; snapshot remains immutable.
old=bytearray((i*137+29)&255 for i in range(W*4))
successor=bytearray(W*4)
successor[A*4:]=old[A*4:]
successor[:A*4]=bytes([0xcd])*(A*4)
assert successor[A*4:]==old[A*4:] and successor[:A*4]!=old[:A*4]
print(f"Lease geometry passed: {sum(active.values()):,} active, {sum(padding.values()):,} padding pixels, {len(mixed)} mixed-authority tiles")

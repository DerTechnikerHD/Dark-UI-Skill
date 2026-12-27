#!/usr/bin/env python3
"""Prüft, ob Schrift auf den Flächen lesbar ist (WCAG 2: 4.5 für Text, 3 für große Schrift).

Aufruf:  python3 kontrast.py                          Standardfarben
         python3 kontrast.py FFB21A 43330F 1A1203     eigener Akzent: Accent, AccentDim, OnAccent
"""
import sys

C = dict(Housing="15171B", Surface="20242A", Key="2F343C", Accent="FFB21A", AccentDim="43330F",
         OnAccent="1A1203", Go="1B6B3A", Ok="46CF78", Alert="F25546", AlertDim="5E211C",
         Text="F1F2F4", TextDim="AAB1BC", Muted="757D89")
if len(sys.argv) == 4:
    C.update(zip(("Accent", "AccentDim", "OnAccent"), (a.lstrip("#") for a in sys.argv[1:])))
elif len(sys.argv) != 1:
    sys.exit(__doc__)

PAIRS = [("Text", "Housing", 4.5), ("Text", "Surface", 4.5), ("Text", "Key", 4.5), ("Text", "Go", 4.5),
         ("Text", "AlertDim", 4.5), ("TextDim", "Housing", 4.5), ("TextDim", "Surface", 4.5), ("TextDim", "Key", 4.5),
         ("OnAccent", "Accent", 4.5), ("OnAccent", "Alert", 4.5), ("Accent", "AccentDim", 4.5),
         ("Accent", "Housing", 4.5), ("Accent", "Surface", 4.5), ("Alert", "Housing", 4.5), ("Alert", "Surface", 4.5),
         ("Ok", "Surface", 4.5), ("Muted", "Surface", 3)]


def light(h):
    rgb = [int(h[i:i + 2], 16) / 255 for i in (0, 2, 4)]
    r, g, b = [x / 12.92 if x <= .04045 else ((x + .055) / 1.055) ** 2.4 for x in rgb]
    return .2126 * r + .7152 * g + .0722 * b


bad = 0
for ink, ground, need in PAIRS:
    hi, lo = sorted((light(C[ink]), light(C[ground])), reverse=True)
    ratio = (hi + .05) / (lo + .05)
    bad += ratio < need
    print(f"{'ok  ' if ratio >= need else 'ZU SCHWACH'} {ink:9} auf {ground:9} {ratio:5.1f}  (mindestens {need})")
sys.exit(1 if bad else 0)

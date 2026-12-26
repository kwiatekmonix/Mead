#!/usr/bin/env python3
"""Draws the page backgrounds into assets/."""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "tools"))
import skin_art as A
OUT = os.path.join(HERE, "assets"); os.makedirs(OUT, exist_ok=True)
SUB = ["drum room", "kick speaker + mic", "low speaker", "mid speaker", "high speaker",
       "overheads", "room mics", "the room", "old sampler"]
pages = json.load(open(os.path.join(HERE, "ui.json")))["pages"]
for i, (page, sub) in enumerate(zip(pages, SUB)):
    c = A.Canvas(A.PAGE_W, A.PAGE_H)
    c.gradient("ff33230f", "ff140e08"); c.glow(640, 700, 520, "ff8a5a14", .45)
    used = sorted({k // 4 for k, x in enumerate(page["controls"]) if x["widget"] != "empty"})
    for row in used:
        c.panel(A.row_rect(row), radius=14, fill="66140d06", outline="30ffc870")
    c.text("MEAD", 1255, 575, 40, "ffd99a33", "Bold", anchor="rm")
    c.text(sub, 1255, 607, 24, "ffc9b48c", anchor="rm")
    c.save(os.path.join(OUT, "p%d.png" % i))

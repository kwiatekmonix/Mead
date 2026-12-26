#!/usr/bin/env python3
"""Writes src/mead_table.inc (host parameter order and defaults) and ui.json."""
import json, os
HERE = os.path.dirname(os.path.abspath(__file__))
C = "kChoice"
# engine name, screen name, min, max, default, unit, decimals   (order is the plugin's identity: append only)
T = [
 ("p_out","Level",-18,18,-1.5,"dB",1), ("p_mode","Mode",0,2,1,"",C), ("p_blend","Blend",0,100,70,"%",0),
 ("p_room","Room",0,3,3,"",C), ("p_dry","Dry",-60,6,-3,"dB",1), ("p_near","Closeness",-10,10,1,"",1),
 ("k_lev","Kick Mic",-60,6,-7,"dB",1), ("k_type","Mic Type",0,2,2,"",C), ("k_pos","Beater",0,10,7,"",1),
 ("k_sens","Gate Sens",0,10,3,"",1), ("k_time","Gate Time",30,400,90,"ms",0), ("k_tune","Kick Tune",-12,12,12,"st",0),
 ("k_drive","Kick Drive",0,10,0,"",1), ("k_room","Kick In Room",0,10,1,"",1),
]
for c, n, lev, tune, drive, pan, oh, rm in [("a","Low",-13,-3,0,3,10,10), ("b","Mid",-13,3,0.5,-3,7,3), ("c","High",-13,3,0,4.5,3,7)]:
    T += [(c+"_lev",n+" Mic",-60,6,lev,"dB",1), (c+"_tune",n+" Tune",-12,12,tune,"st",0), (c+"_drive",n+" Drive",0,10,drive,"",1),
          (c+"_pan",n+" Pan",-10,10,pan,"",1), (c+"_oh",n+" To OH",0,10,oh,"",1), (c+"_rm",n+" To Room",0,10,rm,"",1)]
    if c == "a": T.append(("x1","Low Split",80,300,160,"Hz",0))
    if c == "c": T.append(("x2","High Split",1200,6000,2500,"Hz",0))
T += [
 ("o_lev","OH Level",-60,6,-13,"dB",1), ("o_h","OH Height",1.2,3,2.7,"m",1), ("o_w","OH Spread",0,10,7,"",1), ("o_br","OH Bright",4000,18000,13000,"Hz",0),
 ("r_lev","Mics Level",-60,6,-3,"dB",1), ("r_dist","Distance",1,6,2.3,"m",1), ("r_w","Mics Spread",0,10,7,"",1), ("r_lc","Low Cut",20,400,130,"Hz",0), ("r_comp","Mics Comp",0,10,3,"",1),
 ("m_size","Room Size",50,200,130,"%",0), ("m_wall","Walls",-5,5,-3,"",1), ("m_dec","Decay",30,250,170,"%",0), ("m_tail","Reverb",0,10,3,"",1), ("m_pre","Predelay",0,80,7,"ms",0),
 ("s_rate","Sample Rate",8,44.1,24,"kHz",1), ("s_bits","Bits",8,16,12,"",1), ("s_filt","Filter",4000,20000,17000,"Hz",0),
]
rows = []
for e, n, lo, hi, d, u, dec in T:
    rows.append('    {"%s", "%s", %gf, %gf, %gf, "%s", %s, %s},' % (e, n, lo, hi, d, u, dec, e) if False else
                '    {"%s", "%s", (float)%r, (float)%r, (float)%r, "%s", %s, %s},' % (e, n, lo, hi, d, u, dec, e))
open(os.path.join(HERE, "src", "mead_table.inc"), "w").write("\n".join(rows) + "\n")

NAME = {t[0]: t[1] for t in T}
def K(e, **kw):
    if e is None: return {"widget": "empty"}
    d = {"param": NAME.get(e, e), "widget": "knob"}
    lo = next((t[2] for t in T if t[0] == e), 0)
    if lo < 0 and next(t[3] for t in T if t[0] == e) == -lo: d["polarity"] = "bipolar"
    d.update(kw); return d
S = lambda e: {"param": NAME.get(e, e), "widget": "switch"}
_ = None
def strip(c, split, solo):
    return [K(c+"_lev"), K(c+"_tune"), K(c+"_drive"), K(c+"_pan"),
            K(c+"_oh"), K(c+"_rm"), K(split) if split else K(_), K(_),
            S(solo)]
pages = [
 ("MAIN",  [S("p_mode"), K(_), S("p_room"), K(_),
            K("p_blend"), K("p_dry"), K("p_near"), K("p_out")]),
 ("KICK",  [K("k_lev"), K("k_pos"), K("k_tune"), K("k_drive"),
            K("k_sens"), K("k_time"), K("k_room"), K(_),
            S("k_type"), K(_), S("Solo Kick"), K(_)]),
 ("LOW",   strip("a", "x1", "Solo Low")),
 ("MID",   strip("b", None, "Solo Mid")),
 ("HIGH",  strip("c", "x2", "Solo High")),
 ("OH",    [K("o_lev"), K("o_h"), K("o_w"), K("o_br"), S("Solo OH")]),
 ("MICS",  [K("r_lev"), K("r_dist"), K("r_w"), K("r_lc"), K("r_comp"), K(_), K(_), K(_), S("Solo Mics")]),
 ("ROOM",  [K("m_size"), K("m_wall"), K("m_dec"), K("m_tail"), K("m_pre")]),
 ("LOFI",  [K("s_rate"), K("s_bits"), K("s_filt")]),
]
ui = {"kit": {"theme": "mpc-red"}, "qlinkGroups": "rows",
      "style": {"background": "ff1c140d", "text": "fffff6e4", "muted": "ffc9b48c", "accent": "ffd99a33"},
      "pages": [{"name": n, "controls": c, "background": "p%d.png" % i} for i, (n, c) in enumerate(pages)]}
json.dump(ui, open(os.path.join(HERE, "ui.json"), "w"), indent=1)

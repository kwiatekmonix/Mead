#!/usr/bin/env python3
"""ui.json -> skins/, using the SDK's generator with one change ui.json cannot express: the 3- and 4-way choice
buttons (Mode, Room, Mic Type) span two slots. Run after art.py and a first build; then tools/build.py again."""
import json, os, shutil, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "tools"))
import gen_ui as G

WIDE = 598
G.SEGMENTS[3] = (184, [15, 207, 399])
G.SEGMENTS[4] = (136, [15, 159, 303, 447])
G.SEGMENT_Y, G.SEGMENT_H = 40, 64


def radio_component(style, overlay_name, n):
    width, xs = G.SEGMENTS[n]
    children = [G.focus_child(style, (WIDE, G.SLOT_H)),
                G.entry("name", "Label", G.label_data("Name", style["muted"], 24.0), "15 2 560 34", "No", "Show", "Always")]
    for i, x in enumerate(xs):
        children.append(G.entry("seg %d" % i, "Button", G.button_data("seg%d_on.png" % n, "seg%d_off.png" % n, i, n),
                                "%d %d %d %d" % (x, G.SEGMENT_Y, width, G.SEGMENT_H), "No", "Show", "Always"))
    return G.component_definition(G.control_actions(overlay_name, double_click=False), children, "00000000")


_entry = G.entry


def entry(name, type_name, data, bounds, *a, **kw):
    if type_name in ("radio3", "radio4"):
        x, y, _w, h = bounds.split()
        bounds = "%s %s %d %s" % (x, y, WIDE, h)
    return _entry(name, type_name, data, bounds, *a, **kw)


def toggle_component(style, overlay_name):
    """Solo: one big latching button (independent of the other solos), labelled with the parameter name."""
    bounds = "15 18 248 72"
    children = [G.focus_child(style),
                G.entry("toggle", "Button", G.button_data("solo_on.png", "solo_off.png", 1, 1), bounds, "No", "Show", "Always"),
                G.entry("name", "Label", G.label_data("Name", style["text"], 26.0, "horizontallyCentred verticallyCentred"),
                        bounds, "No", "Show", "Always"),
                G.hit_button("toggle tap", 1, 1, bounds)]
    return G.component_definition(G.control_actions(overlay_name, double_click=False), children, "00000000")


G.radio_component, G.entry, G.toggle_component = radio_component, entry, toggle_component
skins = os.path.join(HERE, "skins")
shutil.rmtree(skins, ignore_errors=True)
shutil.copytree(os.path.join(HERE, "assets"), skins)
status = G.main(["--params", os.path.join(HERE, "build", "params.json"), "--ui", os.path.join(HERE, "ui.json"),
                 "--out", skins, "--assets-dir", os.path.join(HERE, "assets"), "--kit-cache", os.path.join(HERE, "build")])
# buttons are drawn at their real size (stretching the kit's small ones squashed the rounded corners)
import make_ui_kit as K
theme = K.make_theme("mpc-red", "ffd99a33")
for name, w, h in (("seg3", 184, 64), ("seg4", 136, 64), ("solo", 248, 72)):
    for state in ("on", "off"):
        rows, width = K.render_button(theme, state == "on", w, h, led=False)
        K.write_png(os.path.join(skins, "%s_%s.png" % (name, state)), width, rows)

# nine pages: keys 1-6, then Shift + keys for the rest
KEYS = [(i, 0) for i in range(9)]
tui_path, ql_path = os.path.join(skins, "TUI.json"), os.path.join(skins, "Q-Links.json")
pairs = lambda p: G.Obj(p)
tui = json.loads(open(tui_path).read(), object_pairs_hook=pairs)
ql = json.loads(open(ql_path).read(), object_pairs_hook=pairs)
def get(o, k): return next(v for key, v in o if key == k)
def put(o, k, v):
    for i, (key, _) in enumerate(o):
        if key == k: o[i] = (k, v)
for ti, tab in enumerate(get(get(tui, "pageData"), "tabs")):
    put(tab, "fnKeyIndex", KEYS[ti][0]); put(tab, "fnKeySubIndex", KEYS[ti][1])
tabs = get(get(tui, "pageData"), "tabs")
# MAIN: the outline of the button row also has to reach over the second wide button
rects = get(tabs[0], "qlinkBoundsData")
rects[0] = "13 35 1258 127"
open(tui_path, "w").write(G.dump_json(tui) + "\n")
for e in get(get(ql, "Screen Mode Q-Links"), "map"):
    ti = get(e, "Tab") - 1
    put(e, "Tab", KEYS[ti][0] + 1); put(e, "SubTab", KEYS[ti][1] + 1)
open(ql_path, "w").write(G.dump_json(ql) + "\n")
sys.exit(status)

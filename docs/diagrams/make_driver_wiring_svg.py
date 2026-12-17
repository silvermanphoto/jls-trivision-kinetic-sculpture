"""Draws the wiring for one Trivision driver channel: TMC2209 board, motor,
24 V supply, 5 V and ground buses, Arduino screw shield, and the Hall sensor.
Sources: TMC2209 Wiring and Power Reference.html, the hardware manual's
per-motor wiring list (Google Doc), the multimeter skill's board drawing,
ARDUINO/PRISM_MAP.md. Writes driver-wiring.svg beside this script."""
from pathlib import Path

W, H = 1500, 1370
FONT = "Futura, 'Gill Sans', Lato, sans-serif"
out = []
a = out.append

INK, MUTED = "#22231f", "#6e6f6a"

def wire(d, color, edge="#1a1a1a", dash=None):
    extra = f' stroke-dasharray="{dash}"' if dash else ""
    a(f'<path d="{d}" fill="none" stroke="{edge}" stroke-width="10" stroke-linejoin="round" stroke-linecap="round"{extra}/>')
    a(f'<path d="{d}" fill="none" stroke="{color}" stroke-width="6" stroke-linejoin="round" stroke-linecap="round"{extra}/>')

def dot(x, y, color="#1a1a1a"):
    a(f'<circle cx="{x}" cy="{y}" r="9" fill="{color}" stroke="#fff" stroke-width="2.5"/>')

def num(n, x, y):
    a(f'<circle cx="{x}" cy="{y}" r="16" fill="#cc2b26" stroke="#fff" stroke-width="3"/>')
    a(f'<text x="{x}" y="{y+6}" text-anchor="middle" font-size="17" font-weight="700" fill="#fff">{n}</text>')

def text(x, y, s, size=18, weight=400, fill=INK, anchor="start"):
    a(f'<text x="{x}" y="{y}" font-size="{size}" font-weight="{weight}" fill="{fill}" text-anchor="{anchor}">{s}</text>')

a(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}" font-family="{FONT}">')
a(f'<rect width="{W}" height="{H}" fill="#faf9f5"/>')
text(40, 52, "Trivision driver wiring — one channel, 14 connections", 30, 700)
text(40, 84, "Same on all twelve channels. Each prism’s terminal numbers are in the table at the bottom.", 18, 400, MUTED)

# ---------- buses and shield (drawn first, wires pass over them) ----------
a('<rect x="90" y="858" width="1300" height="24" rx="6" fill="#cc2b26" stroke="#8f1d1a" stroke-width="2"/>')
text(720, 850, "5 V bus · Electrocookie board, fed from the Arduino’s 5 V", 18, 600, "#a3221e")
a('<rect x="90" y="908" width="1300" height="24" rx="6" fill="#3a3b3d" stroke="#111" stroke-width="2"/>')
text(100, 958, "Ground bus · OONO B (shared by everything)", 18, 600, INK)

a('<rect x="370" y="1035" width="1020" height="80" rx="10" fill="#1d3f8a" stroke="#0f2556" stroke-width="2"/>')
text(880, 1132, "Arduino Mega screw-terminal shield (HCDC)", 18, 600, INK, "middle")
for cx, label in ((470, "DIR 18–29"), (700, "STEP 35–46"), (1275, "HALL 2–13")):
    a(f'<rect x="{cx-75}" y="1048" width="150" height="54" rx="6" fill="#2e8b57" stroke="#0e3d24" stroke-width="2"/>')
    text(cx, 1082, label, 17, 700, "#fff", "middle")

# ---------- 24 V supply ----------
a('<rect x="60" y="110" width="320" height="100" rx="8" fill="#c9cbcd" stroke="#8a8d90" stroke-width="2"/>')
for i in range(14):
    a(f'<rect x="{80+i*20}" y="122" width="10" height="34" rx="2" fill="#aeb1b4"/>')
text(78, 182, "Mean Well LRS-150-24", 18, 700)
text(78, 202, "24 V motor supply", 15, 400, "#45474a")
for x, s in ((290, "+V"), (330, "−V")):
    a(f'<rect x="{x-14}" y="194" width="30" height="22" rx="3" fill="#6f7276"/>')
    text(x, 210, s, 13, 700, "#fff", "middle")

# ---------- motor ----------
a('<rect x="1010" y="100" width="190" height="125" rx="12" fill="#2a2b2d" stroke="#0e0f10" stroke-width="2"/>')
a('<circle cx="1105" cy="150" r="30" fill="#4a4c50" stroke="#18191a" stroke-width="2"/>')
a('<circle cx="1105" cy="150" r="7" fill="#c9cbcd"/>')
text(1105, 92, "Stepper motor 17HM19-2004S", 18, 700, INK, "middle")
text(1105, 212, "turns the prism", 14, 400, "#b9bbbe", "middle")

# ---------- driver board ----------
a('<rect x="520" y="320" width="380" height="380" rx="24" fill="#1f6b4a" stroke="#123f2c" stroke-width="3"/>')
a('<rect x="528" y="330" width="364" height="86" rx="8" fill="#2f8b52" stroke="#123f2c" stroke-width="2"/>')
cells = [("+24", "#7f8079"), ("GND", "#7f8079"), ("2B", "#2f5fd0"), ("2A", "#cc2b26"), ("1A", "#1a1a1a"), ("1B", "#1e8a45")]
cell_x = []
for i, (lab, col) in enumerate(cells):
    x = 535 + i * 59
    cell_x.append(x + 27)
    a(f'<rect x="{x}" y="338" width="55" height="70" rx="5" fill="{col}"/>')
    text(x + 27, 380, lab, 21, 700, "#fff", "middle")
a('<rect x="590" y="448" width="150" height="100" rx="10" fill="#26272a" stroke="#0e0f10" stroke-width="2"/>')
text(665, 495, "TMC2209", 19, 700, "#b4b5b8", "middle")
text(665, 520, "driver chip", 15, 400, "#9a9b9e", "middle")
a('<rect x="790" y="452" width="80" height="80" rx="8" fill="#e9e6da" stroke="#a8a49a" stroke-width="2.5"/>')
a('<circle cx="830" cy="492" r="24" fill="#c9c4b6" stroke="#8d8a80" stroke-width="2.5"/>')
a('<rect x="814" y="487" width="32" height="10" rx="3" fill="#6e6b62"/>')
text(830, 552, "current dial", 14, 400, "#d9e8df", "middle")
text(710, 438, "Adafruit TMC2209 driver board", 16, 600, "#d9e8df", "middle")
a('<rect x="532" y="622" width="356" height="62" rx="7" fill="#2b2c2e" stroke="#101112" stroke-width="2"/>')
pin_x = [557 + 34 * i for i in range(10)]
for i, x in enumerate(pin_x):
    used = i < 4
    a(f'<rect x="{x-11}" y="635" width="22" height="36" rx="3" fill="{"#d8b64a" if used else "#8c7a3c"}"/>')
    text(x, 614, str(i + 1), 15, 700, "#fff", "middle")
text(912, 650, "pins 5–10", 14, 600, MUTED); text(912, 668, "left empty", 14, 400, MUTED)
for x, lab in zip(pin_x[:4], ("VDD", "GND", "DIR", "STEP")):
    a(f'<text x="{x}" y="{578}" font-size="13" font-weight="700" fill="#fff" text-anchor="middle" transform="rotate(-90 {x} 578)">{lab}</text>')

# ---------- Hall sensor: NJK-5002C, M12 threaded barrel, face up ----------
hx = 1250
text(hx, 352, "Hall sensor NJK-5002C", 18, 700, INK, "middle")
text(hx, 372, "NPN, normally open · not wired yet", 14, 400, MUTED, "middle")
a(f'<rect x="{hx-28}" y="400" width="56" height="125" rx="4" fill="#cfd2d6" stroke="#7c8086" stroke-width="2"/>')
for y in range(408, 522, 8):
    a(f'<line x1="{hx-28}" y1="{y}" x2="{hx+28}" y2="{y+3}" stroke="#8f9399" stroke-width="2"/>')
a(f'<ellipse cx="{hx}" cy="400" rx="28" ry="9" fill="#e9ebee" stroke="#7c8086" stroke-width="2"/>')
for y in (440, 468):
    a(f'<rect x="{hx-40}" y="{y}" width="80" height="18" rx="3" fill="#b9bdc2" stroke="#6f737a" stroke-width="2"/>')
a(f'<rect x="{hx-20}" y="525" width="40" height="18" rx="5" fill="#c0262b" stroke="#7d1418" stroke-width="2"/>')
a(f'<path d="M{hx-9} 543 L{hx-9} 572 L{hx+9} 572 L{hx+9} 543 Z" fill="#1a1a1a"/>')
a(f'<ellipse cx="{hx-92}" cy="410" rx="22" ry="8" fill="#d9dbde" stroke="#7c8086" stroke-width="2"/>')
text(hx - 92, 436, "magnet", 13, 600, MUTED, "middle")
text(hx - 92, 452, "(on the prism)", 12, 400, MUTED, "middle")
text(hx + 44, 402, "sensing face", 13, 400, MUTED)
# ---------- wires ----------
# 24 V in
wire(f"M290 214 V250 H{cell_x[0]} V338", "#d23a2a")
wire(f"M330 214 V230 H{cell_x[1]} V338", "#3a3b3d")
# motor coils: blue 2B, red 2A, black 1A, green 1B
for ex, ty, cx, col in ((1030, 240, cell_x[2], "#2f5fd0"), (1060, 260, cell_x[3], "#cc2b26"),
                        (1090, 280, cell_x[4], "#1a1a1a"), (1120, 300, cell_x[5], "#1e8a45")):
    wire(f"M{ex} 225 V{ty} H{cx} V338", col, "#0d0d0d" if col != "#1a1a1a" else "#666")
# header to buses and shield
wire(f"M{pin_x[0]} 671 V870", "#cc2b26"); dot(pin_x[0], 870, "#cc2b26")
wire(f"M{pin_x[1]} 671 V920", "#e8c21c"); dot(pin_x[1], 920, "#3a3b3d")
wire(f"M{pin_x[2]} 671 V990 H470 V1048", "#1e8a45")
wire(f"M{pin_x[3]} 671 V1010 H700 V1048", "#f4f4f0")
# hall
wire(f"M{hx-6} 572 L{hx-25} 600 V870", "#8a5a2b"); dot(hx - 25, 870, "#cc2b26")
wire(f"M{hx} 572 V920", "#2f5fd0"); dot(hx, 920, "#3a3b3d")
wire(f"M{hx+6} 572 L{hx+25} 600 V1048", "#1a1a1a", "#777")
wire(f"M{hx+25} 650 H1340 V690", "#1a1a1a", "#777")
wire("M1340 790 V870", "#cc2b26", "#8f1d1a")
a('<rect x="1326" y="690" width="28" height="100" rx="10" fill="#d8c39a" stroke="#6b5a3a" stroke-width="2"/>')
for y, c in ((708, "#8a5a2b"), (724, "#1a1a1a"), (740, "#e07b1f"), (770, "#c8a23a")):
    a(f'<rect x="1326" y="{y}" width="28" height="7" fill="{c}"/>')
text(1366, 734, "10 kΩ", 16, 700)
text(1366, 754, "resistor", 14, 400, MUTED)
dot(hx + 25, 650, "#1a1a1a"); dot(1340, 870, "#cc2b26")

# ---------- numbers ----------
for n, x, y in ((1, 420, 250), (2, 500, 230), (3, 900, 240), (4, 950, 260), (5, 1000, 280), (6, 1050, 300),
                (7, pin_x[0], 735), (8, pin_x[1], 795), (9, pin_x[2], 735), (10, pin_x[3], 795),
                (11, hx - 25, 730), (12, hx, 790), (13, hx + 25, 730), (14, 1395, 690)):
    num(n, x, y)

# ---------- legend ----------
rows = [
    ("#d23a2a", "24 V supply +V", "driver screw terminal +24"),
    ("#3a3b3d", "24 V supply −V", "driver screw terminal GND"),
    ("#2f5fd0", "motor BLUE", "terminal 2B (pairs with red)"),
    ("#cc2b26", "motor RED", "terminal 2A (pairs with blue)"),
    ("#1a1a1a", "motor BLACK", "terminal 1A (pairs with green)"),
    ("#1e8a45", "motor GREEN", "terminal 1B (pairs with black)"),
    ("#cc2b26", "header pin 1 VDD, red", "5 V bus"),
    ("#e8c21c", "header pin 2 GND, yellow", "ground bus"),
    ("#1e8a45", "header pin 3 DIR, green", "shield terminal 18–29"),
    ("#f4f4f0", "header pin 4 STEP, white", "shield terminal 35–46"),
    ("#8a5a2b", "Hall VCC, brown", "5 V bus"),
    ("#2f5fd0", "Hall GND, blue", "ground bus"),
    ("#1a1a1a", "Hall OUT (signal), black", "shield terminal 2–13"),
    ("#d8c39a", "10 kΩ pull-up resistor", "Hall black signal ↔ 5 V bus"),
]
text(40, 300, "Wire · goes to", 18, 700)
for i, (col, frm, to) in enumerate(rows):
    y = 330 + i * 36
    num(i + 1, 58, y)
    a(f'<rect x="84" y="{y-8}" width="34" height="16" rx="4" fill="{col}" stroke="#555" stroke-width="1.5"/>')
    text(128, y - 2, frm, 15, 700)
    text(128, y + 15, "→ " + to, 14, 400, MUTED)

# ---------- legend for dots ----------
a('<circle cx="770" cy="764" r="9" fill="#3a3b3d" stroke="#fff" stroke-width="2.5"/>')
text(786, 770, "dot = joined to the bus", 15, 400, MUTED)
text(762, 796, "no dot = the wire passes over", 15, 400, MUTED)

# ---------- per-prism table ----------
prism_to_ch = [1, 2, 3, 4, 6, 5, 8, 7, 9, 10, 11, 12]
ty = 1180
text(40, ty - 14, "Shield terminal for each prism (prisms counted from the left; driver order is locked)", 18, 700)
labels = ["Prism", "Driver channel", "DIR terminal", "STEP terminal", "HALL terminal"]
col0, cw, rh = 40, 92, 28
for r, lab in enumerate(labels):
    y = ty + r * rh
    fill = "#efece3" if r % 2 == 0 else "#faf9f5"
    a(f'<rect x="{col0}" y="{y}" width="{220 + 12*cw}" height="{rh}" fill="{fill}"/>')
    text(col0 + 10, y + 20, lab, 15, 700)
    for p in range(12):
        ch = prism_to_ch[p]
        val = [p + 1, ch, 17 + ch, 34 + ch, 1 + ch][r]
        emph = r > 0 and ch != p + 1
        text(col0 + 220 + p * cw + cw / 2, y + 20, str(val), 15, 700 if r == 0 or emph else 400,
             "#c05c30" if emph else INK, "middle")
text(40, ty + 5 * rh + 24, "Orange: prisms 5–6 and 7–8 sit on swapped driver channels. Hall terminals follow the manual’s motor-number list (Motor n → terminal n+1).", 14, 400, MUTED)

a("</svg>")
Path(__file__).with_name("driver-wiring.svg").write_text("\n".join(out))
print("ok")

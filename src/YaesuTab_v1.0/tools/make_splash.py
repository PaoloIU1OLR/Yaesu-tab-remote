# Schermata d'avvio di YaesuTab nello stile di CW Sense:
# ricetrasmettitore disegnato a linee luminose, Morse "DE IU1OLR" che entra da
# sinistra, onde WiFi verso un telefono con la pagina web, titolo YAESU TAB.
# Uscita: splash_yaesutab.png/.jpg e ../splash_image.h (JPEG per drawJpg).
import math, random, os
import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont, ImageChops
random.seed(7)
HERE = os.path.dirname(os.path.abspath(__file__))
W, H = 1280, 720; S = 2; w, h = W * S, H * S
# sfondo blu-nero con alone centrale e griglia tenue (come CW Sense)
yy, xx = np.mgrid[0:H, 0:W]
d = np.sqrt(((xx - 640) / 700) ** 2 + ((yy - 300) / 430) ** 2)
base = np.array([16, 20, 24], float); glowc = np.array([10, 48, 58], float)
t = np.clip(1 - d, 0, 1) ** 2
bg = base[None, None, :] * (1 - t[..., None]) + glowc[None, None, :] * t[..., None]
img = Image.fromarray(bg.astype(np.uint8)).resize((w, h))
dr = ImageDraw.Draw(img)
for x in range(0, w, 80): dr.line([(x, 0), (x, h)], fill=(20, 30, 36), width=1)
for y in range(0, h, 80): dr.line([(0, y), (w, y)], fill=(20, 30, 36), width=1)

lay = Image.new("RGB", (w, h), (0, 0, 0)); ld = ImageDraw.Draw(lay)
TEAL = (60, 235, 205); TEAL2 = (63, 182, 255); YEL = (255, 209, 102)
def col(x):
    f = min(1, max(0, (x - 300) / 700))
    return tuple(int(TEAL[i] * (1 - f) + TEAL2[i] * f) for i in range(3))
def dim(c, k): return tuple(int(v * k) for v in c)
def P(*v): return [a * S for a in v]
FM = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf"
FMB = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf"

# --- ricetrasmettitore (vista frontale)
RX0, RY0, RX1, RY1 = 330, 140, 890, 400
ld.rounded_rectangle(P(RX0, RY0, RX1, RY1), radius=26 * S, outline=TEAL, width=4 * S)
ld.rounded_rectangle(P(RX0 + 14, RY0 + 14, RX1 - 14, RY1 - 14), radius=18 * S, outline=dim(TEAL, 0.35), width=2 * S)
# piedini
for fx in (RX0 + 40, RX1 - 90): ld.rounded_rectangle(P(fx, RY1 + 2, fx + 50, RY1 + 14), radius=4 * S, outline=dim(TEAL, 0.6), width=2 * S)
# display
DX0, DY0, DX1, DY1 = RX0 + 36, RY0 + 36, RX0 + 336, RY0 + 156
ld.rounded_rectangle(P(DX0, DY0, DX1, DY1), radius=10 * S, outline=TEAL2, width=3 * S)
fd = ImageFont.truetype(FMB, 44 * S)
ld.text(P(DX0 + 18, DY0 + 16), "14.074.000", font=fd, fill=YEL)
fs = ImageFont.truetype(FM, 16 * S)
ld.text(P(DX0 + 18, DY0 + 82), "VFO-A  USB", font=fs, fill=dim(TEAL2, 0.9))
# S-meter a barre
for i in range(14):
    hgt = 8 + i * 1.6
    c = TEAL if i < 9 else (255, 110, 110)
    on = i < 11
    ld.rectangle(P(DX0 + 166 + i * 8, DY0 + 102 - hgt, DX0 + 170 + i * 8, DY0 + 102), fill=dim(c, 1 if on else 0.25))
# tasti sotto il display
for i in range(5):
    bx = DX0 + i * 54
    ld.rounded_rectangle(P(bx, DY1 + 26, bx + 44, DY1 + 48), radius=6 * S, outline=dim(col(bx), 0.8), width=2 * S)
for i in range(4):
    bx = DX0 + i * 54
    ld.rounded_rectangle(P(bx, DY1 + 62, bx + 44, DY1 + 80), radius=6 * S, outline=dim(col(bx), 0.5), width=2 * S)
# manopola VFO grande con punti tipo rete
KX, KY, KR = RX1 - 118, RY0 + 124, 80
ld.ellipse(P(KX - KR, KY - KR, KX + KR, KY + KR), outline=TEAL2, width=4 * S)
ld.ellipse(P(KX - KR + 16, KY - KR + 16, KX + KR - 16, KY + KR - 16), outline=dim(TEAL2, 0.5), width=2 * S)
for i in range(48):
    a = 2 * math.pi * i / 48; r0 = KR + 8; r1 = KR + (16 if i % 4 == 0 else 12)
    ld.line(P(KX + r0 * math.cos(a), KY + r0 * math.sin(a), KX + r1 * math.cos(a), KY + r1 * math.sin(a)), fill=dim(TEAL2, 0.7), width=2 * S)
nodes = []
while len(nodes) < 16:
    a = random.uniform(0, 2 * math.pi); r = math.sqrt(random.uniform(0, 1)) * (KR - 26)
    x, y = KX + r * math.cos(a), KY + r * math.sin(a)
    if all((x - p) ** 2 + (y - q) ** 2 > 18 ** 2 for p, q in nodes): nodes.append((x, y))
for x, y in nodes:
    for j in sorted(range(len(nodes)), key=lambda j: (nodes[j][0] - x) ** 2 + (nodes[j][1] - y) ** 2)[1:3]:
        ld.line(P(x, y, *nodes[j]), fill=dim(TEAL2, 0.55), width=2 * S)
for x, y in nodes:
    rr = random.choice([3, 3, 4])
    ld.ellipse(P(x - rr, y - rr, x + rr, y + rr), fill=(220, 255, 250))
ld.ellipse(P(KX + 34, KY - 46, KX + 46, KY - 34), fill=YEL)          # fossetta della manopola
# manopole piccole
for kx, ky in ((RX0 + 316, RY1 - 54), (RX0 + 372, RY1 - 54)):
    ld.ellipse(P(kx - 20, ky - 20, kx + 20, ky + 20), outline=dim(TEAL, 0.9), width=3 * S)
    ld.line(P(kx, ky, kx + 11, ky - 11), fill=TEAL, width=3 * S)

# --- Morse "DE IU1OLR" che entra da sinistra nel connettore della radio
morse = "-.. .  .. ..- .---- --- .-.. .-."
x = 40; yM = RY0 + 200
for ch in morse:
    if ch == ' ': x += 12; continue
    fade = min(1, (x - 30) / 260)
    c = dim(TEAL, 0.35 + 0.65 * fade)
    if ch == '.': ld.ellipse(P(x, yM - 5, x + 10, yM + 5), fill=c); x += 18
    else: ld.rounded_rectangle(P(x, yM - 5, x + 26, yM + 5), radius=5 * S, fill=c); x += 34
    if x > RX0 - 40: break
ld.line(P(x, yM, RX0 - 6, yM), fill=(40, 140, 130), width=2 * S)
ld.ellipse(P(RX0 - 12, yM - 6, RX0, yM + 6), fill=TEAL)

# --- onde WiFi verso il telefono con la pagina web
WX, WY = RX1 + 10, RY0 + 120
for k in range(3):
    r = 30 + k * 26
    ld.arc(P(WX - r, WY - r, WX + r, WY + r), start=-40, end=40, fill=dim(TEAL2, 1 - k * 0.22), width=4 * S)
PX0, PY0, PX1, PY1 = 1010, 120, 1130, 340
ld.rounded_rectangle(P(PX0, PY0, PX1, PY1), radius=18 * S, outline=TEAL2, width=4 * S)
ld.rounded_rectangle(P(PX0 + 40, PY0 + 10, PX1 - 40, PY0 + 16), radius=3 * S, fill=dim(TEAL2, 0.6))
ft = ImageFont.truetype(FMB, 17 * S)
ld.text(P(PX0 + 14, PY0 + 30), "14.074", font=ft, fill=YEL)
for r in range(4):
    for c in range(3):
        bx = PX0 + 12 + c * 33; by = PY0 + 64 + r * 30
        ld.rounded_rectangle(P(bx, by, bx + 27, by + 22), radius=4 * S, outline=dim(TEAL2, 0.75 if (r + c) % 3 else 1), width=2 * S)
ld.rounded_rectangle(P(PX0 + 12, PY0 + 186, PX1 - 12, PY0 + 196), radius=4 * S, fill=dim(TEAL, 0.7))
# DE IU1OLR come in CW Sense
fm = ImageFont.truetype(FM, 26 * S)
ld.text(P(PX0 - 30, PY1 + 22), "DE", font=fm, fill=(111, 200, 255))
ld.text(P(PX0 - 30 + fm.getlength("DE ") / S, PY1 + 22), "IU1OLR", font=fm, fill=YEL)

# bagliore
glow = lay.filter(ImageFilter.GaussianBlur(14 * S))
glow2 = lay.filter(ImageFilter.GaussianBlur(4 * S))
out = ImageChops.add(img, glow.point(lambda v: min(255, int(v * 1.6))))
out = ImageChops.add(out, glow2)
out = ImageChops.add(out, lay)

# --- titolo YAESU TAB
F = ImageFont.truetype("/usr/share/fonts/truetype/google-fonts/Poppins-Bold.ttf", 118 * S)
t1, t2 = "YAESU ", "TAB"
w1 = F.getlength(t1); w2 = F.getlength(t2)
x0 = (w - (w1 + w2)) / 2; y0 = 470 * S
sh = Image.new("L", (w, h), 0); ImageDraw.Draw(sh).text((x0, y0), t1 + t2, font=F, fill=200)
out.paste(Image.new("RGB", (w, h), (0, 0, 0)), (0, 0), sh.filter(ImageFilter.GaussianBlur(10 * S)))
ImageDraw.Draw(out).text((x0, y0), t1, font=F, fill=(240, 244, 246))
tm = Image.new("L", (w, h), 0); ImageDraw.Draw(tm).text((x0 + w1, y0), t2, font=F, fill=255)
gd = np.zeros((h, w, 3), np.uint8); xs = np.linspace(0, 1, w)[None, :]
for i in range(3): gd[..., i] = (TEAL[i] * (1 - xs) + TEAL2[i] * xs).astype(np.uint8)
grad = Image.fromarray(gd)
tg = Image.new("RGB", (w, h), (0, 0, 0)); tg.paste(grad, (0, 0), tm)
out = ImageChops.add(out, tg.filter(ImageFilter.GaussianBlur(8 * S)).point(lambda v: int(v * 0.6)))
out.paste(grad, (0, 0), tm)
out = out.resize((W, H), Image.LANCZOS)
out.save(os.path.join(HERE, "splash_yaesutab.png"))
jp = os.path.join(HERE, "splash_yaesutab.jpg")
out.save(jp, quality=88, optimize=False, progressive=False)
data = open(jp, "rb").read()
with open(os.path.join(HERE, "..", "splash_image.h"), "w") as f:
    f.write("// GENERATO da tools/make_splash.py: immagine d'avvio 1280x720 (JPEG)\n#pragma once\n")
    f.write("static const uint8_t kSplashJpg[] PROGMEM = {\n")
    for i in range(0, len(data), 24):
        f.write("  " + ",".join("0x%02X" % b for b in data[i:i + 24]) + ",\n")
    f.write("};\nstatic const uint32_t kSplashJpgLen = %d;\n" % len(data))
print("jpg", len(data))

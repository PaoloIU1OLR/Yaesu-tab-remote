// ============================================================================
//  ui.h  -  YaesuTab  -  IU1OLR
//  Schermo touch del Tab5 (1280 x 720, orizzontale o verticale):
//   - schermata di avvio nello stile di nanoTab
//   - pannello radio: frequenza grande (tocca = tastierino, trascina = sintonia),
//     S-meter / PO-SWR, passo, bande e modi del modello collegato, comandi
//     rapidi (potenza, ATT, IPO/AMP, AGC, NB, DNR, Narrow, A/B, Lock)
//     e le 6 memorie rapide (le stesse della pagina web)
//   - menu: WIFI (codici QR), IMPOSTAZIONI (rete, lingua, CAT, rotazione), INFO
//  Il touch e il giroscopio sono letti da un task separato e messi in coda.
//  Lo schermo non manda MAI la radio in trasmissione.
// ============================================================================
#pragma once
#include "freertos/queue.h"
#include "splash_image.h"

static M5Canvas cv(&M5.Display);           // tela dell'intero schermo (PSRAM)

// ---------------------------------------------------------------- colori
#define C_BG     0x0000
#define C_BAR    0x10A2
#define C_PANEL  0x0861
#define C_TXT    0xDEFB
#define C_DIM    0x8C71
#define C_YEL    0xFEA0
#define C_CYAN   0x06DF
#define C_OK     0x07E0
#define C_BAD    0xF800
#define C_TXRED  0xE8E4
#define C_BTN    0x2124
#define C_BTNON  0x03EF
#define C_BTNOK  0x0420
#define C_BTNHIT 0x6D7F
#define C_MENU   0x0841
#define C_LABEL  0x0000                    // "tasto" senza sfondo (solo etichetta)

// ---------------------------------------------------------------- impostazioni rete
#define AP_SSID_DEF "YaesuTab"
#define AP_PASS_DEF "yaesutab73"
static String apSsid = AP_SSID_DEF, apPass = AP_PASS_DEF;   // rete creata dal Tab5 (salvate)
static String setSsid, setPass;                             // valori in modifica

static void loadUiPrefs(Preferences &p);

// ---------------------------------------------------------------- id dei tasti
enum {
  B_MENU = 100, B_CLOSE, B_FREQ,
  B_PAGE = 260,                // + 0 RADIO, 1 LIVELLI, 2 MENU RADIO
  B_TAB = 200,
  B_BAND = 300,                // + indice nella tabella bande
  B_MODE = 340,                // + indice nella tabella modi
  B_MEM  = 380,                // + 0..5
  B_TDN2 = 400, B_TDN, B_STEP, B_TUP, B_TUP2, B_KPAD,
  B_PWRM = 420, B_PWRP, B_ATT, B_AMP, B_AGC, B_NB, B_NR, B_NA, B_SV, B_AB, B_LK,
  B_SETSSID = 450, B_SETPASS, B_SETDEF, B_SETSAVE, B_LANG, B_AUTOROT, B_ROT90, B_BAUDM, B_BAUDP, B_INTF,
  B_KEY = 800, B_KDOT = 810, B_KBS, B_KOK, B_KESC,
  B_TX = 1000,                 // tastiera a schermo: B_TX + carattere ASCII
  B_TXSHIFT = 1200, B_TXBS, B_TXOK, B_TXESC, B_TXSPACE
};
#define N_TABS 3

// ---------------------------------------------------------------- tabelle per modello
struct BandDef { const char *lab; uint8_t code; };
static const BandDef BANDS_HF[] = {{"160",0},{"80",1},{"40",3},{"30",4},{"20",5},{"17",6},{"15",7},{"12",8},{"10",9},{"6",10},{"GEN",11},{"MW",12}};
static const BandDef BANDS_991[] = {{"160",0},{"80",1},{"40",3},{"30",4},{"20",5},{"17",6},{"15",7},{"12",8},{"10",9},{"6",10},{"GEN",11},{"MW",12},{"AIR",14},{"2m",15},{"70cm",16}};
struct ModeDef { const char *lab; char code; };
static const ModeDef MODES_ALL[] = {{"LSB",'1'},{"USB",'2'},{"CW-U",'3'},{"CW-L",'7'},{"AM",'5'},{"AM-N",'D'},{"FM",'4'},{"FM-N",'B'},
  {"DATA-U",'C'},{"DATA-L",'8'},{"RTTY-L",'6'},{"RTTY-U",'9'},{"DATA-FM",'A'},{"C4FM",'E'},{"PSK",'E'},{"DATA-FM-N",'F'}};
static const char *ATT2[] = {"OFF", "ON"}, *ATT4[] = {"OFF", "6 dB", "12 dB", "18 dB"};
static const char *AMP2[] = {"IPO", "AMP"}, *AMP3[] = {"IPO", "AMP1", "AMP2"};
static const char *AGCN[] = {"OFF", "FAST", "MID", "SLOW", "AUTO"};

static bool mdlIs(const char *k) { return model && !strcmp(model->key, k); }
static bool mdlNew() { return model && (mdlIs("dx10") || mdlIs("dx101") || mdlIs("710")); }
static const BandDef *bandTab(int &n) {
  if (mdlIs("991")) { n = sizeof(BANDS_991) / sizeof(BandDef); return BANDS_991; }
  n = sizeof(BANDS_HF) / sizeof(BandDef); return BANDS_HF;
}
// modi del modello: 13 di base, + C4FM (991) oppure + PSK, DATA-FM-N (serie nuova)
static int modeIdx[16], nModes = 0;
static void buildModes() {
  nModes = 0;
  for (int i = 0; i < 13; i++) modeIdx[nModes++] = i;
  if (mdlIs("991")) modeIdx[nModes++] = 13;
  else if (mdlNew()) { modeIdx[nModes++] = 14; modeIdx[nModes++] = 15; }
}
static int attN()  { return mdlNew() ? 4 : 2; }
static int ampN()  { return (mdlIs("891") || !model) ? 2 : 3; }
static const char *attName(int v) { const char **t = mdlNew() ? ATT4 : ATT2; return (v >= 0 && v < attN()) ? t[v] : "-"; }
static const char *ampName(int v) { const char **t = ampN() == 3 ? AMP3 : AMP2; return (v >= 0 && v < ampN()) ? t[v] : "-"; }

// ---------------------------------------------------------------- memorie rapide (dalle prefs, JSON della pagina web)
struct Preset { String n; uint32_t f = 0; char m = '2'; int p = 0; };
static Preset presets[6];
static String jStr(const String &o, const char *k) {
  String key = String("\"") + k + "\":";
  int i = o.indexOf(key); if (i < 0) return "";
  i += key.length();
  while (i < (int)o.length() && o[i] == ' ') i++;
  if (i >= (int)o.length()) return "";
  if (o[i] == '"') {
    String r; i++;
    while (i < (int)o.length() && o[i] != '"') { if (o[i] == '\\' && i + 1 < (int)o.length()) i++; r += o[i++]; }
    return r;
  }
  int j = i; while (j < (int)o.length() && (isdigit((unsigned char)o[j]) || o[j] == '.' || o[j] == '-')) j++;
  return o.substring(i, j);
}
static void presetsParse(const String &js) {
  for (int k = 0; k < 6; k++) presets[k] = Preset();
  int pos = js.indexOf('['), k = 0;
  while (pos >= 0 && k < 6) {
    int a = js.indexOf('{', pos); if (a < 0) break;
    int b = js.indexOf('}', a);   if (b < 0) break;
    String o = js.substring(a, b + 1);
    presets[k].f = strtoul(jStr(o, "f").c_str(), nullptr, 10);
    if (presets[k].f) {
      presets[k].n = jStr(o, "n");
      String m = jStr(o, "m"); presets[k].m = m.length() ? m[0] : '2';
      presets[k].p = jStr(o, "p").toInt();
    }
    k++; pos = b + 1;
  }
}

// ---------------------------------------------------------------- stato UI
enum { RG_TOP = 1, RG_MAIN = 2, RG_ALL = 3 };
static uint8_t uiDirtyMask = RG_ALL;
static bool    uiDirty = true;
static int SCR_W = 1280, SCR_H = 720;
static bool uiPortrait = false;
static const int TOP_H = 56;
static int  uiMenu = -1;                   // impostazioni aperte: -1 no, 0 WIFI, 1 IMPOSTAZIONI, 2 INFO
static int  uiPage = 0;                    // 0 RADIO, 1 LIVELLI, 2 MENU RADIO
static bool kpOpen = false;                // tastierino frequenza
static String kpBuf;
static int  txTarget = 0;                  // tastiera a schermo: 1 nome rete, 2 password
static String txBuf;
static bool txShift = false;
static String uiNote = "";
static String uiNet = "", uiUrl = "", uiWifiQR = "";
static int  uiRot = 3;
static bool uiAutoRot = true;
static const uint32_t STEPS[] = {10, 100, 500, 1000, 5000, 10000};
static int  stepIdx = 1;
static String uiSig;                       // "firma" dello stato mostrato: se cambia si ridisegna
static uint32_t uiLastStatus = 0;

static void (*uiOnNetSave)()  = nullptr;   // salva nome/password e riavvia (file principale)
static void (*uiOnCfgSave)()  = nullptr;   // salva lingua, CAT, rotazione, passo (file principale)

// ---------------------------------------------------------------- comandi verso la radio
static void uiCmd(const String &set, const char *reads) {
  if (!uClaimed) { uiNote = TR("Radio non collegata", "Radio not connected"); return; }
  if (set.length()) catSet(set);
  String r = reads; int from = 0;
  while (from < (int)r.length()) {
    int c = r.indexOf(',', from); if (c < 0) c = r.length();
    catRead(r.substring(from, c), true);
    from = c + 1;
  }
}
static String pad(long v, int n) { char b[16]; snprintf(b, sizeof(b), "%0*ld", n, v); return String(b); }

// sintonia: la frequenza mostrata cambia subito, il comando FA parte al massimo ogni 80 ms
static uint32_t tuneHz = 0, tuneSentAt = 0;
static bool tunePending = false;
static uint32_t tuneHold = 0;              // per 600 ms dopo la sintonia si mostra tuneHz
static uint32_t fMax() { return mdlIs("991") ? 470000000UL : (mdlIs("891") || !model) ? 56000000UL : 75000000UL; }
static void tuneTo(int64_t hz) {
  if (hz < 30000) hz = 30000;
  if (hz > (int64_t)fMax()) hz = fMax();
  tuneHz = (uint32_t)hz; tunePending = true; tuneHold = millis(); uiDirtyMask |= RG_MAIN;
}
static void tuneSteps(int n) {
  uint32_t s = STEPS[stepIdx];
  uint32_t base = (millis() - tuneHold < 600 && tuneHz) ? tuneHz : rs.fa;
  if (!base) return;
  int64_t b = ((int64_t)base + s / 2) / s * s;
  tuneTo(b + (int64_t)n * s);
}
static void tuneTick() {
  if (tunePending && millis() - tuneSentAt > 80 && uClaimed) {
    tunePending = false; tuneSentAt = millis();
    catSet("FA" + pad(tuneHz, 9) + ";");
    rs.fa = tuneHz;
  }
}
static uint32_t shownFa() { return (millis() - tuneHold < 600 && tuneHz) ? tuneHz : rs.fa; }

// ---------------------------------------------------------------- utilita' di disegno
static void pushBand(int y0, int h) {
  if (y0 < 0) { h += y0; y0 = 0; }
  if (y0 + h > SCR_H) h = SCR_H - y0;
  if (h <= 0) return;
  uint16_t *buf = (uint16_t *)cv.getBuffer();
  if (!buf) { cv.pushSprite(0, 0); return; }
  M5.Display.pushImage(0, y0, SCR_W, h, (const lgfx::swap565_t *)(buf + (size_t)y0 * SCR_W));
}
struct UBtn { int16_t x, y, w, h; int id; uint8_t rg; uint16_t col; const lgfx::IFont *font; String label; };
static UBtn ubtn[120];
static int  nub = 0;
static uint8_t curRg = RG_MAIN;
static void btnClear(uint8_t rg) {
  int j = 0;
  for (int i = 0; i < nub; i++) if (ubtn[i].rg != rg) { if (j != i) ubtn[j] = ubtn[i]; j++; }
  nub = j;
}
static void btnPaint(int x, int y, int w, int h, uint16_t col, const String &t, const lgfx::IFont *font) {
  if (col != C_LABEL) cv.fillRoundRect(x + 3, y + 3, w - 6, h - 6, 10, col);
  cv.setFont(font); cv.setTextSize(1);
  cv.setTextColor(C_TXT);
  cv.setTextDatum(middle_center);
  int nl = t.indexOf('\n');
  if (nl < 0) cv.drawString(t, x + w / 2, y + h / 2);
  else {                                   // due righe: la seconda piu' piccola
    cv.drawString(t.substring(0, nl), x + w / 2, y + h / 2 - 12);
    cv.setFont(&fonts::FreeSans9pt7b); cv.setTextColor(C_YEL);
    cv.drawString(t.substring(nl + 1), x + w / 2, y + h / 2 + 14);
  }
}
static void btn(int x, int y, int w, int h, int id, const String &t, uint16_t col = C_BTN,
                const lgfx::IFont *font = &fonts::FreeSansBold12pt7b) {
  btnPaint(x, y, w, h, col, t, font);
  if (id && nub < 120) ubtn[nub++] = {(int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h, id, curRg, col, font, t};
}
static int btnHitIdx(int px, int py) {
  for (int i = nub - 1; i >= 0; i--)
    if (px >= ubtn[i].x && px < ubtn[i].x + ubtn[i].w && py >= ubtn[i].y && py < ubtn[i].y + ubtn[i].h) return i;
  return -1;
}
static void btnFlash(int i) {
  const UBtn &b = ubtn[i];
  btnPaint(b.x, b.y, b.w, b.h, C_BTNHIT, b.label, b.font);
  pushBand(b.y, b.h);
}
static void label(int x, int y, const String &t, uint16_t col = C_DIM, const lgfx::IFont *f = &fonts::FreeSansBold9pt7b) {
  cv.setFont(f); cv.setTextSize(1); cv.setTextColor(col); cv.setTextDatum(top_left);
  cv.drawString(t, x, y);
}
static String fmtFreqDots(uint32_t hz) {
  char b[20];
  if (hz >= 1000000) snprintf(b, sizeof(b), "%lu.%03lu.%03lu", (unsigned long)(hz / 1000000), (unsigned long)((hz / 1000) % 1000), (unsigned long)(hz % 1000));
  else snprintf(b, sizeof(b), "%lu.%03lu", (unsigned long)(hz / 1000), (unsigned long)(hz % 1000));
  return String(b);
}

// ---------------------------------------------------------------- schermata di avvio (stile nanoTab)
static uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) { return cv.color565(r, g, b); }
static int splW, splH, splY;               // splY: dove iniziano le scritte sotto l'immagine
// immagine d'avvio nello stile di CW Sense (tools/make_splash.py -> splash_image.h):
// radio a linee luminose, Morse "DE IU1OLR" in ingresso, WiFi verso il telefono.
static void splashBase() {
  int W = cv.width(), H = cv.height();
  splW = W; splH = H;
  cv.fillScreen(rgb(16, 20, 24));
  if (W > H) { cv.drawJpg(kSplashJpg, kSplashJpgLen, 0, 0); splY = H - 74; }
  else {                                   // verticale: immagine ridotta alla larghezza
    float k = (float)W / 1280.0f;
    cv.drawJpg(kSplashJpg, kSplashJpgLen, 0, 380, W, (int)(720 * k), 0, 0, k, 0.0f);
    splY = 380 + (int)(720 * k) + 60;
  }
  cv.setTextSize(1);
  cv.setFont(&fonts::FreeSans12pt7b); cv.setTextColor(rgb(139, 147, 163));
  cv.setTextDatum(middle_center);
  cv.drawString(TR("Radio Yaesu remota: schermo touch e pagina web  -  IU1OLR",
                   "Remote Yaesu radio: touch screen and web page  -  IU1OLR"), W / 2, splY);
  cv.setFont(&fonts::FreeSansBold12pt7b); cv.setTextColor(rgb(255, 209, 102));
  cv.setTextDatum(W > H ? middle_right : middle_center);
  cv.drawString("YaesuTab " FW_VERSION, W > H ? W - 20 : W / 2, W > H ? H - 22 : splY + 44);
}
static void splashStatus(const String &msg, int pct) {
  int W = splW, H = splH;
  bool land = W > H;
  int bw = land ? 420 : W - 80, bx = land ? 20 : 40, by = land ? H - 28 : splY + 100;
  cv.fillRect(bx - 4, by - 34, bw + 8, 48, rgb(16, 20, 24));
  cv.fillRoundRect(bx, by, bw, 8, 4, rgb(30, 40, 48));
  cv.fillRoundRect(bx, by, bw * constrain(pct, 0, 100) / 100, 8, 4, rgb(60, 235, 205));
  cv.setFont(&fonts::FreeSans9pt7b); cv.setTextSize(1);
  cv.setTextDatum(bottom_left); cv.setTextColor(rgb(111, 200, 255));
  cv.drawString(msg, bx, by - 8);
  cv.pushSprite(0, 0);
}
static void splashShow() { splashBase(); splashStatus(TR("Avvio...", "Starting..."), 5); }
static void msgScreen(const String &s) {
  cv.fillScreen(C_BG);
  cv.setFont(&fonts::FreeSansBold18pt7b); cv.setTextSize(1);
  cv.setTextColor(C_CYAN); cv.setTextDatum(middle_center);
  cv.drawString(s, SCR_W / 2, SCR_H / 2);
  cv.pushSprite(0, 0);
}

// ---------------------------------------------------------------- barra alta
static const char *pageName(int i) {
  switch (i) { case 0: return "RADIO"; case 1: return TR("LIVELLI", "LEVELS"); default: return TR("MENU RADIO", "RADIO MENU"); }
}
static void uiTop() {
  cv.fillRect(0, 0, SCR_W, TOP_H, C_BAR);
  cv.setFont(&fonts::FreeSansBold18pt7b); cv.setTextSize(1);
  cv.setTextDatum(middle_left);
  cv.setTextColor(C_YEL);  cv.drawString("Yaesu", 12, TOP_H / 2);
  int x = 12 + cv.textWidth("Yaesu");
  cv.setTextColor(C_CYAN); cv.drawString("Tab", x, TOP_H / 2);
  x += cv.textWidth("Tab") + 12;
  bool ok = catOk();
  // pallino di stato: verde CAT ok, giallo USB senza risposta, rosso nessuna radio; in TX rosso con "TX"
  if (rs.tx && ok) {
    cv.fillRoundRect(x, 10, 50, TOP_H - 20, 8, C_TXRED);
    cv.setTextColor(TFT_WHITE); cv.setTextDatum(middle_center); cv.setFont(&fonts::FreeSansBold12pt7b);
    cv.drawString("TX", x + 25, TOP_H / 2);
    x += 58;
  } else { cv.fillCircle(x + 9, TOP_H / 2, 9, ok ? C_OK : (uDev ? C_YEL : C_BAD)); x += 26; }
  int setW = uiPortrait ? 112 : 150;
  int tabW = uiPortrait ? (SCR_W - setW - x - 4) / 3 : 190;
  int tabX = SCR_W - setW - 3 * tabW - 4;
  if (!uiPortrait) {                                   // modello e velocita' tra stato e schede
    String m = ok ? (model ? String(model->name) : String("ID ") + rs.id) : String(uDev ? "USB" : "--");
    if (ok) m += "  " + String(CAT_BAUDS[catBaudIdx]);
    cv.setFont(&fonts::FreeSans12pt7b); cv.setTextColor(C_TXT); cv.setTextDatum(middle_left);
    while (m.length() > 2 && cv.textWidth(m) > tabX - x - 8) m.remove(m.length() - 1);
    cv.drawString(m, x, TOP_H / 2);
  }
  curRg = RG_TOP;
  const lgfx::IFont *tf = uiPortrait ? &fonts::FreeSansBold9pt7b : &fonts::FreeSansBold12pt7b;
  for (int i = 0; i < 3; i++)
    btn(tabX + i * tabW, 2, tabW, TOP_H - 4, B_PAGE + i, pageName(i), (uiMenu < 0 && uiPage == i) ? C_BTNON : C_BTN, tf);
  btn(SCR_W - setW - 2, 2, setW, TOP_H - 4, uiMenu >= 0 ? B_CLOSE : B_MENU,
      uiMenu >= 0 ? TR("CHIUDI", "CLOSE") : TR("IMPOST.", "SETUP"), uiMenu >= 0 ? 0x8000 : 0x4208, tf);
  curRg = RG_MAIN;
}

// ---------------------------------------------------------------- pannello radio
static int FX, FY, FW, FH;                 // riquadro frequenza (per il trascinamento)

static void drawFreqBox(int x, int y, int w, int h) {
  FX = x; FY = y; FW = w; FH = h;
  cv.fillRoundRect(x + 4, y, w - 8, h, 14, C_PANEL);
  if (!catOk()) {
    cv.setFont(&fonts::FreeSansBold18pt7b); cv.setTextSize(1); cv.setTextColor(C_DIM); cv.setTextDatum(middle_center);
    cv.drawString(uDev ? (usbMsg.length() ? usbMsg : String(TR("Nessuna risposta CAT", "No CAT reply")))
                       : String(TR("Collega la radio alla porta USB-A", "Connect the radio to the USB-A port")), x + w / 2, y + h / 2 - 16);
    cv.setFont(&fonts::FreeSans12pt7b);
    cv.drawString(TR("Sulla radio non va impostato nulla: velocita' CAT automatica",
                     "Nothing to set on the radio: automatic CAT speed"), x + w / 2, y + h / 2 + 26);
    return;
  }
  label(x + 22, y + 12, "VFO-A", C_CYAN, &fonts::FreeSansBold12pt7b);
  if (rs.lk > 0) label(x + 130, y + 14, "LOCK", C_BAD);
  // frequenza: la piu' grande che ci sta
  String f = fmtFreqDots(shownFa());
  cv.setFont(&fonts::FreeSansBold24pt7b);
  float sz = 3.0f;
  cv.setTextSize(1);
  int tw = cv.textWidth(f);
  if (tw * sz > w - 60) sz = (float)(w - 60) / tw;
  if (sz * 40 > h - 70) sz = (float)(h - 70) / 40;
  cv.setTextSize(sz);
  cv.setTextColor(C_YEL); cv.setTextDatum(middle_center);
  cv.drawString(f, x + w / 2, y + h / 2 + 4);
  cv.setTextSize(1);
  // modo in alto a destra, VFO-B in basso
  cv.setFont(&fonts::FreeSansBold18pt7b); cv.setTextColor(C_TXT); cv.setTextDatum(top_right);
  cv.drawString(modeName(rs.mode), x + w - 22, y + 10);
  cv.setFont(&fonts::FreeSans12pt7b); cv.setTextColor(C_DIM); cv.setTextDatum(bottom_left);
  cv.drawString("VFO-B  " + (rs.fb ? fmtFreqDots(rs.fb) : String("-")), x + 22, y + h - 10);
  cv.setTextDatum(bottom_right);
  cv.drawString(TR("tocca = digita   trascina = sintonia", "tap = type   drag = tune"), x + w - 22, y + h - 10);
}

static void meterBar(int x, int y, int w, int h, const char *lab, int v, int vmax, uint16_t col, const String &txt) {
  cv.setFont(&fonts::FreeSansBold12pt7b); cv.setTextSize(1); cv.setTextColor(C_DIM); cv.setTextDatum(middle_left);
  cv.drawString(lab, x, y + h / 2);
  int bx = x + 70, bw = w - 70 - 110;
  cv.fillRoundRect(bx, y + 6, bw, h - 12, 6, 0x2104);
  int fw = constrain(v, 0, vmax) * bw / vmax;
  if (fw > 0) cv.fillRoundRect(bx, y + 6, fw, h - 12, 6, col);
  cv.setTextColor(C_TXT); cv.setTextDatum(middle_right);
  cv.drawString(txt, x + w, y + h / 2);
}
static String sUnits(int sm) {                                   // indicativo: 0..255
  if (sm <= 130) { int s = sm * 9 / 130; return "S" + String(s); }
  return "S9+" + String((sm - 130) * 60 / 125) + "dB";
}
static void drawMeters(int x, int y, int w) {
  if (rs.tx) {
    int w3 = w / 3;
    meterBar(x, y, w3 - 6, 46, "PO", rs.po, 255, C_OK, String(rs.po));
    meterBar(x + w3, y, w3 - 6, 46, "SWR", rs.swr, 255, C_YEL, String(rs.swr));
    meterBar(x + 2 * w3, y, w3 - 6, 46, "ALC", rs.alc, 255, C_CYAN, String(rs.alc));
  } else meterBar(x, y, w, 46, "S", rs.sm, 255, rs.sm > 130 ? C_BAD : C_OK, catOk() ? sUnits(rs.sm) : String("-"));
}

static String stepName() {
  uint32_t s = STEPS[stepIdx];
  return s >= 1000 ? String(s / 1000) + " kHz" : String(s) + " Hz";
}

static void gridBtns(int x, int y, int w, int cols, int rh, int n, int (*idf)(int), String (*lab)(int), uint16_t (*col)(int),
                     const lgfx::IFont *font = &fonts::FreeSansBold12pt7b) {
  int cw = w / cols;
  for (int i = 0; i < n; i++) btn(x + (i % cols) * cw, y + (i / cols) * rh, cw, rh, idf(i), lab(i), col(i), font);
}
static int gridH(int n, int cols, int rh) { return ((n + cols - 1) / cols) * rh; }

// bande e modi
static const BandDef *gBands; static int gNB;
static int  bandId(int i) { return B_BAND + i; }
static String bandLab(int i) { return gBands[i].lab; }
static uint16_t bandCol(int i) { return C_BTN; }
static int  modeId(int i) { return B_MODE + i; }
static String modeLab(int i) { return MODES_ALL[modeIdx[i]].lab; }
static uint16_t modeCol(int i) { return (catOk() && rs.mode == MODES_ALL[modeIdx[i]].code) ? C_BTNON : C_BTN; }
// comandi rapidi
static const int CTL_IDS[] = {B_PWRM, 0, B_PWRP, B_ATT, B_AMP, B_AGC, B_NB, B_NR, B_NA, B_SV, B_AB, B_LK};
static int  ctlId(int i) { return CTL_IDS[i]; }
static String ctlLab(int i) {
  switch (CTL_IDS[i]) {
    case B_PWRM: return "PWR -";
    case 0:      return rs.pc >= 0 ? String(rs.pc) + " W" : String("- W");
    case B_PWRP: return "PWR +";
    case B_ATT:  return String("ATT\n") + attName(rs.ra);
    case B_AMP:  return String("IPO/AMP\n") + ampName(rs.pa);
    case B_AGC:  return String("AGC\n") + ((rs.gt >= 0 && rs.gt <= 6) ? (rs.gt >= 4 ? "AUTO" : AGCN[rs.gt]) : "-");
    case B_NB:   return "NB";
    case B_NR:   return "DNR";
    case B_NA:   return "NARROW";
    case B_SV:   return "A <> B";
    case B_AB:   return "A > B";
    default:     return "LOCK";
  }
}
static uint16_t ctlCol(int i) {
  switch (CTL_IDS[i]) {
    case 0:     return C_LABEL;
    case B_ATT: return rs.ra > 0 ? C_BTNON : C_BTN;
    case B_AMP: return rs.pa > 0 ? C_BTNON : C_BTN;
    case B_AGC: return C_BTN;
    case B_NB:  return rs.nb > 0 ? C_BTNON : C_BTN;
    case B_NR:  return rs.nr > 0 ? C_BTNON : C_BTN;
    case B_NA:  return rs.na > 0 ? C_BTNON : C_BTN;
    case B_LK:  return rs.lk > 0 ? 0x8000 : C_BTN;
    default:    return C_BTN;
  }
}
// memorie
static int  memId(int i) { return presets[i].f ? B_MEM + i : 0; }
static String memLab(int i) {
  const Preset &p = presets[i];
  if (!p.f) return "M" + String(i + 1) + TR(" vuota", " empty");
  String n = p.n.length() ? p.n : "M" + String(i + 1);
  String sub = fmtFreqDots(p.f);
  for (int k = 0; k < 16; k++) if (MODES_ALL[k].code == p.m && (k != 13 || mdlIs("991")) && (k != 14 || !mdlIs("991"))) { sub += String(" ") + MODES_ALL[k].lab; break; }
  if (p.p) sub += " " + String(p.p) + "W";
  return n + "\n" + sub;
}
static uint16_t memCol(int i) {
  const Preset &p = presets[i];
  if (!p.f) return C_MENU;
  return (catOk() && rs.fa == p.f && rs.mode == p.m) ? C_BTNON : C_BTN;
}

static void drawRadio() {
  int nb; gBands = bandTab(nb); gNB = nb;
  buildModes();
  if (!uiPortrait) {
    int LW = 880, y = TOP_H + 8;
    drawFreqBox(0, y, LW, 196); y += 204;
    drawMeters(16, y, LW - 32); y += 54;
    { int ids[] = {B_TDN2, B_TDN, B_STEP, B_TUP, B_TUP2, B_KPAD};
      String l[] = {"<<", "<", TR("Passo\n", "Step\n") + stepName(), ">", ">>", "MHz"};
      int w = LW / 6;
      for (int i = 0; i < 6; i++) btn(i * w, y, w, 74, ids[i], l[i], i == 2 ? C_MENU : C_BTN, &fonts::FreeSansBold18pt7b); }
    y += 80;
    label(12, y, TR("BANDE", "BANDS")); y += 20;
    gridBtns(0, y, LW, 8, 62, gNB, bandId, bandLab, bandCol); y += gridH(gNB, 8, 62) + 4;
    label(12, y, TR("MODO", "MODE")); y += 20;
    gridBtns(0, y, LW, 8, 62, nModes, modeId, modeLab, modeCol, &fonts::FreeSansBold9pt7b);
    // colonna destra
    int RX = LW + 8, RW = SCR_W - RX - 4; y = TOP_H + 8;
    gridBtns(RX, y, RW, 3, 70, 12, ctlId, ctlLab, ctlCol); y += gridH(12, 3, 70) + 8;
    label(RX + 8, y, TR("MEMORIE RAPIDE (si programmano dalla pagina web)", "QUICK MEMORIES (set them from the web page)")); y += 20;
    gridBtns(RX, y, RW, 2, 74, 6, memId, memLab, memCol); y += gridH(6, 2, 74) + 6;
    cv.setFont(&fonts::FreeSans9pt7b); cv.setTextColor(C_CYAN); cv.setTextDatum(top_left);
    cv.drawString(uiUrl + String(TR("   (IMPOST. > WIFI: QR)", "   (SETUP > WIFI: QR)")), RX + 8, y);
  } else {
    int W = SCR_W, y = TOP_H + 8;
    drawFreqBox(0, y, W, 190); y += 198;
    drawMeters(16, y, W - 32); y += 54;
    { int ids[] = {B_TDN2, B_TDN, B_STEP, B_TUP, B_TUP2, B_KPAD};
      String l[] = {"<<", "<", TR("Passo\n", "Step\n") + stepName(), ">", ">>", "MHz"};
      int w = W / 6;
      for (int i = 0; i < 6; i++) btn(i * w, y, w, 72, ids[i], l[i], i == 2 ? C_MENU : C_BTN, i == 2 ? &fonts::FreeSansBold12pt7b : &fonts::FreeSansBold18pt7b); }
    y += 78;
    gridBtns(0, y, W, 6, 58, gNB, bandId, bandLab, bandCol); y += gridH(gNB, 6, 58) + 8;
    gridBtns(0, y, W, 6, 58, nModes, modeId, modeLab, modeCol, &fonts::FreeSansBold9pt7b); y += gridH(nModes, 6, 58) + 8;
    gridBtns(0, y, W, 6, 66, 12, ctlId, ctlLab, ctlCol, &fonts::FreeSansBold9pt7b); y += gridH(12, 6, 66) + 8;
    gridBtns(0, y, W, 3, 70, 6, memId, memLab, memCol, &fonts::FreeSansBold9pt7b); y += gridH(6, 3, 70) + 4;
    cv.setFont(&fonts::FreeSans9pt7b); cv.setTextColor(C_CYAN); cv.setTextDatum(top_left);
    cv.drawString(uiNet, 12, y);
  }
}

// ---------------------------------------------------------------- tastierino frequenza
static void drawKeypad() {
  int w0 = uiPortrait ? SCR_W - 40 : 640, h0 = uiPortrait ? 640 : SCR_H - TOP_H - 40;
  int x0 = (SCR_W - w0) / 2, y0 = TOP_H + 20;
  cv.fillRoundRect(x0, y0, w0, h0, 16, C_MENU);
  cv.drawRoundRect(x0, y0, w0, h0, 16, C_CYAN);
  label(x0 + 20, y0 + 12, TR("Frequenza in MHz (es. 14.074) o kHz (es. 7074)", "Frequency in MHz (e.g. 14.074) or kHz (e.g. 7074)"), C_DIM, &fonts::FreeSans12pt7b);
  cv.fillRoundRect(x0 + 16, y0 + 46, w0 - 32, 70, 10, C_BG);
  cv.setFont(&fonts::FreeSansBold24pt7b); cv.setTextSize(1); cv.setTextColor(C_YEL); cv.setTextDatum(middle_left);
  cv.drawString(kpBuf + "_", x0 + 34, y0 + 81);
  const char *rows[3][4] = {{"7", "8", "9", "<"}, {"4", "5", "6", "."}, {"1", "2", "3", "0"}};
  int y = y0 + 128, w = (w0 - 32) / 4, h = (y0 + h0 - 16 - y) / 4;
  for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) {
    const char *t = rows[r][c];
    int id = (t[0] >= '0' && t[0] <= '9') ? B_KEY + (t[0] - '0') : (t[0] == '.' ? B_KDOT : B_KBS);
    btn(x0 + 16 + c * w, y + r * h, w, h, id, t, C_BTN, &fonts::FreeSansBold18pt7b);
  }
  btn(x0 + 16, y + 3 * h, w * 2, h, B_KESC, TR("ANNULLA", "CANCEL"), C_BTN, &fonts::FreeSansBold18pt7b);
  btn(x0 + 16 + 2 * w, y + 3 * h, w * 2, h, B_KOK, "OK", C_BTNOK, &fonts::FreeSansBold18pt7b);
}

// ---------------------------------------------------------------- menu
static int MX, MY, MW, MH;
static void mText(int &y, const String &t, uint16_t col = C_TXT, const lgfx::IFont *f = &fonts::FreeSans12pt7b) {
  cv.setFont(f); cv.setTextSize(1); cv.setTextColor(col); cv.setTextDatum(top_left);
  cv.drawString(t, MX + 20, y);
  y += (int)cv.fontHeight() + 8;
}
static int mRow(int y, int n, const int *ids, const String *labels, const uint16_t *cols, int h = 74) {
  int w = (MW - 24) / n;
  for (int i = 0; i < n; i++) btn(MX + 12 + i * w, y, w, h, ids[i], labels[i], cols ? cols[i] : C_BTN);
  return y + h + 4;
}
static const char *tabName(int i) {
  switch (i) { case 0: return "WIFI"; case 1: return TR("IMPOSTAZIONI", "SETTINGS"); default: return "INFO"; }
}

static void menuWifi() {
  int y = MY + 10;
  mText(y, uiNet, C_CYAN, &fonts::FreeSansBold12pt7b);
  int qs = min(300, min(MH - 110, (MW - 60) / 2));
  int qy = y + 30;
  cv.setFont(&fonts::FreeSans12pt7b); cv.setTextDatum(top_center); cv.setTextColor(C_TXT);
  if (uiWifiQR.length()) {
    int x1 = MX + MW / 4 - qs / 2, x2 = MX + 3 * MW / 4 - qs / 2;
    cv.drawString(TR("1. Collegati alla rete", "1. Join the network"), x1 + qs / 2, y);
    cv.fillRect(x1 - 8, qy - 8, qs + 16, qs + 16, TFT_WHITE);
    cv.qrcode(uiWifiQR.c_str(), x1, qy, qs, 4);
    cv.drawString(TR("2. Apri la pagina", "2. Open the page"), x2 + qs / 2, y);
    cv.fillRect(x2 - 8, qy - 8, qs + 16, qs + 16, TFT_WHITE);
    cv.qrcode(uiUrl.c_str(), x2, qy, qs, 3);
  } else {
    int x = MX + MW / 2 - qs / 2;
    cv.drawString(TR("Inquadra con il telefono per aprire la pagina", "Scan with your phone to open the page"), MX + MW / 2, y);
    cv.fillRect(x - 8, qy - 8, qs + 16, qs + 16, TFT_WHITE);
    cv.qrcode(uiUrl.c_str(), x, qy, qs, 3);
  }
  cv.setFont(&fonts::FreeSans9pt7b); cv.setTextColor(C_DIM); cv.setTextDatum(top_center);
  cv.drawString(uiUrl + "  -  http://" MDNS_NAME ".local" + String(TR("   -   la rete di casa si imposta dalla pagina web (WiFi)", "   -   set your home network from the web page (WiFi)")),
                MX + MW / 2, qy + qs + 16);
}

static void txDraw(int y) {
  mText(y, txTarget == 1 ? TR("Nome della rete (1-31 caratteri)", "Network name (1-31 characters)")
                         : TR("Password (8-63 caratteri, vuota = rete aperta)", "Password (8-63 characters, empty = open network)"), C_DIM);
  cv.fillRoundRect(MX + 12, y, MW - 24, 60, 10, C_BG);
  cv.setFont(&fonts::FreeSansBold18pt7b); cv.setTextColor(C_YEL); cv.setTextDatum(middle_left);
  cv.drawString(txBuf + "_", MX + 30, y + 30);
  y += 68;
  static const char *rows[4] = {"1234567890", "qwertyuiop", "asdfghjkl-", "zxcvbnm_.@"};
  int w = (MW - 24) / 10, h = min(72, (MY + MH - y) / 5);
  for (int r = 0; r < 4; r++) for (int c = 0; c < 10; c++) {
    char ch = rows[r][c];
    if (txShift) ch = (ch >= 'a' && ch <= 'z') ? ch - 32 : (ch == '-' ? '!' : ch == '_' ? '#' : ch == '.' ? ',' : ch == '@' ? '?' : ch);
    char t[2] = {ch, 0};
    btn(MX + 12 + c * w, y + r * h, w, h, B_TX + ch, t, C_BTN, &fonts::FreeSansBold12pt7b);
  }
  int yy = y + 4 * h, w5 = (MW - 24) / 5;
  btn(MX + 12,          yy, w5, h, B_TXSHIFT, txShift ? "abc" : "ABC", txShift ? C_BTNON : C_BTN);
  btn(MX + 12 + w5,     yy, w5, h, B_TXSPACE, TR("spazio", "space"));
  btn(MX + 12 + 2 * w5, yy, w5, h, B_TXBS, "<-");
  btn(MX + 12 + 3 * w5, yy, w5, h, B_TXESC, TR("ANNULLA", "CANCEL"));
  btn(MX + 12 + 4 * w5, yy, w5, h, B_TXOK, "OK", C_BTNOK);
}

static void menuSettings() {
  int y = MY + 10;
  if (txTarget) { txDraw(y); return; }
  bool changed = (setSsid != apSsid || setPass != apPass);
  mText(y, TR("Rete WiFi creata dal Tab5 (attiva quando la rete di casa non c'e')",
              "WiFi network created by the Tab5 (used when the home network is not available)"), C_DIM, &fonts::FreeSans9pt7b);
  { int ids[] = {B_SETSSID, B_SETPASS};
    String l[] = {String(TR("Nome: ", "Name: ")) + setSsid,
                  String("Password: ") + (setPass.length() ? setPass : String(TR("(aperta)", "(open)")))};
    y = mRow(y, 2, ids, l, nullptr, 70); }
  { int ids[] = {B_SETDEF, B_SETSAVE};
    String l[] = {TR("Predefiniti", "Defaults"), TR("Salva e riavvia", "Save and restart")};
    uint16_t c[] = {C_BTN, (uint16_t)(changed ? C_BTNOK : C_BTN)};
    y = mRow(y, 2, ids, l, c, 70); }
  y += 6;
  mText(y, TR("Collegamento CAT (si applica subito)", "CAT link (applied immediately)"), C_DIM, &fonts::FreeSans9pt7b);
  { int ids[] = {B_BAUDM, 0, B_BAUDP, B_INTF};
    String l[] = {"<", String(TR("Velocita': ", "Speed: ")) + (catBaudSel == 0 ? String(TR("automatica", "automatic")) : String(CAT_BAUDS[catBaudSel - 1])), ">",
                  String(TR("Porta USB: ", "USB port: ")) + (catIntf == 0 ? "Enhanced (CAT)" : "Standard")};
    uint16_t c[] = {C_BTN, C_MENU, C_BTN, C_BTN};
    y = mRow(y, 4, ids, l, c, 70); }
  y += 6;
  mText(y, TR("Schermo e lingua", "Screen and language"), C_DIM, &fonts::FreeSans9pt7b);
  { int ids[] = {B_LANG, B_AUTOROT, B_ROT90};
    String l[] = {langEn ? "Language: English" : "Lingua: Italiano",
                  uiAutoRot ? TR("Rotazione: auto", "Rotation: auto") : TR("Rotazione: fissa", "Rotation: fixed"),
                  TR("Ruota 90 gradi", "Rotate 90 degrees")};
    uint16_t c[] = {C_BTN, (uint16_t)(uiAutoRot ? C_BTNON : C_BTN), C_BTN};
    y = mRow(y, 3, ids, l, c, 70); }
  mText(y, TR("Porta USB: lasciare Enhanced. Standard serve solo per prove con radio/cavi particolari.",
              "USB port: keep Enhanced. Standard is only for tests with unusual radios/cables."), C_DIM, &fonts::FreeSans9pt7b);
}

static void menuInfo() {
  int y = MY + 10;
  const lgfx::IFont *f = &fonts::FreeSans12pt7b;
  mText(y, String("YaesuTab " FW_VERSION "  -  IU1OLR  -  ") + TR("PolyForm Noncommercial", "PolyForm Noncommercial"), C_YEL, &fonts::FreeSansBold12pt7b);
  mText(y, String(TR("Radio: ", "Radio: ")) + (model ? model->name : (rs.id.length() ? String("ID ") + rs.id : String("-"))) +
           (model && !mdlIs("891") ? TR("  (beta: provala e mandami un report!)", "  (beta: please test it and send a report!)") : ""), C_TXT, f);
  mText(y, String("CAT: ") + (catOk() ? TR("risponde", "answering") : TR("nessuna risposta", "no reply")) + "   " +
           String(CAT_BAUDS[catBaudIdx]) + " baud" + (catBaudSel == 0 ? TR(" (automatica)", " (automatic)") : "") +
           "   Auto Information: " + (aiOn ? "ON" : "OFF"), C_TXT, f);
  mText(y, String("USB: ") + (uDev ? usbMsg : String(TR("chip CAT non trovato", "CAT chip not found"))), C_TXT, f);
  mText(y, TR("Dispositivi USB visti (VID:PID, velocita'):", "USB devices seen (VID:PID, speed):"), C_DIM, &fonts::FreeSans9pt7b);
  if (!nSeen) mText(y, TR("  nessuno", "  none"), C_DIM, f);
  for (int i = 0; i < nSeen; i++) {
    char b[64];
    snprintf(b, sizeof(b), "  %04X:%04X   %s%s", uSeen[i].vid, uSeen[i].pid, uSeen[i].speed == 0xFF ? "?" : speedName(uSeen[i].speed),
             uSeen[i].vid == SILABS_VID ? "   <- CAT" : "");
    mText(y, b, uSeen[i].vid == SILABS_VID ? C_OK : C_TXT, f);
  }
  y += 6;
  mText(y, TR("FT-991/A, FTDX10, FTDX101, FT-710 hanno un hub USB interno: se qui non compare 10C4:xxxx",
              "FT-991/A, FTDX10, FTDX101, FT-710 have an internal USB hub: if 10C4:xxxx does not show up here"), C_DIM, &fonts::FreeSans9pt7b);
  mText(y, TR("la radio non e' gestita dalla USB-A del Tab5 (limite dell'ESP32-P4 con gli hub): fammelo sapere.",
              "the radio is not handled by the Tab5 USB-A (ESP32-P4 hub limitation): please let me know."), C_DIM, &fonts::FreeSans9pt7b);
  mText(y, TR("Segnalazioni: iu1oscarlimaradio@gmail.com   -   github.com/PaoloIU1OLR/Yaesu-tab-remote",
              "Reports: iu1oscarlimaradio@gmail.com   -   github.com/PaoloIU1OLR/Yaesu-tab-remote"), C_CYAN, &fonts::FreeSans9pt7b);
  mText(y, TR("Non affiliato a Yaesu Musen Co., Ltd.  La radio non viene mai mandata in trasmissione.",
              "Not affiliated with Yaesu Musen Co., Ltd.  The radio is never switched to transmit."), C_DIM, &fonts::FreeSans9pt7b);
}

static void uiMenuDraw() {
  int x0 = 0, y0 = TOP_H, w = SCR_W, h = SCR_H - TOP_H;
  cv.fillRect(x0, y0, w, h, C_MENU);
  int tw = w / N_TABS;
  for (int i = 0; i < N_TABS; i++) btn(x0 + i * tw, y0 + 4, tw, 66, B_TAB + i, tabName(i), uiMenu == i ? C_BTNON : C_BTN);
  MX = x0; MY = y0 + 74; MW = w; MH = h - 74 - (uiNote.length() ? 34 : 0);
  switch (uiMenu) { case 0: menuWifi(); break; case 1: menuSettings(); break; default: menuInfo(); break; }
}

#include "pages.h"

// ---------------------------------------------------------------- disegno a zone
static void drawTop() { btnClear(RG_TOP); uiTop(); pushBand(0, TOP_H); }
static void drawMain() {
  btnClear(RG_MAIN); curRg = RG_MAIN;
  cv.fillRect(0, TOP_H, SCR_W, SCR_H - TOP_H, C_BG);
  if (uiMenu >= 0) uiMenuDraw();
  else if (uiPage == 1) drawLevels();
  else if (uiPage == 2) drawMenuPage();
  else { drawRadio(); if (kpOpen) { btnClear(RG_MAIN); drawKeypad(); } }
  if (uiNote.length()) {
    cv.fillRect(0, SCR_H - 34, SCR_W, 34, 0x18E3);
    cv.setFont(&fonts::FreeSans12pt7b); cv.setTextSize(1); cv.setTextColor(C_YEL); cv.setTextDatum(middle_center);
    cv.drawString(uiNote, SCR_W / 2, SCR_H - 17);
  }
  pushBand(TOP_H, SCR_H - TOP_H);
}

// ---------------------------------------------------------------- input: task dedicato
struct TEv { uint8_t type; int16_t x, y; };      // 1 tocco, 2 trascinamento, 3 rilascio
static QueueHandle_t tq = nullptr;
static volatile float imuAx = 0, imuAy = 0, imuAz = 1;
static volatile bool  imuOk = false;
static void inputTask(void *) {
  int16_t lx = -1, ly = -1;
  uint32_t tImu = 0;
  for (;;) {
    M5.update();
    auto d = M5.Touch.getDetail();
    if (d.wasPressed()) { TEv e = {1, (int16_t)d.x, (int16_t)d.y}; xQueueSend(tq, &e, 0); lx = d.x; ly = d.y; }
    else if (d.isPressed() && (d.x != lx || d.y != ly)) { TEv e = {2, (int16_t)d.x, (int16_t)d.y}; xQueueSend(tq, &e, 0); lx = d.x; ly = d.y; }
    if (d.wasReleased()) { TEv e = {3, (int16_t)d.x, (int16_t)d.y}; xQueueSend(tq, &e, 0); lx = ly = -1; }
    if (millis() - tImu > 200) {
      tImu = millis();
      if (M5.Imu.isEnabled()) {
        float a, b, c;
        M5.Imu.update();
        if (M5.Imu.getAccel(&a, &b, &c)) { imuAx = a; imuAy = b; imuAz = c; imuOk = true; }
      }
    }
    vTaskDelay(pdMS_TO_TICKS(8));
  }
}

// ---------------------------------------------------------------- rotazione
static void uiLayout() { SCR_W = M5.Display.width(); SCR_H = M5.Display.height(); uiPortrait = SCR_H > SCR_W; }
static int  rotCand = -1; static uint32_t rotSince = 0;
static bool dragging = false;
#define ROT_LAND_A 3
#define ROT_LAND_B 1
#define ROT_PORT_A 0
#define ROT_PORT_B 2
static void uiApplyRotation(int r) {
  uiRot = r & 3;
  M5.Display.setRotation(uiRot);
  cv.deleteSprite();
  uiLayout();
  cv.createSprite(SCR_W, SCR_H);
  btnClear(RG_MAIN); btnClear(RG_TOP);
  uiDirty = true;
}
static void uiRotationLoop() {
  if (!uiAutoRot || !imuOk) return;
  static uint32_t tLast = 0;
  if (millis() - tLast < 200) return;
  tLast = millis();
  float ax = imuAx, ay = imuAy, az = imuAz;
  if (fabsf(az) > 0.8f) { rotCand = -1; return; }
  int want;
  if (fabsf(ax) > fabsf(ay) + 0.25f)      want = (ax > 0) ? ROT_LAND_A : ROT_LAND_B;
  else if (fabsf(ay) > fabsf(ax) + 0.25f) want = (ay > 0) ? ROT_PORT_A : ROT_PORT_B;
  else { rotCand = -1; return; }
  if (want == uiRot || dragging) { rotCand = -1; return; }
  if (want != rotCand) { rotCand = want; rotSince = millis(); return; }
  if (millis() - rotSince > 700) { rotCand = -1; uiApplyRotation(want); }
}

// ---------------------------------------------------------------- azioni
static void cfgChanged() { if (uiOnCfgSave) uiOnCfgSave(); }

static void uiHandle(int id) {
  uiDirty = true;
  if (id >= B_TAB && id < B_TAB + N_TABS) {
    uiMenu = id - B_TAB; txTarget = 0; uiNote = "";
    if (uiMenu == 1) { setSsid = apSsid; setPass = apPass; }
    return;
  }
  if (id >= B_TX && id < B_TX + 128) {
    if (txBuf.length() < (txTarget == 1 ? 31u : 63u)) txBuf += (char)(id - B_TX);
    if (txShift) txShift = false;
    return;
  }
  if (id >= B_PAGE && id < B_PAGE + 3) {
    uiMenu = -1; txTarget = 0; kpOpen = false; mnEdit = -1;
    int np = id - B_PAGE;
    if (np == 1 && uiPage != 1) lvReadAll();
    if (np == 2 && uiPage != 2) { mnCheckModel(); mnReadPos = 0; }
    uiPage = np;
    return;
  }
  if (uiMenu < 0 && uiPage == 1 && lvHandle(id)) return;
  if (uiMenu < 0 && uiPage == 2 && mnHandle(id)) return;
  if (id >= B_KEY && id < B_KEY + 10) { if (kpBuf.length() < 11) kpBuf += (char)('0' + id - B_KEY); return; }
  if (id >= B_BAND && id < B_BAND + gNB) {
    uiCmd("BS" + pad(gBands[id - B_BAND].code, 2) + ";", "FA;,MD0;,FB;"); tuneHold = 0; return;
  }
  if (id >= B_MODE && id < B_MODE + nModes) { uiCmd(String("MD0") + MODES_ALL[modeIdx[id - B_MODE]].code + ";", "MD0;,SH0;,NA0;"); return; }
  if (id >= B_MEM && id < B_MEM + 6) {
    const Preset &p = presets[id - B_MEM];
    if (!p.f || !uClaimed) return;
    catSet("FA" + pad(p.f, 9) + ";");
    catSet(String("MD0") + p.m + ";");
    if (p.p) catSet("PC" + pad(p.p, 3) + ";");
    uiCmd("", "FA;,MD0;,SH0;,NA0;,PC;");
    tuneHold = 0;
    return;
  }
  switch (id) {
    case 0: return;
    case B_MENU:  uiMenu = 0; kpOpen = false; txTarget = 0; uiNote = ""; return;
    case B_CLOSE: uiMenu = -1; txTarget = 0; uiNote = ""; return;
    case B_FREQ: case B_KPAD: if (catOk()) { kpOpen = true; kpBuf = ""; } return;
    case B_TDN2: tuneSteps(-10); return;
    case B_TDN:  tuneSteps(-1); return;
    case B_TUP:  tuneSteps(1); return;
    case B_TUP2: tuneSteps(10); return;
    case B_STEP: stepIdx = (stepIdx + 1) % 6; cfgChanged(); return;
    case B_KDOT: if (kpBuf.indexOf('.') < 0 && kpBuf.length() < 10) kpBuf += '.'; return;
    case B_KBS:  if (kpBuf.length()) kpBuf.remove(kpBuf.length() - 1); return;
    case B_KESC: kpOpen = false; return;
    case B_KOK: {
      double v = atof(kpBuf.c_str());
      kpOpen = false;
      if (v <= 0) return;
      double hz = v < 1000 ? v * 1e6 : v * 1e3;          // < 1000: MHz (anche 430.5), altrimenti kHz
      if (hz < 30000 || hz > fMax()) { uiNote = TR("Frequenza fuori gamma per questa radio", "Frequency out of range for this radio"); return; }
      tuneTo((int64_t)(hz + 0.5));
      return;
    }
    case B_PWRM: case B_PWRP: {
      if (rs.pc < 0) { uiCmd("", "PC;"); return; }
      int p = rs.pc + (id == B_PWRP ? 5 : -5);
      p = constrain(p, 5, 100);
      rs.pc = p;
      uiCmd("PC" + pad(p, 3) + ";", "PC;");
      return;
    }
    case B_ATT: uiCmd("RA0" + String(((rs.ra >= 0 ? rs.ra : 0) + 1) % attN()) + ";", "RA0;"); return;
    case B_AMP: uiCmd("PA0" + String(((rs.pa >= 0 ? rs.pa : 0) + 1) % ampN()) + ";", "PA0;"); return;
    case B_AGC: { int g = (rs.gt >= 0 && rs.gt < 4) ? rs.gt + 1 : 0; uiCmd("GT0" + String(g) + ";", "GT0;"); return; }   // OFF FAST MID SLOW AUTO
    case B_NB:  uiCmd(rs.nb > 0 ? "NB00;" : "NB01;", "NB0;"); return;
    case B_NR:  uiCmd(rs.nr > 0 ? "NR00;" : "NR01;", "NR0;"); return;
    case B_NA:  uiCmd(rs.na > 0 ? "NA00;" : "NA01;", "NA0;,SH0;"); return;
    case B_SV:  uiCmd("SV;", "FA;,FB;,MD0;"); tuneHold = 0; return;
    case B_AB:  uiCmd("AB;", "FA;,FB;,MD0;"); return;
    case B_LK:  uiCmd(rs.lk > 0 ? "LK0;" : "LK1;", "LK;"); return;
    // impostazioni
    case B_TXSHIFT: txShift = !txShift; return;
    case B_TXSPACE: if (txBuf.length() < (txTarget == 1 ? 31u : 63u)) txBuf += ' '; return;
    case B_TXBS:    if (txBuf.length()) txBuf.remove(txBuf.length() - 1); return;
    case B_TXESC:   txTarget = 0; return;
    case B_TXOK:
      if (txTarget == 1) {
        String t = txBuf; t.trim();
        if (t.length() < 1 || t.length() > 31) { uiNote = TR("Nome rete: da 1 a 31 caratteri", "Network name: 1 to 31 characters"); return; }
        setSsid = t;
      } else {
        if (txBuf.length() > 0 && (txBuf.length() < 8 || txBuf.length() > 63)) { uiNote = TR("Password: 8-63 caratteri oppure vuota", "Password: 8-63 characters or empty"); return; }
        setPass = txBuf;
      }
      txTarget = 0; uiNote = TR("Premi Salva e riavvia per usarla", "Press Save and restart to apply it"); return;
    case B_SETSSID: txTarget = 1; txBuf = setSsid; txShift = false; uiNote = ""; return;
    case B_SETPASS: txTarget = 2; txBuf = setPass; txShift = false; uiNote = ""; return;
    case B_SETDEF:  setSsid = AP_SSID_DEF; setPass = AP_PASS_DEF; uiNote = TR("Predefiniti pronti: premi Salva e riavvia", "Defaults ready: press Save and restart"); return;
    case B_SETSAVE:
      if (setSsid == apSsid && setPass == apPass) { uiNote = TR("Nessuna modifica alla rete", "No network changes"); return; }
      if (uiOnNetSave) uiOnNetSave();
      return;
    case B_LANG:    langEn = !langEn; cfgChanged(); uiDirtyMask = RG_ALL; return;
    case B_AUTOROT: uiAutoRot = !uiAutoRot; cfgChanged(); return;
    case B_ROT90:   uiAutoRot = false; uiApplyRotation(uiRot + 1); cfgChanged(); return;
    case B_BAUDM:   catBaudSel = (catBaudSel + CAT_NBAUD) % (CAT_NBAUD + 1); catApplyLink(); cfgChanged(); return;
    case B_BAUDP:   catBaudSel = (catBaudSel + 1) % (CAT_NBAUD + 1); catApplyLink(); cfgChanged(); return;
    case B_INTF:    catIntf = catIntf ? 0 : 1; catApplyLink(); cfgChanged(); return;
  }
}

// ---------------------------------------------------------------- tocco
static int dragX0 = 0, dragAcc = 0;
static bool dragMoved = false;
static bool inFreq(int x, int y) { return uiMenu < 0 && !kpOpen && catOk() && x >= FX && x < FX + FW && y >= FY && y < FY + FH; }
static void uiTouch() {
  TEv e;
  while (xQueueReceive(tq, &e, 0) == pdTRUE) {
    if (e.type == 1) {
      int bi = btnHitIdx(e.x, e.y);
      if (bi >= 0) { int id = ubtn[bi].id; btnFlash(bi); uiHandle(id); dragging = false; continue; }
      if (inFreq(e.x, e.y)) { dragging = true; dragMoved = false; dragX0 = e.x; dragAcc = 0; }
      else if (uiMenu < 0 && uiPage == 1 && lvTouchStart(e.x, e.y)) { dragging = true; lvTouchMove(e.x); }
      else if (uiMenu < 0 && uiPage == 2 && mnTouchStart(e.x, e.y)) dragging = true;
    } else if (e.type == 2) {
      if (lvDragK >= 0) { lvTouchMove(e.x); continue; }
      if (mnDrag) { mnTouchMove(e.y); continue; }
      if (dragging) {
        int d = e.x - dragX0;
        if (abs(d) >= 28) {                  // ogni 28 px = un passo (destra = su)
          int n = d / 28; dragX0 += n * 28; dragMoved = true;
          tuneSteps(n);
        }
      }
    } else {
      if (lvDragK >= 0) { lvDragK = -1; dragging = false; uiDirtyMask |= RG_MAIN; continue; }
      if (mnDrag) { mnTouchEnd(e.y); dragging = false; continue; }
      if (dragging) { dragging = false; if (!dragMoved) uiHandle(B_FREQ); }
    }
  }
}

// ---------------------------------------------------------------- avvio e ciclo
static void uiBegin() {
  M5.Display.setRotation(uiRot);
  cv.setColorDepth(16);
  cv.setPsram(true);
  uiLayout();
  cv.createSprite(SCR_W, SCR_H);
}
static void uiStartInput() {
  tq = xQueueCreate(64, sizeof(TEv));
  xTaskCreatePinnedToCore(inputTask, "input", 4096, nullptr, 4, nullptr, 0);
}

// firma dello stato mostrato nell'area centrale: se cambia si ridisegna
static String mainSig() {
  String s; s.reserve(160);
  s += (int)catOk(); s += '|'; s += (int)(uDev != nullptr); s += usbMsg; s += '|';
  if (uiMenu >= 0) {
    s += uiMenu; s += ','; s += nSeen; s += (int)aiOn; s += catBaudIdx; s += rs.id;
    return s;
  }
  s += uiPage; s += '|';
  if (uiPage == 1) return s + lvSig();
  if (uiPage == 2) return s + mnSig();
  s += shownFa(); s += ','; s += rs.fb; s += rs.mode; s += ',';
  s += rs.pc; s += rs.ra; s += rs.pa; s += rs.gt; s += rs.nb; s += rs.nr; s += rs.na; s += rs.lk; s += rs.tx; s += ',';
  s += rs.tx ? (rs.po / 8) * 1000 + rs.swr / 8 : rs.sm / 4; s += model ? model->key : "-";
  return s;
}

static void uiLoop() {
  uiRotationLoop();
  uiTouch();
  tuneTick();
  slTick();
  if (uiPage == 2 && uiMenu < 0) { mnCheckModel(); mnTick(); }
  if (uiDirty) { uiDirty = false; uiDirtyMask = RG_ALL; }
  static uint32_t tSig = 0;
  if (millis() - tSig > 120) {
    tSig = millis();
    String s = mainSig();
    if (s != uiSig) { uiSig = s; uiDirtyMask |= RG_MAIN | RG_TOP; }
  }
  if (millis() - uiLastStatus > 1000) uiDirtyMask |= RG_TOP;
  // gli avvisi in basso spariscono da soli dopo 5 s
  static String lastNote; static uint32_t noteAt = 0;
  if (uiNote != lastNote) { lastNote = uiNote; noteAt = millis(); }
  else if (uiNote.length() && txTarget == 0 && millis() - noteAt > 5000) { uiNote = ""; lastNote = ""; uiDirtyMask |= RG_MAIN; }
  uint8_t m = uiDirtyMask; uiDirtyMask = 0;
  if (m & RG_TOP)  { uiLastStatus = millis(); drawTop(); }
  if (m & RG_MAIN) drawMain();
}

static void loadUiPrefs(Preferences &p) {
  apSsid = p.getString("apssid", AP_SSID_DEF);
  apPass = p.getString("appass", AP_PASS_DEF);
  if (apSsid.length() == 0) apSsid = AP_SSID_DEF;
  catBaudSel = constrain(p.getUChar("baudsel", 0), 0, CAT_NBAUD);
  catBaudIdx = constrain(p.getUChar("lastbaud", 0), 0, CAT_NBAUD - 1);
  catIntf    = constrain(p.getUChar("intf", 0), 0, 1);
  langEn     = p.getUChar("lang", 0) == 1;
  uiAutoRot  = p.getBool("autorot", true);
  uiRot      = p.getUChar("rot", 3) & 3;
  stepIdx    = constrain(p.getUChar("step", 1), 0, 5);
  presetsParse(p.getString("presets", "[]"));
}

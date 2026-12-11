// ============================================================================
//  pages.h  -  YaesuTab  -  IU1OLR
//  Pagine LIVELLI e MENU RADIO dello schermo del Tab5 (incluso da ui.h).
//
//  LIVELLI: potenza, AF, RF, squelch, mic, larghezza, IF shift, livelli NB/DNR,
//    notch, contour, CW velocita'/pitch (cursori: trascina sulla barra o -/+),
//    interruttori NB, DNR, DNF, notch, contour, APF, Narrow, VOX, tuner, AGC.
//  MENU RADIO: tutto il menu EX del modello collegato (menus_c.h), diviso in
//    gruppi; tocca una voce per cambiarla (lista di scelte o valore numerico).
//    Le voci di reset / manutenzione non compaiono, CAT RATE e' in sola lettura.
//  Comandi CAT identici a quelli della pagina web.
//
//  Tastiera: SU/GIU' scelta riga, SX/DX cambia valore (LIVELLI) o gruppo
//  (MENU RADIO), INVIO apre/conferma, ESC chiude.
// ============================================================================
#pragma once
#include "menus_c.h"

// ============================================================================
//  LIVELLI
// ============================================================================
enum { K_PC, K_AG, K_RG, K_SQ, K_MG, K_SH, K_IS, K_NL, K_RL, K_BPF, K_COF, K_KS, K_KP, N_SL };
struct SlDef { const char *it, *en; int16_t mn, mx, st; };
static const SlDef SLD[N_SL] = {
  {"Potenza", "Power", 5, 100, 1}, {"Volume AF", "AF volume", 0, 255, 1}, {"RF gain", "RF gain", 0, 255, 1},
  {"Squelch", "Squelch", 0, 100, 1}, {"Mic gain", "Mic gain", 0, 100, 1}, {"Larghezza", "Width", 0, 21, 1},
  {"IF shift", "IF shift", -1000, 1000, 20}, {"NB livello", "NB level", 0, 10, 1}, {"DNR livello", "DNR level", 1, 15, 1},
  {"Notch freq", "Notch freq", 1, 320, 1}, {"Contour freq", "Contour freq", 10, 3200, 10},
  {"CW velocita'", "CW speed", 4, 60, 1}, {"CW pitch", "CW pitch", 0, 75, 1}};
static int slMax(int k) {
  if (k == K_SH) return mdlNew() && !mdlIs("dx101") ? 23 : 21;
  if (k == K_IS) return mdlNew() ? 1200 : 1000;
  return SLD[k].mx;
}
static int slMin(int k) { return k == K_IS ? -slMax(K_IS) : SLD[k].mn; }
static int *slVar(int k) {
  switch (k) {
    case K_PC: return &rs.pc; case K_AG: return &rs.ag; case K_RG: return &rs.rg; case K_SQ: return &rs.sq;
    case K_MG: return &rs.mg; case K_SH: return &rs.sh; case K_IS: return &rs.is; case K_NL: return &rs.nl;
    case K_RL: return &rs.rl; case K_BPF: return &rs.bpF; case K_COF: return &rs.coF; case K_KS: return &rs.ks;
    default: return &rs.kp;
  }
}
static bool slKnown(int k) { return k == K_IS ? rs.isOk : *slVar(k) >= 0; }
static String slShow(int k, int v) {
  switch (k) {
    case K_PC:  return String(v) + " W";
    case K_SH:  return "#" + String(v);
    case K_IS:  return String(v) + " Hz";
    case K_BPF: return String(v * 10) + " Hz";
    case K_COF: return String(v) + " Hz";
    case K_KS:  return String(v) + " wpm";
    case K_KP:  return String(300 + 10 * v) + " Hz";
    default:    return String(v);
  }
}
static void slSend(int k, int v) {
  String c, r;
  switch (k) {
    case K_PC:  c = "PC" + pad(v, 3) + ";";   r = "PC;";  break;
    case K_AG:  c = "AG0" + pad(v, 3) + ";";  r = "AG0;"; break;
    case K_RG:  c = "RG0" + pad(v, 3) + ";";  r = "RG0;"; break;
    case K_SQ:  c = "SQ0" + pad(v, 3) + ";";  r = "SQ0;"; break;
    case K_MG:  c = "MG" + pad(v, 3) + ";";   r = "MG;";  break;
    case K_SH:  c = String(mdlNew() ? "SH00" : "SH0") + pad(v, 2) + ";"; r = "SH0;"; break;
    case K_IS:  c = String(mdlNew() ? "IS00" : "IS0") + (v < 0 ? "-" : "+") + pad(abs(v), 4) + ";"; r = "IS0;"; break;
    case K_NL:  c = "NL0" + pad(v, 3) + ";";  r = "NL0;"; break;
    case K_RL:  c = "RL0" + pad(v, 2) + ";";  r = "RL0;"; break;
    case K_BPF: c = "BP01" + pad(v, 3) + ";"; r = "BP01;"; break;
    case K_COF: c = "CO01" + pad(v, 4) + ";"; r = "CO01;"; break;
    case K_KS:  c = "KS" + pad(v, 3) + ";";   r = "KS;";  break;
    default:    c = "KP" + pad(v, 2) + ";";   r = "KP;";  break;
  }
  if (!uClaimed) return;
  catSet(c); catRead(r, true);
}
// valore in modifica: si vede subito, il comando parte dopo 150 ms di pausa (o ogni 300 ms trascinando)
static int slPendK = -1, slPendV = 0;
static uint32_t slPendAt = 0, slSentAt = 0;
static void slSet(int k, int v) {
  v = constrain(v, slMin(k), slMax(k));
  int st = SLD[k].st; v = (v / st) * st;
  if (slPendK >= 0 && slPendK != k) slSend(slPendK, slPendV);
  slPendK = k; slPendV = v; slPendAt = millis();
  *slVar(k) = v; if (k == K_IS) rs.isOk = 1;
  uiDirtyMask |= RG_MAIN;
}
static void slTick() {
  if (slPendK < 0) return;
  uint32_t now = millis();
  if (now - slPendAt > 150 || now - slSentAt > 300) {
    slSend(slPendK, slPendV); slSentAt = now;
    if (now - slPendAt > 150) slPendK = -1;
    else slPendAt = now;                        // ancora in movimento: ne ripartira' un altro
  }
}

// interruttori: [etichetta, valore, comando on, comando off, lettura]
struct TgDef { const char *it, *en, *on, *off, *rd; };
static const TgDef TGD[] = {
  {"NB", "NB", "NB01;", "NB00;", "NB0;"}, {"DNR", "DNR", "NR01;", "NR00;", "NR0;"}, {"DNF", "DNF", "BC01;", "BC00;", "BC0;"},
  {"Notch", "Notch", "BP00001;", "BP00000;", "BP00;"}, {"Contour", "Contour", "CO000001;", "CO000000;", "CO00;"},
  {"APF", "APF", "CO020001;", "CO020000;", "CO02;"}, {"Narrow", "Narrow", "NA01;", "NA00;", "NA0;,SH0;"},
  {"VOX", "VOX", "VX1;", "VX0;", "VX;"}, {"Tuner", "Tuner", "AC001;", "AC000;", "AC;"}};
#define N_TG 9
static int tgVal(int i) {
  switch (i) { case 0: return rs.nb; case 1: return rs.nr; case 2: return rs.bc; case 3: return rs.bpOn; case 4: return rs.coOn;
               case 5: return rs.apfOn; case 6: return rs.na; case 7: return rs.vx; default: return rs.ac; }
}

// geometria dei cursori (per il tocco) e selezione da tastiera
struct SlRect { int16_t x, y, w, h; };
static SlRect slR[N_SL];
static int lvSel = 0;                 // 0..N_SL-1 cursori, N_SL..N_SL+N_TG-1 interruttori, poi 5 AGC
#define LV_ROWS (N_SL + N_TG + 5)

static void slRow(int k, int x, int y, int w, int h) {
  bool sel = (lvSel == k);
  cv.fillRoundRect(x + 3, y + 3, w - 6, h - 6, 10, sel ? 0x10C6 : C_PANEL);
  if (sel) cv.drawRoundRect(x + 3, y + 3, w - 6, h - 6, 10, C_CYAN);
  int lw = 200;
  label(x + 16, y + 10, langEn ? SLD[k].en : SLD[k].it, C_TXT, &fonts::FreeSansBold12pt7b);
  bool kn = slKnown(k);
  label(x + 16, y + h / 2 + 4, kn ? slShow(k, *slVar(k)) : String("-"), C_YEL, &fonts::FreeSans12pt7b);
  btn(x + lw, y + 4, 64, h - 8, 500 + k * 2, "-", C_BTN, &fonts::FreeSansBold18pt7b);
  btn(x + w - 68, y + 4, 64, h - 8, 501 + k * 2, "+", C_BTN, &fonts::FreeSansBold18pt7b);
  int bx = x + lw + 76, bw = w - lw - 76 - 80, by = y + h / 2 - 9;
  slR[k] = {(int16_t)(bx - 10), (int16_t)(y + 4), (int16_t)(bw + 20), (int16_t)(h - 8)};
  cv.fillRoundRect(bx, by, bw, 18, 9, 0x2104);
  if (kn) {
    int v = *slVar(k), mn = slMin(k), mx = slMax(k);
    int px = bx + (long)(v - mn) * bw / max(1, mx - mn);
    if (k == K_IS) {                                         // IF shift: barra dal centro
      int c = bx + bw / 2;
      cv.fillRect(min(c, px), by + 3, abs(px - c), 12, C_CYAN);
    } else cv.fillRoundRect(bx, by, px - bx + 1, 18, 9, C_CYAN);
    cv.fillCircle(px, by + 9, 15, C_TXT);
    cv.fillCircle(px, by + 9, 9, C_CYAN);
  }
}

static int  lvAgcId(int i) { return 590 + i; }
static String lvAgcLab(int i) { return AGCN[i]; }
static uint16_t lvAgcCol(int i) {
  int g = rs.gt; if (g > 4) g = 4;
  return (catOk() && g == i) ? C_BTNON : C_BTN;
}
static int  lvTgId(int i) { return 560 + i; }
static String lvTgLab(int i) { return langEn ? TGD[i].en : TGD[i].it; }
static uint16_t lvTgCol(int i) { return tgVal(i) > 0 ? C_BTNON : C_BTN; }

static void selFrame(int x, int y, int w, int h) { cv.drawRoundRect(x + 1, y + 1, w - 2, h - 2, 10, C_YEL); cv.drawRoundRect(x + 2, y + 2, w - 4, h - 4, 9, C_YEL); }

static void notConnectedBanner(int &y) {
  if (catOk()) return;
  cv.fillRoundRect(8, y, SCR_W - 16, 50, 10, 0x4000);
  cv.setFont(&fonts::FreeSansBold12pt7b); cv.setTextSize(1); cv.setTextColor(C_TXT); cv.setTextDatum(middle_center);
  cv.drawString(uDev ? (usbMsg.length() ? usbMsg : String(TR("Nessuna risposta CAT", "No CAT reply")))
                     : String(TR("Collega la radio alla porta USB-A", "Connect the radio to the USB-A port")), SCR_W / 2, y + 25);
  y += 58;
}

static void drawLevels() {
  int y = TOP_H + 8;
  notConnectedBanner(y);
  for (int k = 0; k < N_SL; k++) slR[k] = {0, 0, 0, 0};
  if (!uiPortrait) {
    int cw = SCR_W / 2, rh = catOk() ? 72 : 66;
    int yl = y, yr = y;
    for (int k = 0; k <= K_IS; k++) { slRow(k, 0, yl, cw, rh); yl += rh; }
    for (int k = K_NL; k < N_SL; k++) { slRow(k, cw, yr, cw, rh); yr += rh; }
    yl += 6; label(16, yl, "AGC"); yl += 20;
    gridBtns(0, yl, cw, 5, 60, 5, lvAgcId, lvAgcLab, lvAgcCol);
    if (lvSel >= N_SL + N_TG) selFrame((lvSel - N_SL - N_TG) * (cw / 5), yl, cw / 5, 60);
    yr += 6; label(cw + 16, yr, TR("RICEZIONE / DSP / TX", "RECEIVE / DSP / TX")); yr += 20;
    gridBtns(cw, yr, cw, 5, 60, N_TG, lvTgId, lvTgLab, lvTgCol);
    if (lvSel >= N_SL && lvSel < N_SL + N_TG) { int i = lvSel - N_SL; selFrame(cw + (i % 5) * (cw / 5), yr + (i / 5) * 60, cw / 5, 60); }
  } else {
    int rh = 70;
    for (int k = 0; k < N_SL; k++) { slRow(k, 0, y, SCR_W, rh); y += rh; }
    y += 6;
    gridBtns(0, y, SCR_W, 5, 58, N_TG, lvTgId, lvTgLab, lvTgCol);
    if (lvSel >= N_SL && lvSel < N_SL + N_TG) { int i = lvSel - N_SL; selFrame((i % 5) * (SCR_W / 5), y + (i / 5) * 58, SCR_W / 5, 58); }
    y += 2 * 58 + 6; label(16, y, "AGC"); y += 20;
    gridBtns(0, y, SCR_W, 5, 58, 5, lvAgcId, lvAgcLab, lvAgcCol);
    if (lvSel >= N_SL + N_TG) selFrame((lvSel - N_SL - N_TG) * (SCR_W / 5), y, SCR_W / 5, 58);
  }
}

// azione su una riga di LIVELLI (tocco o tastiera). dir: -1/+1 per i cursori, 0 = INVIO
static void lvAct(int row, int dir) {
  if (row < N_SL) {
    if (!dir) return;
    int k = row;
    if (!slKnown(k)) { uiCmd("", k == K_IS ? "IS0;" : ""); return; }
    slSet(k, *slVar(k) + dir * SLD[k].st);
    return;
  }
  if (row < N_SL + N_TG) {
    const TgDef &t = TGD[row - N_SL];
    uiCmd(tgVal(row - N_SL) > 0 ? t.off : t.on, t.rd);
    return;
  }
  uiCmd("GT0" + String(row - N_SL - N_TG) + ";", "GT0;");
}
static bool lvHandle(int id) {
  if (id >= 500 && id < 500 + 2 * N_SL) { int k = (id - 500) / 2; lvSel = k; lvAct(k, (id & 1) ? 1 : -1); return true; }
  if (id >= 560 && id < 560 + N_TG) { lvSel = N_SL + id - 560; lvAct(lvSel, 0); return true; }
  if (id >= 590 && id < 595) { lvSel = N_SL + N_TG + id - 590; lvAct(lvSel, 0); return true; }
  return false;
}
static int  lvDragK = -1;
static bool lvTouchStart(int x, int y) {
  for (int k = 0; k < N_SL; k++) {
    const SlRect &r = slR[k];
    if (r.w && x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h) { lvDragK = k; lvSel = k; return true; }
  }
  return false;
}
static void lvTouchMove(int x) {
  if (lvDragK < 0) return;
  const SlRect &r = slR[lvDragK];
  int bx = r.x + 10, bw = r.w - 20;
  int v = slMin(lvDragK) + (long)(constrain(x, bx, bx + bw) - bx) * (slMax(lvDragK) - slMin(lvDragK)) / max(1, bw);
  slSet(lvDragK, v);
}
static void lvKey(int kc) {                   // 0x52 su, 0x51 giu', 0x50 sx, 0x4F dx, 0x28 invio
  if (kc == 0x52) lvSel = (lvSel + LV_ROWS - 1) % LV_ROWS;
  else if (kc == 0x51) lvSel = (lvSel + 1) % LV_ROWS;
  else if (kc == 0x50) { if (lvSel < N_SL) lvAct(lvSel, -1); else lvSel = (lvSel + LV_ROWS - 1) % LV_ROWS; }
  else if (kc == 0x4F) { if (lvSel < N_SL) lvAct(lvSel, 1); else lvSel = (lvSel + 1) % LV_ROWS; }
  else if (kc == 0x28) lvAct(lvSel, 0);
  uiDirtyMask |= RG_MAIN;
}
static void lvReadAll() {
  if (!uClaimed) return;
  uiCmd("", "PC;,AG0;,RG0;,SQ0;,MG;,SH0;,IS0;,NL0;,RL0;,BP01;,CO01;,KS;,KP;");
}
static String lvSig() {
  String s;
  for (int k = 0; k < N_SL; k++) { s += *slVar(k); s += ','; }
  for (int i = 0; i < N_TG; i++) s += tgVal(i);
  s += rs.gt; s += lvSel;
  return s;
}

// ============================================================================
//  MENU RADIO
// ============================================================================
static const MModel *mm = nullptr;          // tabella del modello collegato
static int mnGroup = 0, mnSel = 0, mnScroll = 0;
static int mnIdx[120], mnN = 0;             // voci del gruppo (indici in mm->items)
static int mnReadPos = 0;                   // prossima voce da leggere
static int mnEdit = -1;                     // voce in modifica (indice in mnIdx), -1 = nessuna
static int mnEdVal = 0;
static String mnEdBuf;                      // valore digitato (N/S)
static bool mnEdTyping = false;
static int MLX, MLY, MLW, MLH, MROWH = 84;  // area della lista voci (tocco e scorrimento)

static bool mnHidden(const MItem &it) {
  return model && model->blockPfx[0] && !strncmp(it.code, model->blockPfx, strlen(model->blockPfx));
}
static bool mnReadOnly(const MItem &it) { return model && !strcmp(it.code, model->rateItem); }
static void mnLoadGroup(int g) {
  mnN = 0; mnSel = 0; mnScroll = 0; mnEdit = -1; mnReadPos = 0;
  if (!mm || g < 0 || g >= mm->ng) return;
  mnGroup = g;
  const MGroup &G = mm->groups[g];
  for (int i = 0; i < mm->n && mnN < 120; i++) {
    const MItem &it = mm->items[i];
    if (strcmp(it.code, G.lo) >= 0 && strcmp(it.code, G.hi) <= 0 && !mnHidden(it)) mnIdx[mnN++] = i;
  }
}
static void mnCheckModel() {
  const MModel *want = nullptr;
  if (model) for (int i = 0; i < N_MMODELS; i++) if (!strcmp(MMODELS[i].key, model->key)) want = &MMODELS[i];
  if (want != mm) { mm = want; mnGroup = 0; mnLoadGroup(0); }
}
// letture del gruppo a piccoli blocchi, senza riempire la coda CAT
static void mnTick() {
  if (!mm || !catOk() || mnReadPos >= mnN) return;
  while (mnReadPos < mnN && cqCount(cqUh, cqUt) < 8) {
    catRead(String("EX") + mm->items[mnIdx[mnReadPos]].code + ";", true);
    mnReadPos++;
  }
}
static bool mnRaw(const MItem &it, int &v) {
  for (int i = 0; i < exCount; i++) if (!strcmp(exVals[i].code, it.code)) { v = atoi(exVals[i].val); return true; }
  return false;
}
static String mnOpt(const MItem &it, int idx) {           // opzione idx (0..) di una lista "a|b|c"
  const char *p = it.opts;
  for (int i = 0; i < idx && p; i++) { p = strchr(p, '|'); if (p) p++; }
  if (!p) return "?";
  const char *e = strchr(p, '|');
  return e ? String(p).substring(0, e - p) : String(p);
}
static int mnNOpts(const MItem &it) { return it.t == 'L' ? it.b : it.t == 'F' ? it.a + 1 : 0; }
static int mnOptCode(const MItem &it, int i) { return it.t == 'L' ? it.a + i : i; }
static String mnOptName(const MItem &it, int i) {
  if (it.t == 'L') return mnOpt(it, i);
  if (i == 0) return "OFF";
  return String(it.b + (i - 1) * it.c) + " " + it.unit;
}
static String mnFmt(const MItem &it, int v) {
  switch (it.t) {
    case 'L': return (v - it.a >= 0 && v - it.a < it.b) ? mnOpt(it, v - it.a) : String(v);
    case 'F': return v == 0 ? String("OFF") : String(it.b + (v - 1) * it.c) + " " + it.unit;
    case 'S': return String(v > 0 ? "+" : "") + String(v) + (it.unit[0] ? String(" ") + it.unit : String(""));
    default:  return String(v) + (it.unit[0] ? String(" ") + it.unit : String("")) + (it.d ? String("  (x") + it.d + ")" : String(""));
  }
}
static String mnCode(const char *c) {
  String s = c;
  if (s.length() == 4) return s.substring(0, 2) + "-" + s.substring(2);
  if (s.length() == 6) return s.substring(0, 2) + "-" + s.substring(2, 4) + "-" + s.substring(4);
  return s;
}
static String mnGroupName(int g) {
  const MGroup &G = mm->groups[g];
  String n = langEn ? G.en : G.it;
  if (strlen(G.lo) == 4) n = String(G.lo).substring(0, 2) + " " + n;
  return n;
}
static void mnWrite(const MItem &it, int v) {
  if (mnReadOnly(it)) { uiNote = TR("La velocita' CAT va cambiata dalla radio", "Change the CAT rate on the radio"); return; }
  if (!uClaimed) return;
  String enc = (it.t == 'S') ? String(v < 0 ? "-" : "+") + pad(abs(v), it.dig - 1) : pad(v, it.dig);
  catSet(String("EX") + it.code + enc + ";");
  catRead(String("EX") + it.code + ";", true);
  exStore(it.code, enc);                                 // si vede subito; la lettura conferma
}

static void mnEnsureVisible() {
  int vis = max(1, MLH / MROWH);
  if (mnSel < mnScroll) mnScroll = mnSel;
  if (mnSel >= mnScroll + vis) mnScroll = mnSel - vis + 1;
  mnScroll = constrain(mnScroll, 0, max(0, mnN - vis));
}

static int  mnGrpId(int i) { return 700 + i; }
static String mnGrpLab(int i) { return mnGroupName(i); }
static uint16_t mnGrpCol(int i) { return i == mnGroup ? C_BTNON : C_BTN; }

static void drawMenuEditor() {
  const MItem &it = mm->items[mnIdx[mnEdit]];
  int w0 = uiPortrait ? SCR_W - 30 : 1100, h0 = uiPortrait ? 900 : SCR_H - TOP_H - 24;
  int x0 = (SCR_W - w0) / 2, y0 = TOP_H + 12;
  cv.fillRoundRect(x0, y0, w0, h0, 16, C_MENU);
  cv.drawRoundRect(x0, y0, w0, h0, 16, C_CYAN);
  label(x0 + 20, y0 + 12, mnCode(it.code) + "  " + it.name, C_YEL, &fonts::FreeSansBold18pt7b);
  label(x0 + 20, y0 + 56, langEn ? it.dEn : it.dIt, C_DIM, &fonts::FreeSans12pt7b);
  int cur; bool has = mnRaw(it, cur);
  int y = y0 + 92, bh = 64;
  int n = mnNOpts(it);
  if (n) {                                              // lista di scelte
    int cols = n > 24 ? (uiPortrait ? 5 : 8) : n > 8 ? (uiPortrait ? 3 : 4) : (uiPortrait ? 2 : 4);
    int rows = (n + cols - 1) / cols;
    bh = min(64, (y0 + h0 - 100 - y) / max(1, rows));
    int cw = (w0 - 32) / cols;
    for (int i = 0; i < n; i++) {
      int code = mnOptCode(it, i);
      bool on = (code == mnEdVal);
      btn(x0 + 16 + (i % cols) * cw, y + (i / cols) * bh, cw, bh, 900 + i, mnOptName(it, i),
          on ? C_BTNON : (has && code == cur ? 0x2A69 : C_BTN), n > 24 ? &fonts::FreeSansBold9pt7b : &fonts::FreeSansBold12pt7b);
    }
  } else {                                              // valore numerico
    String vs = mnEdTyping ? mnEdBuf + "_" : mnFmt(it, mnEdVal);
    cv.fillRoundRect(x0 + 16, y, w0 - 32, 80, 10, C_BG);
    cv.setFont(&fonts::FreeSansBold24pt7b); cv.setTextSize(1); cv.setTextColor(C_YEL); cv.setTextDatum(middle_center);
    cv.drawString(vs, x0 + w0 / 2, y + 40);
    y += 88;
    label(x0 + 20, y, String(TR("Da ", "From ")) + it.a + TR(" a ", " to ") + it.b + TR("  passo ", "  step ") + max(1, (int)it.c), C_DIM, &fonts::FreeSans12pt7b);
    y += 30;
    int st = max(1, (int)it.c);
    int ids[] = {960, 961, 962, 963, 964, 965};
    String l[] = {"-" + String(100 * st), "-" + String(10 * st), "-" + String(st), "+" + String(st), "+" + String(10 * st), "+" + String(100 * st)};
    int cw = (w0 - 32) / 6;
    for (int i = 0; i < 6; i++) btn(x0 + 16 + i * cw, y, cw, 70, ids[i], l[i], C_BTN, &fonts::FreeSansBold12pt7b);
    y += 78;
    // tastierino
    const char *k[12] = {"7", "8", "9", "4", "5", "6", "1", "2", "3", "+/-", "0", "<"};
    int kw = (w0 - 32) / 3, kh = min(70, (y0 + h0 - 100 - y) / 4);
    for (int i = 0; i < 12; i++) {
      int id = (k[i][0] >= '0' && k[i][0] <= '9' && k[i][1] == 0) ? 940 + (k[i][0] - '0') : (k[i][0] == '<' ? 951 : 950);
      btn(x0 + 16 + (i % 3) * kw, y + (i / 3) * kh, kw, kh, id, k[i], C_BTN, &fonts::FreeSansBold18pt7b);
    }
  }
  int by = y0 + h0 - 86, bw = (w0 - 32) / 2;
  btn(x0 + 16, by, bw, 74, 970, TR("ANNULLA (Esc)", "CANCEL (Esc)"), C_BTN);
  if (mnReadOnly(it)) btn(x0 + 16 + bw, by, bw, 74, 0, TR("Sola lettura", "Read only"), C_LABEL);
  else btn(x0 + 16 + bw, by, bw, 74, 971, TR("SCRIVI (Invio)", "WRITE (Enter)"), C_BTNOK);
}

static void drawMenuPage() {
  mnCheckModel();
  int y = TOP_H + 8;
  notConnectedBanner(y);
  if (!mm) {
    cv.setFont(&fonts::FreeSans18pt7b); cv.setTextSize(1); cv.setTextColor(C_DIM); cv.setTextDatum(middle_center);
    cv.drawString(TR("Il menu compare quando la radio e' riconosciuta", "The menu appears when the radio is recognized"), SCR_W / 2, SCR_H / 2);
    return;
  }
  int gx, gy, gw, cols, gh;
  if (!uiPortrait) {
    gx = 0; gy = y; gw = 400; cols = 2; gh = min(60, (SCR_H - 8 - y - 70) / ((mm->ng + 1) / 2));
    MLX = gw + 6; MLY = y; MLW = SCR_W - MLX - 4; MLH = SCR_H - y - 4;
  } else {
    gx = 0; gy = y; gw = SCR_W; cols = 3; gh = 54;
    MLX = 0; MLY = y + gridH(mm->ng, cols, gh) + 70; MLW = SCR_W; MLH = SCR_H - MLY - 4;
  }
  gridBtns(gx, gy, gw, cols, gh, mm->ng, mnGrpId, mnGrpLab, mnGrpCol, &fonts::FreeSansBold9pt7b);
  int ay = uiPortrait ? gy + gridH(mm->ng, cols, gh) + 4 : gy + gridH(mm->ng, cols, gh) + 6;
  { int w3 = gw / 3;
    btn(gx, ay, w3, 62, 780, TR("RILEGGI", "RE-READ"));
    btn(gx + w3, ay, w3, 62, 781, "^");
    btn(gx + 2 * w3, ay, w3, 62, 782, "v"); }
  mnEnsureVisible();
  int vis = MLH / MROWH;
  cv.setTextSize(1);
  for (int r = 0; r < vis && mnScroll + r < mnN; r++) {
    int i = mnScroll + r;
    const MItem &it = mm->items[mnIdx[i]];
    int yy = MLY + r * MROWH;
    bool sel = (i == mnSel);
    cv.fillRoundRect(MLX + 2, yy + 2, MLW - 4, MROWH - 4, 10, sel ? 0x10C6 : C_PANEL);
    if (sel) cv.drawRoundRect(MLX + 2, yy + 2, MLW - 4, MROWH - 4, 10, C_CYAN);
    label(MLX + 14, yy + 10, mnCode(it.code) + "  " + it.name, mnReadOnly(it) ? C_DIM : C_TXT, &fonts::FreeSansBold12pt7b);
    String d = langEn ? it.dEn : it.dIt;
    cv.setFont(&fonts::FreeSans9pt7b);
    while (d.length() > 3 && cv.textWidth(d) > MLW - 300) d.remove(d.length() - 1);
    label(MLX + 14, yy + 46, d, C_DIM, &fonts::FreeSans9pt7b);
    int v; String vs = mnRaw(it, v) ? mnFmt(it, v) : String("...");
    cv.setFont(&fonts::FreeSansBold12pt7b); cv.setTextColor(C_YEL); cv.setTextDatum(middle_right);
    cv.drawString(vs, MLX + MLW - 18, yy + MROWH / 2);
  }
  if (mnN > vis) {                                       // barra di scorrimento
    int th = max(30, MLH * vis / mnN), ty = MLY + (MLH - th) * mnScroll / max(1, mnN - vis);
    cv.fillRoundRect(MLX + MLW - 6, ty, 5, th, 2, C_DIM);
  }
  if (mnEdit >= 0) { btnClear(RG_MAIN); drawMenuEditor(); }
}

static void mnOpen(int i) {
  if (i < 0 || i >= mnN) return;
  mnSel = i; mnEdit = i; mnEdTyping = false; mnEdBuf = "";
  const MItem &it = mm->items[mnIdx[i]];
  int v; if (!mnRaw(it, v)) v = it.t == 'L' ? it.a : (it.t == 'F' ? 0 : it.a);
  mnEdVal = v;
  catRead(String("EX") + it.code + ";", true);
}
static void mnEdStep(int d) {
  const MItem &it = mm->items[mnIdx[mnEdit]];
  int n = mnNOpts(it);
  if (n) {
    int idx = it.t == 'L' ? mnEdVal - it.a : mnEdVal;
    idx = constrain(idx + (d > 0 ? 1 : -1), 0, n - 1);
    mnEdVal = mnOptCode(it, idx);
  } else {
    if (mnEdTyping) { mnEdTyping = false; mnEdVal = atoi(mnEdBuf.c_str()); }
    mnEdVal = constrain(mnEdVal + d * max(1, (int)it.c), (int)it.a, (int)it.b);
  }
}
static void mnEdCommit() {
  const MItem &it = mm->items[mnIdx[mnEdit]];
  int v = mnEdVal;
  if (!mnNOpts(it)) {
    if (mnEdTyping) v = atoi(mnEdBuf.c_str());
    int st = max(1, (int)it.c);
    if (v < it.a || v > it.b) { uiNote = String(TR("Valore fuori campo: ", "Value out of range: ")) + it.a + " .. " + it.b; return; }
    v = it.a + ((v - it.a) / st) * st;
  }
  mnWrite(it, v);
  mnEdit = -1;
}
static bool mnHandle(int id) {
  if (id >= 700 && id < 700 + 40) { mnLoadGroup(id - 700); return true; }
  switch (id) {
    case 780: mnReadPos = 0; return true;
    case 781: mnScroll = max(0, mnScroll - max(1, MLH / MROWH - 1)); mnSel = mnScroll; return true;
    case 782: mnScroll += max(1, MLH / MROWH - 1); mnSel = min(mnN - 1, mnScroll); return true;
  }
  if (mnEdit < 0 || !mm) return false;
  const MItem &it = mm->items[mnIdx[mnEdit]];
  if (mnNOpts(it) && id >= 900 && id < 900 + mnNOpts(it)) { mnEdVal = mnOptCode(it, id - 900); return true; }
  if (id >= 940 && id <= 949) {
    if (!mnEdTyping) { mnEdTyping = true; mnEdBuf = ""; }
    if (mnEdBuf.length() < 7) mnEdBuf += (char)('0' + id - 940);
    return true;
  }
  switch (id) {
    case 950:                                            // +/-
      if (!mnEdTyping) { mnEdVal = -mnEdVal; }
      else if (mnEdBuf.startsWith("-")) mnEdBuf.remove(0, 1); else mnEdBuf = "-" + mnEdBuf;
      return true;
    case 951: if (mnEdTyping && mnEdBuf.length()) mnEdBuf.remove(mnEdBuf.length() - 1); return true;
    case 960: mnEdStep(-100); return true;
    case 961: mnEdStep(-10); return true;
    case 962: mnEdStep(-1); return true;
    case 963: mnEdStep(1); return true;
    case 964: mnEdStep(10); return true;
    case 965: mnEdStep(100); return true;
    case 970: mnEdit = -1; return true;
    case 971: mnEdCommit(); return true;
  }
  return false;
}
// tocco sulla lista: si sceglie al rilascio, trascinando si scorre
static bool mnDrag = false, mnMoved = false;
static int  mnDragY0 = 0, mnScroll0 = 0;
static bool mnTouchStart(int x, int y) {
  if (!mm || mnEdit >= 0) return false;
  if (x < MLX || x >= MLX + MLW || y < MLY || y >= MLY + MLH) return false;
  mnDrag = true; mnMoved = false; mnDragY0 = y; mnScroll0 = mnScroll;
  return true;
}
static void mnTouchMove(int y) {
  if (!mnDrag) return;
  int d = y - mnDragY0;
  if (abs(d) > 14) mnMoved = true;
  if (mnMoved) {
    int vis = max(1, MLH / MROWH);
    int ns = constrain(mnScroll0 - d / MROWH, 0, max(0, mnN - vis));
    if (ns != mnScroll) { mnScroll = ns; if (mnSel < mnScroll) mnSel = mnScroll; if (mnSel >= mnScroll + vis) mnSel = mnScroll + vis - 1; uiDirtyMask |= RG_MAIN; }
  }
}
static void mnTouchEnd(int y) {
  if (!mnDrag) return;
  mnDrag = false;
  if (!mnMoved) { int r = (y - MLY) / MROWH; mnOpen(mnScroll + r); }
  uiDirtyMask |= RG_MAIN;
}
static void mnKey(int kc, char ch) {
  if (!mm) return;
  if (mnEdit >= 0) {
    const MItem &it = mm->items[mnIdx[mnEdit]];
    bool list = mnNOpts(it) > 0;
    if (kc == 0x29) mnEdit = -1;
    else if (kc == 0x28) mnEdCommit();
    else if (kc == 0x52 || kc == 0x4F) mnEdStep(1);
    else if (kc == 0x51 || kc == 0x50) mnEdStep(-1);
    else if (kc == 0x4B) mnEdStep(10);                   // pag su
    else if (kc == 0x4E) mnEdStep(-10);                  // pag giu'
    else if (!list && ch >= '0' && ch <= '9') mnHandle(940 + ch - '0');
    else if (!list && ch == '-') mnHandle(950);
    else if (!list && kc == 0x2A) mnHandle(951);
  } else {
    if (kc == 0x52) mnSel = max(0, mnSel - 1);
    else if (kc == 0x51) mnSel = min(mnN - 1, mnSel + 1);
    else if (kc == 0x4B) mnSel = max(0, mnSel - max(1, MLH / MROWH - 1));
    else if (kc == 0x4E) mnSel = min(mnN - 1, mnSel + max(1, MLH / MROWH - 1));
    else if (kc == 0x50) mnLoadGroup((mnGroup + mm->ng - 1) % mm->ng);
    else if (kc == 0x4F) mnLoadGroup((mnGroup + 1) % mm->ng);
    else if (kc == 0x28) mnOpen(mnSel);
  }
  uiDirtyMask |= RG_MAIN;
}
static String mnSig() {
  String s; s += exGen; s += ','; s += mnGroup; s += mnSel; s += mnScroll; s += mnEdit; s += mnEdVal; s += mnEdBuf;
  s += model ? model->key : "-";
  return s;
}
